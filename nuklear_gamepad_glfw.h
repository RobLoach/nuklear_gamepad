#ifndef NUKLEAR_GAMEPAD_GLFW_H__
#define NUKLEAR_GAMEPAD_GLFW_H__

#ifdef __cplusplus
extern "C" {
#endif

NK_API void nk_gamepad_glfw_update(struct nk_gamepads* gamepads, void* user_data);
NK_API const char* nk_gamepad_glfw_name(struct nk_gamepads* gamepads, int num, void* user_data);
NK_API struct nk_gamepad_input_source nk_gamepad_glfw_input_source(void* user_data);

#ifdef __cplusplus
}
#endif

#endif

#if defined(NK_GAMEPAD_IMPLEMENTATION) && !defined(NK_GAMEPAD_HEADER_ONLY)
#ifndef NUKLEAR_GAMEPAD_GLFW_IMPLEMENTATION_ONCE
#define NUKLEAR_GAMEPAD_GLFW_IMPLEMENTATION_ONCE

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Map an nk_gamepad_button value to the corresponding GLFW gamepad button.
 *
 * @return The GLFW button, or -1 if it has no GLFW equivalent.
 * @internal
 */
static int nk_gamepad_glfw_map_button(int button) {
    switch (button) {
        case NK_GAMEPAD_BUTTON_UP: return GLFW_GAMEPAD_BUTTON_DPAD_UP;
        case NK_GAMEPAD_BUTTON_DOWN: return GLFW_GAMEPAD_BUTTON_DPAD_DOWN;
        case NK_GAMEPAD_BUTTON_LEFT: return GLFW_GAMEPAD_BUTTON_DPAD_LEFT;
        case NK_GAMEPAD_BUTTON_RIGHT: return GLFW_GAMEPAD_BUTTON_DPAD_RIGHT;
        case NK_GAMEPAD_BUTTON_A: return GLFW_GAMEPAD_BUTTON_A;
        case NK_GAMEPAD_BUTTON_B: return GLFW_GAMEPAD_BUTTON_B;
        case NK_GAMEPAD_BUTTON_X: return GLFW_GAMEPAD_BUTTON_X;
        case NK_GAMEPAD_BUTTON_Y: return GLFW_GAMEPAD_BUTTON_Y;
        case NK_GAMEPAD_BUTTON_LB: return GLFW_GAMEPAD_BUTTON_LEFT_BUMPER;
        case NK_GAMEPAD_BUTTON_RB: return GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER;
        case NK_GAMEPAD_BUTTON_BACK: return GLFW_GAMEPAD_BUTTON_BACK;
        case NK_GAMEPAD_BUTTON_START: return GLFW_GAMEPAD_BUTTON_START;
        case NK_GAMEPAD_BUTTON_GUIDE: return GLFW_GAMEPAD_BUTTON_GUIDE;
        case NK_GAMEPAD_BUTTON_L3: return GLFW_GAMEPAD_BUTTON_LEFT_THUMB;
        case NK_GAMEPAD_BUTTON_R3: return GLFW_GAMEPAD_BUTTON_RIGHT_THUMB;
        default: return -1;
    }
}

NK_API void nk_gamepad_glfw_update(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    if (!gamepads) {
        return;
    }

    /* Put newly connected gamepads in the first free slot. Each slot's data holds its joystick ID + 1, so NULL is free. */
    for (int jid = GLFW_JOYSTICK_1; jid <= GLFW_JOYSTICK_LAST; jid++) {
        if (glfwJoystickIsGamepad(jid) == GLFW_FALSE) {
            continue;
        }
        int first_free = -1;
        for (int num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (gamepads->gamepads[num].data == (void*)(nk_ptr)(jid + 1)) {
                first_free = -1;
                break;
            }
            if (first_free < 0 && gamepads->gamepads[num].data == NULL) {
                first_free = num;
            }
        }
        if (first_free >= 0) {
            gamepads->gamepads[first_free].data = (void*)(nk_ptr)(jid + 1);
        }
    }

    for (int num = 0; num < NK_GAMEPAD_MAX; num++) {
        if (gamepads->gamepads[num].data == NULL) {
            nk_gamepad_set_available(gamepads, num, nk_false);
            continue;
        }
        int jid = (int)(nk_ptr)gamepads->gamepads[num].data - 1;

        /* Make sure it's still connected, and grab the state. */
        GLFWgamepadstate state;
        if (glfwJoystickIsGamepad(jid) == GLFW_FALSE || glfwGetGamepadState(jid, &state) == GLFW_FALSE) {
            gamepads->gamepads[num].data = NULL;
            nk_gamepad_set_available(gamepads, num, nk_false);
            continue;
        }

        gamepads->gamepads[num].available = nk_true;
        for (int i = NK_GAMEPAD_BUTTON_FIRST; i < NK_GAMEPAD_BUTTON_LAST; i++) {
            int glfwButton = nk_gamepad_glfw_map_button(i);
            if (glfwButton >= 0 && state.buttons[glfwButton]) {
                nk_gamepad_button(gamepads, num, (enum nk_gamepad_button)i, nk_true);
            }
        }

        /* GLFW reports the triggers as -1..1, where -1 is released, so remap them to 0..1 */
        float leftTrigger  = (state.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER]  + 1.0f) * 0.5f;
        float rightTrigger = (state.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER] + 1.0f) * 0.5f;

        /* Axes: GLFW sticks are -1..1 */
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_X,       state.axes[GLFW_GAMEPAD_AXIS_LEFT_X]);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_Y,       state.axes[GLFW_GAMEPAD_AXIS_LEFT_Y]);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_X,      state.axes[GLFW_GAMEPAD_AXIS_RIGHT_X]);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_Y,      state.axes[GLFW_GAMEPAD_AXIS_RIGHT_Y]);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_TRIGGER,  leftTrigger);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_TRIGGER, rightTrigger);

        /* L2 / R2 */
        nk_gamepad_button(gamepads, num, NK_GAMEPAD_BUTTON_L2, leftTrigger  > NK_GAMEPAD_TRIGGER_THRESHOLD ? nk_true : nk_false);
        nk_gamepad_button(gamepads, num, NK_GAMEPAD_BUTTON_R2, rightTrigger > NK_GAMEPAD_TRIGGER_THRESHOLD ? nk_true : nk_false);
    }
}

NK_API const char* nk_gamepad_glfw_name(struct nk_gamepads* gamepads, int num, void* user_data) {
    NK_UNUSED(user_data);
    if (gamepads->gamepads[num].data == NULL) {
        return gamepads->gamepads[num].name;
    }

    const char* name = glfwGetGamepadName((int)(nk_ptr)gamepads->gamepads[num].data - 1);
    if (name == NULL || name[0] == '\0') {
        return gamepads->gamepads[num].name;
    }

    return name;
}

NK_API struct nk_gamepad_input_source nk_gamepad_glfw_input_source(void* user_data) {
    struct nk_gamepad_input_source source = {
        .user_data = user_data,
        .init = NULL,
        .update = &nk_gamepad_glfw_update,
        .free = NULL,
        .name = &nk_gamepad_glfw_name,
        .button_name = NULL,
        .axis_name = NULL,
        .input_source_name = "glfw",
        .id = NK_GAMEPAD_INPUT_SOURCE_GLFW,
        .capabilities = NK_GAMEPAD_CAP_AXES | NK_GAMEPAD_CAP_HOTPLUG,
    };
    return source;
}

#ifdef __cplusplus
}
#endif

#endif
#endif
