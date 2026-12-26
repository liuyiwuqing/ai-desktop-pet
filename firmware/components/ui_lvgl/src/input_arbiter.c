#include "input_arbiter.h"

pet_input_scene_t pet_input_scene_resolve(const pet_input_state_t *state)
{
    if (state == NULL) return PET_INPUT_SCENE_HOME;
    if (state->screen_off) return PET_INPUT_SCENE_SCREEN_OFF;
    if (state->message_visible) return PET_INPUT_SCENE_MESSAGE;
    if (state->ai_capture_active) return PET_INPUT_SCENE_AI_TALK;
    if (state->ai_playback_active) return PET_INPUT_SCENE_TTS_PLAYBACK;
    if (state->menu_open) return PET_INPUT_SCENE_MENU;
    return PET_INPUT_SCENE_HOME;
}

bool pet_input_keys_enabled(const pet_input_degrade_t *degrade)
{
    return degrade != NULL && degrade->keys_available;
}

bool pet_input_joystick_enabled(const pet_input_degrade_t *degrade, bool sample_valid)
{
    return degrade != NULL && degrade->joystick_available && sample_valid;
}
