#ifndef NUKLEAR_GAMEPAD_PNTR_H__
#define NUKLEAR_GAMEPAD_PNTR_H__

#ifdef __cplusplus
extern "C" {
#endif

NK_API void nk_gamepad_pntr_update(struct nk_gamepads* gamepads, void* user_data);
NK_API struct nk_gamepad_input_source nk_gamepad_pntr_input_source(void* user_data);

#ifdef __cplusplus
}
#endif

#endif

#if defined(NK_GAMEPAD_IMPLEMENTATION) && !defined(NK_GAMEPAD_HEADER_ONLY)
#ifndef NUKLEAR_GAMEPAD_PNTR_IMPLEMENTATION_ONCE
#define NUKLEAR_GAMEPAD_PNTR_IMPLEMENTATION_ONCE

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Map an nk_gamepad_button value to the corresponding pntr_app_gamepad_button.
 *
 * @return The pntr button, or PNTR_APP_GAMEPAD_BUTTON_UNKNOWN if it has no pntr equivalent.
 * @internal
 */
static int nk_gamepad_pntr_map_button(int button) {
    switch (button) {
        case NK_GAMEPAD_BUTTON_UP: return PNTR_APP_GAMEPAD_BUTTON_UP;
        case NK_GAMEPAD_BUTTON_DOWN: return PNTR_APP_GAMEPAD_BUTTON_DOWN;
        case NK_GAMEPAD_BUTTON_LEFT: return PNTR_APP_GAMEPAD_BUTTON_LEFT;
        case NK_GAMEPAD_BUTTON_RIGHT: return PNTR_APP_GAMEPAD_BUTTON_RIGHT;
        case NK_GAMEPAD_BUTTON_A: return PNTR_APP_GAMEPAD_BUTTON_A;
        case NK_GAMEPAD_BUTTON_B: return PNTR_APP_GAMEPAD_BUTTON_B;
        case NK_GAMEPAD_BUTTON_X: return PNTR_APP_GAMEPAD_BUTTON_X;
        case NK_GAMEPAD_BUTTON_Y: return PNTR_APP_GAMEPAD_BUTTON_Y;
        case NK_GAMEPAD_BUTTON_LB: return PNTR_APP_GAMEPAD_BUTTON_LEFT_SHOULDER;
        case NK_GAMEPAD_BUTTON_RB: return PNTR_APP_GAMEPAD_BUTTON_RIGHT_SHOULDER;
        case NK_GAMEPAD_BUTTON_BACK: return PNTR_APP_GAMEPAD_BUTTON_SELECT;
        case NK_GAMEPAD_BUTTON_START: return PNTR_APP_GAMEPAD_BUTTON_START;
        case NK_GAMEPAD_BUTTON_GUIDE: return PNTR_APP_GAMEPAD_BUTTON_MENU;
        case NK_GAMEPAD_BUTTON_L2: return PNTR_APP_GAMEPAD_BUTTON_LEFT_TRIGGER;
        case NK_GAMEPAD_BUTTON_R2: return PNTR_APP_GAMEPAD_BUTTON_RIGHT_TRIGGER;
        case NK_GAMEPAD_BUTTON_L3: return PNTR_APP_GAMEPAD_BUTTON_LEFT_THUMB;
        case NK_GAMEPAD_BUTTON_R3: return PNTR_APP_GAMEPAD_BUTTON_RIGHT_THUMB;
        default: return PNTR_APP_GAMEPAD_BUTTON_UNKNOWN;
    }
}

NK_API void nk_gamepad_pntr_update(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    if (!gamepads || !gamepads->input_source.user_data) {
        return;
    }

    pntr_app* app = (pntr_app*)gamepads->input_source.user_data;

    for (int num = 0; num < NK_GAMEPAD_MAX && num < PNTR_APP_MAX_GAMEPADS; num++) {
        /* pntr has no gamepad connect/disconnect events, so detect availability
         * via button presses (state transitions). Once detected, the gamepad
         * stays available since there is no way to detect disconnection. */
        if (!gamepads->gamepads[num].available) {
            if ((app->gamepadButtonState[num] & ~app->gamepadButtonStatePrevious[num]) == 0) {
                continue;
            }
            gamepads->gamepads[num].available = nk_true;
        }

        for (int i = NK_GAMEPAD_BUTTON_FIRST; i < NK_GAMEPAD_BUTTON_LAST; i++) {
            if (pntr_app_gamepad_button_down(app, num, nk_gamepad_pntr_map_button(i))) {
                nk_gamepad_button(gamepads, num, (enum nk_gamepad_button)i, nk_true);
            }
        }

        /* TODO: Add gamepad axis to pntr */
    }
}

NK_API struct nk_gamepad_input_source nk_gamepad_pntr_input_source(void* user_data) {
    struct nk_gamepad_input_source source = {
        .user_data = user_data,
        .init = NULL,
        .update = &nk_gamepad_pntr_update,
        .free = NULL,
        .name = NULL,
        .button_name = NULL,
        .axis_name = NULL,
        .input_source_name = "pntr",
        .id = NK_GAMEPAD_INPUT_SOURCE_PNTR,
        /* pntr provides no axes and has no connect/disconnect events. */
        .capabilities = 0,
    };
    return source;
}

#ifdef __cplusplus
}
#endif

#endif
#endif
