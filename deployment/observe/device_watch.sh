#!/bin/sh
# 设备在线状态观测（只读）：查询生产库 devices/device_telemetry_samples，每 INTERVAL_S 一条。
# 记录 fresh_online（online 且 90 秒内有活动）、last_seen、最近 RSSI、16 分钟内断开事件；
# 在线/离线翻转时附加 event 标记，便于回溯。不写库、不重启服务、不输出凭据。
#
# 环境变量（都可省略）：
#   DEVICE        设备 ID，默认 dodo-1
#   LOG_FILE      日志路径，默认 $HOME/nexus-observe/device-<DEVICE>.ndjson
#   INTERVAL_S    采样间隔秒，默认 300
#   DURATION_S    运行时长秒，默认 86400（窗口结束写 stop 标记并退出；与 service_watch.sh 对齐）
#   PID_FILE      PID 文件，默认 $HOME/nexus-observe/device-watch.pid
#   OBSERVE_DIR   仅测试用：覆盖 $HOME/nexus-observe 根目录
# 子命令：--stop  读取 PID 文件并发送 TERM（不再需要 pkill -f，避免误杀远端命令自己的 shell）。
set -u
DIR="${OBSERVE_DIR:-$HOME/nexus-observe}"
PID_FILE="${PID_FILE:-$DIR/device-watch.pid}"
COLLECTOR_VERSION=2

if [ "${1:-}" = "--stop" ]; then
  if [ -r "$PID_FILE" ]; then
    PID=$(cat "$PID_FILE" 2>/dev/null)
    if [ -n "$PID" ] && kill -0 "$PID" 2>/dev/null; then
      kill "$PID" 2>/dev/null || true
      echo "stopped device_watch pid=$PID"
    else
      echo "device_watch not running (stale pid=${PID:-?})"
    fi
    rm -f "$PID_FILE"
  else
    echo "no pid file: $PID_FILE"
  fi
  exit 0
fi

DEV="${DEVICE:-dodo-1}"
LOG="${LOG_FILE:-$DIR/device-$DEV.ndjson}"
INTERVAL="${INTERVAL_S:-300}"
DURATION="${DURATION_S:-86400}"
END=$(( $(date +%s) + DURATION ))
mkdir -p "$DIR"; chmod 700 "$DIR"
printf '%s\n' "$$" > "$PID_FILE"
STOP=0
trap 'STOP=1' TERM INT
printf '{"ts":"%s","event":"start","collector":"device_watch","collector_version":%s,"device":"%s","interval_s":%s,"duration_s":%s,"log":"%s"}\n' \
  "$(date -u +%FT%TZ)" "$COLLECTOR_VERSION" "$DEV" "$INTERVAL" "$DURATION" "$LOG" >> "$LOG"

while [ "$STOP" = 0 ] && [ "$(date +%s)" -lt "$END" ]; do
  printf '%s\n' "$$" > "$PID_FILE"
  TS=$(date -u +%FT%TZ)
  PG_ID=$(docker ps -q \
    --filter "label=com.docker.compose.project=nexus-production" \
    --filter "label=com.docker.compose.service=postgres")
  ROW=$(docker exec "$PG_ID" psql -U nexus -d nexus -tAc \
    "select coalesce(row_to_json(r)::text,'null') from (select enabled, (online and last_seen > now()-interval '90 seconds') as fresh_online, last_seen, (select wifi_rssi from device_telemetry_samples s where s.device_id=d.device_id order by observed_at desc limit 1) as last_rssi, (select count(*) from device_telemetry_samples s where s.device_id=d.device_id and s.wifi_disconnect_reason is not null and s.observed_at > now()-interval '16 minutes') as disconnect_events_16m from devices d where device_id='$DEV') r" 2>/dev/null)
  if [ -n "$ROW" ] && [ "$ROW" != "null" ]; then
    ONLINE=$(printf '%s' "$ROW" | grep -o '"fresh_online":[a-z]*' | cut -d: -f2)
    if [ -n "${PREV_ONLINE:-}" ] && [ "$PREV_ONLINE" != "$ONLINE" ]; then
      EVENT="\"$ONLINE\""
    else
      EVENT=null
    fi
    PREV_ONLINE=$ONLINE
    printf '{"ts":"%s","collector":"device_watch","collector_version":%s,"event":%s,"state":%s}\n' "$TS" "$COLLECTOR_VERSION" "$EVENT" "$ROW" >> "$LOG"
  else
    printf '{"ts":"%s","collector":"device_watch","collector_version":%s,"event":"query_failed","device":"%s"}\n' "$TS" "$COLLECTOR_VERSION" "$DEV" >> "$LOG"
  fi
  [ "$STOP" = 0 ] && sleep "$INTERVAL" &
  wait $! 2>/dev/null || true
done

printf '{"ts":"%s","event":"stop"}\n' "$(date -u +%FT%TZ)" >> "$LOG"
rm -f "$PID_FILE"
