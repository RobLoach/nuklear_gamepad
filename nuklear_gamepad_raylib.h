#ifndef NUKLEAR_GAMEPAD_RAYLIB_H__
#define NUKLEAR_GAMEPAD_RAYLIB_H__

#ifdef __cplusplus
extern "C" {
#endif

NK_API void nk_gamepad_raylib_update(struct nk_gamepads* gamepads, void* user_data);
NK_API const char* nk_gamepad_raylib_name(struct nk_gamepads* gamepads, int num, void* user_data);
NK_API struct nk_gamepad_input_source nk_gamepad_raylib_input_source(void* user_data);

#ifdef __cplusplus
}
#endif

#endif

#if defined(NK_GAMEPAD_IMPLEMENTATION) && !defined(NK_GAMEPAD_HEADER_ONLY)
#ifndef NUKLEAR_GAMEPAD_RAYLIB_IMPLEMENTATION_ONCE
#define NUKLEAR_GAMEPAD_RAYLIB_IMPLEMENTATION_ONCE

#ifndef NK_GAMEPAD_RAYLIB_MAX_GAMEPADS
#ifdef MAX_GAMEPADS
#define NK_GAMEPAD_RAYLIB_MAX_GAMEPADS MAX_GAMEPADS
#else
#define NK_GAMEPAD_RAYLIB_MAX_GAMEPADS 4
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Map an nk_gamepad_button value to the corresponding raylib GamepadButton.
 *
 * @return The raylib button, or -1 if it has no raylib equivalent.
 * @internal
 */
static int nk_gamepad_raylib_map_button(int button) {
    switch (button) {
        case NK_GAMEPAD_BUTTON_UP: return GAMEPAD_BUTTON_LEFT_FACE_UP;
        case NK_GAMEPAD_BUTTON_DOWN: return GAMEPAD_BUTTON_LEFT_FACE_DOWN;
        case NK_GAMEPAD_BUTTON_LEFT: return GAMEPAD_BUTTON_LEFT_FACE_LEFT;
        case NK_GAMEPAD_BUTTON_RIGHT: return GAMEPAD_BUTTON_LEFT_FACE_RIGHT;
        case NK_GAMEPAD_BUTTON_A: return GAMEPAD_BUTTON_RIGHT_FACE_DOWN;
        case NK_GAMEPAD_BUTTON_B: return GAMEPAD_BUTTON_RIGHT_FACE_RIGHT;
        case NK_GAMEPAD_BUTTON_X: return GAMEPAD_BUTTON_RIGHT_FACE_LEFT;
        case NK_GAMEPAD_BUTTON_Y: return GAMEPAD_BUTTON_RIGHT_FACE_UP;
        case NK_GAMEPAD_BUTTON_LB: return GAMEPAD_BUTTON_LEFT_TRIGGER_1;
        case NK_GAMEPAD_BUTTON_RB: return GAMEPAD_BUTTON_RIGHT_TRIGGER_1;
        case NK_GAMEPAD_BUTTON_BACK: return GAMEPAD_BUTTON_MIDDLE_LEFT;
        case NK_GAMEPAD_BUTTON_START: return GAMEPAD_BUTTON_MIDDLE_RIGHT;
        case NK_GAMEPAD_BUTTON_GUIDE: return GAMEPAD_BUTTON_MIDDLE;
        case NK_GAMEPAD_BUTTON_L2: return GAMEPAD_BUTTON_LEFT_TRIGGER_2;
        case NK_GAMEPAD_BUTTON_R2: return GAMEPAD_BUTTON_RIGHT_TRIGGER_2;
        case NK_GAMEPAD_BUTTON_L3: return GAMEPAD_BUTTON_LEFT_THUMB;
        case NK_GAMEPAD_BUTTON_R3: return GAMEPAD_BUTTON_RIGHT_THUMB;
        default: return -1;
    }
}

