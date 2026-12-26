#!/usr/bin/env bash
# W0 首屏 TTI 探针：真实 Vue 构建产物 + CORE RAM 边界夹具（loopback），用 ego-browser 无缓存冷加载 3 次，
# 通过 Chrome 性能观测（PerformanceObserver paint）+ navigation timing + 资源体积算出首屏指标，
# 输出 ndjson（sample=release 每行一条）。只读、不接真实 CORE/数据库/Broker/设备。
#
# 用法：
#   tools/ci/w0_page_probe.sh [--frontend <构建产物目录>] [--out <日志路径>] [--port <端口>]
# 默认 --frontend ../nexus-core/target/frontend（先用 npm --prefix ../nexus-core/frontend run build 构建），
# 默认日志写到 firmware/build-w0-page/probe.ndjson（被忽略目录），之后：
#   python3 tools/w0_baseline.py page firmware/build-w0-page/probe.ndjson
#   python3 tools/w0_baseline.py apply --page firmware/build-w0-page/probe.ndjson
# 边界：本机 loopback + headless 浏览器，不含真实网络延迟、真机或生产数据；指标口径与
# docs/32 §7.1「首屏可交互（管理台设备页）」一致（首屏 JS 体积 + TTI ≤1.5 s）。
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
frontend=""
log_file=""
port=18813
while [[ $# -gt 0 ]]; do
    case "$1" in
        --frontend) frontend="$2"; shift 2 ;;
        --out) log_file="$2"; shift 2 ;;
        --port) port="$2"; shift 2 ;;
        *) echo "unknown argument: $1" >&2; exit 2 ;;
    esac
done
if [[ -z "$frontend" ]]; then
    if [[ -n "${NEXUS_CORE_DIR:-}" && -d "${NEXUS_CORE_DIR}/target/frontend" ]]; then
        frontend="${NEXUS_CORE_DIR}/target/frontend"
    else
        frontend="${repo_root}/../nexus-core/target/frontend"
    fi
fi
out_dir="${repo_root}/firmware/build-w0-page"
if [[ -z "$log_file" ]]; then log_file="${out_dir}/probe.ndjson"; fi
mkdir -p "$out_dir" "$(dirname "$log_file")"
fixture_log="${out_dir}/fixture.log"

python3 "$repo_root/tools/ci/management_ui_fixture.py" --frontend "$frontend" --port "$port" >"$fixture_log" 2>&1 &
fixture_pid=$!
for _ in {1..50}; do
    if ! kill -0 "$fixture_pid" 2>/dev/null; then cat "$fixture_log"; exit 1; fi
    if rg -q '^UI boundary fixture ready$' "$fixture_log"; then break; fi
    sleep 0.1
done
if ! rg -q '^UI boundary fixture ready$' "$fixture_log"; then cat "$fixture_log"; kill "$fixture_pid" 2>/dev/null || true; exit 1; fi

# 探针页面：清空缓存后重复冷加载，每次记录导航/绘制计时与首屏 JS 解码体积。
# 用 TaskSpace/Page API（task.page/task.newPage 取现有 p1，再 page.cdp/page.goto/page.evaluate）：
# 多次运行间顶层 cdp() 可能绑定在别的任务空间上而偶发 "blocks CDP access to all extensions"，page 级 API 避免该竞态。
probe_tag="$(date +%s)-$$"
probe_script="$(mktemp "${TMPDIR:-/tmp}/w0-page-probe.XXXXXXXX")"
raw="$out_dir/ego-raw.log"
cleanup() {
    ec=$?
    kill "$fixture_pid" 2>/dev/null || true
    wait "$fixture_pid" 2>/dev/null || true
    rm -f "$probe_script"
    exit "$ec"
}
trap cleanup EXIT
cat >"$probe_script" <<EOF
const base='http://127.0.0.1:${port}',name='w0 page TTI probe ${probe_tag}';
const task=await createTaskSpace(name);
// 用 task.newPage() 开干净的 about:blank 再导航：新空间的默认 p1 可能被扩展替换，对其 goto/cdp
// 会报 "blocks CDP access to all extensions"；新 Page 不受影响。
const page=await task.newPage();
await page.goto(base+'/',{waitUntil:'load',timeout:15000});
let cacheDisabled=false;
try{ await page.cdp('Network.setCacheDisabled',{cacheDisabled:true}); cacheDisabled=true; }catch(e){}
cliLog('W0_PAGE_PROBE_BEGIN');
for(let i=0;i<3;i++){
  await page.goto(base+'/?w0='+Date.now()+'-'+i,{waitUntil:'load',timeout:15000});
  await page.waitForSelector('.login-card button.primary',{timeout:5000});
  await page.waitForTimeout(100);
  const m=await page.evaluate(()=>{
    const nav=performance.getEntriesByType('navigation')[0]||{};
    const paints=performance.getEntriesByType('paint')||[];
    const fcp=paints.find(p=>p.name==='first-contentful-paint');
    const firstPaint=paints.find(p=>p.name==='first-paint');
    const res=performance.getEntriesByType('resource').map(e=>({path:new URL(e.name).pathname,type:e.initiatorType,decoded:e.decodedBodySize,encoded:e.encodedBodySize,start:e.startTime,end:e.responseEnd}));
    const js=res.filter(e=>e.path.endsWith('.js'));
    const indexEnd=js.filter(e=>e.path.includes('/index-')).map(e=>Math.round(e.end)).sort((a,b)=>b-a)[0];
    return {
      dclMs:Math.round(nav.domContentLoadedEventEnd||0),
      loadMs:Math.round(nav.loadEventEnd||0),
      firstPaintMs:firstPaint?Math.round(firstPaint.startTime):null,
      fcpMs:fcp?Math.round(fcp.startTime):null,
      jsBytes:js.map(e=>e.decoded),
      jsEncodedBytes:js.map(e=>e.encoded),
      jsFiles:js.map(e=>({path:e.path,bytes:e.decoded})).sort((a,b)=>b.bytes-a.bytes),
      cssBytes:res.filter(e=>e.path.endsWith('.css')).reduce((s,e)=>s+(e.decoded||0),0),
      requestCount:res.length,
      indexScriptEndMs:indexEnd??null,
      ready:!!document.querySelector('.login-card button.primary')
    };
  });
  // 首屏"可交互"：入口脚本 + 首屏 JS 已解析、登录按钮已出现可点击。
  const ttiMs=m.ready?Math.max(m.dclMs,m.fcpMs||0,m.indexScriptEndMs||0):null;
  cliLog(JSON.stringify({sample:'release',run:i+1,ttiMs,...m}));
}
cliLog(JSON.stringify({sample:'meta',browser:await page.evaluate(()=>navigator.userAgent),base,url:base+'/',cacheDisabled}));
cliLog('W0_PAGE_PROBE_END');
try{ await task.finish({keep:[]}); }catch(e){}
EOF

ego-browser nodejs <"$probe_script" >"$raw" 2>&1 || true
python3 - "$raw" "$log_file" <<'PY'
import json, sys
raw, out = sys.argv[1], sys.argv[2]
lines = open(raw, encoding='utf-8').read().splitlines()
try:
    start = lines.index('W0_PAGE_PROBE_BEGIN')
    end = lines.index('W0_PAGE_PROBE_END')
except ValueError:
    sys.stderr.write('\n'.join(lines) + '\n')
    raise SystemExit('page probe output missing markers')
records = []
for line in lines[start + 1:end]:
    line = line.strip()
    if line.startswith('{'):
        try:
            records.append(json.loads(line))
        except json.JSONDecodeError:
            pass
if not any(r.get('sample') == 'release' for r in records):
    sys.stderr.write('\n'.join(lines) + '\n')
    raise SystemExit('page probe produced no release samples')
with open(out, 'w', encoding='utf-8') as fh:
    for record in records:
        fh.write(json.dumps(record, ensure_ascii=False) + '\n')
print(f'wrote {out}: {len(records)} records')
PY

echo "w0 page probe done: $log_file"