NK_API void nk_gamepad_raylib_update(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    if (!gamepads) {
        return;
    }

    /* Put newly connected gamepads in the first free slot. Each slot's data holds its device index + 1, so NULL is free. */
    for (int device = 0; device < NK_GAMEPAD_RAYLIB_MAX_GAMEPADS; device++) {
        if (!IsGamepadAvailable(device)) {
            continue;
        }
        int first_free = -1;
        for (int num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (gamepads->gamepads[num].data == (void*)(nk_ptr)(device + 1)) {
                first_free = -1;
                break;
            }
            if (first_free < 0 && gamepads->gamepads[num].data == NULL) {
                first_free = num;
            }
        }
        if (first_free >= 0) {
            gamepads->gamepads[first_free].data = (void*)(nk_ptr)(device + 1);
        }
    }

    for (int num = 0; num < NK_GAMEPAD_MAX; num++) {
        if (gamepads->gamepads[num].data == NULL) {
            nk_gamepad_set_available(gamepads, num, nk_false);
            continue;
        }
        int device = (int)(nk_ptr)gamepads->gamepads[num].data - 1;

        /* Make sure it's still connected. */
        if (!IsGamepadAvailable(device)) {
            gamepads->gamepads[num].data = NULL;
            nk_gamepad_set_available(gamepads, num, nk_false);
            continue;
        }

        gamepads->gamepads[num].available = nk_true;
        for (int i = NK_GAMEPAD_BUTTON_FIRST; i < NK_GAMEPAD_BUTTON_LAST; i++) {
            if (IsGamepadButtonDown(device, nk_gamepad_raylib_map_button(i))) {
                nk_gamepad_button(gamepads, num, (enum nk_gamepad_button)i, nk_true);
            }
        }

        /* raylib reports the triggers as -1..1, where -1 is released, so remap them to 0..1 */
        float leftTrigger  = (GetGamepadAxisMovement(device, GAMEPAD_AXIS_LEFT_TRIGGER)  + 1.0f) * 0.5f;
        float rightTrigger = (GetGamepadAxisMovement(device, GAMEPAD_AXIS_RIGHT_TRIGGER) + 1.0f) * 0.5f;

        /* Axes: raylib sticks are -1..1 */
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_X,       GetGamepadAxisMovement(device, GAMEPAD_AXIS_LEFT_X));
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_Y,       GetGamepadAxisMovement(device, GAMEPAD_AXIS_LEFT_Y));
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_X,      GetGamepadAxisMovement(device, GAMEPAD_AXIS_RIGHT_X));
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_Y,      GetGamepadAxisMovement(device, GAMEPAD_AXIS_RIGHT_Y));
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_TRIGGER,  leftTrigger);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_TRIGGER, rightTrigger);

        /* L2/R2: the button loop above covers platforms that report the triggers as digital
         * buttons, so only ever add to it from the analog axis, never clear it. */
        if (leftTrigger > NK_GAMEPAD_TRIGGER_THRESHOLD) {
            nk_gamepad_button(gamepads, num, NK_GAMEPAD_BUTTON_L2, nk_true);
        }
        if (rightTrigger > NK_GAMEPAD_TRIGGER_THRESHOLD) {
            nk_gamepad_button(gamepads, num, NK_GAMEPAD_BUTTON_R2, nk_true);
        }
    }
}

NK_API const char* nk_gamepad_raylib_name(struct nk_gamepads* gamepads, int num, void* user_data) {
    NK_UNUSED(user_data);
    if (gamepads->gamepads[num].data == NULL) {
        return gamepads->gamepads[num].name;
    }

    const char* name = GetGamepadName((int)(nk_ptr)gamepads->gamepads[num].data - 1);
    if (name == NULL || TextLength(name) == 0) {
        return gamepads->gamepads[num].name;
    }

    return name;
}

NK_API struct nk_gamepad_input_source nk_gamepad_raylib_input_source(void* user_data) {
    struct nk_gamepad_input_source source = {
        .user_data = user_data,
        .init = NULL,
        .update = &nk_gamepad_raylib_update,
        .free = NULL,
        .name = &nk_gamepad_raylib_name,
        .button_name = NULL,
        .axis_name = NULL,
        .input_source_name = "raylib",
        .id = NK_GAMEPAD_INPUT_SOURCE_RAYLIB,
        .capabilities = NK_GAMEPAD_CAP_AXES | NK_GAMEPAD_CAP_HOTPLUG,
    };
    return source;
}

#ifdef __cplusplus
}
#endif

#endif
#endif
