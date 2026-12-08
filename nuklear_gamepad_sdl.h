#ifndef NUKLEAR_GAMEPAD_SDL_H__
#define NUKLEAR_GAMEPAD_SDL_H__

#ifdef __cplusplus
extern "C" {
#endif

NK_API void nk_gamepad_sdl_handle_event(struct nk_gamepads* gamepads, SDL_Event *event);
NK_API nk_bool nk_gamepad_sdl_init(struct nk_gamepads* gamepad, void* user_data);
NK_API void nk_gamepad_sdl_update(struct nk_gamepads* gamepads, void* user_data);
NK_API void nk_gamepad_sdl_free(struct nk_gamepads* gamepads, void* user_data);
NK_API const char* nk_gamepad_sdl_name(struct nk_gamepads* gamepads, int num, void* user_data);
NK_API struct nk_gamepad_input_source nk_gamepad_sdl_input_source(void* user_data);

#ifdef __cplusplus
}
#endif

#endif

#if defined(NK_GAMEPAD_IMPLEMENTATION) && !defined(NK_GAMEPAD_HEADER_ONLY)
#ifndef NUKLEAR_GAMEPAD_SDL_IMPLEMENTATION_ONCE
#define NUKLEAR_GAMEPAD_SDL_IMPLEMENTATION_ONCE

#ifdef __cplusplus
extern "C" {
#endif

NK_API void nk_gamepad_sdl_handle_event(struct nk_gamepads* gamepads, SDL_Event *event) {
    switch (event->type) {
        case SDL_CONTROLLERDEVICEADDED: {
            /* For SDL_CONTROLLERDEVICEADDED, cdevice.which is a device index. */
            int which = event->cdevice.which;
            if (SDL_IsGameController(which)) {
                SDL_JoystickID instance_id = SDL_JoystickGetDeviceInstanceID(which);
                int first_free = -1;
                for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
                    if (gamepads->gamepads[i].data != NULL &&
                        SDL_JoystickInstanceID(SDL_GameControllerGetJoystick((SDL_GameController*)gamepads->gamepads[i].data)) == instance_id) {
                        first_free = -1;
                        break;
                    }
                    if (first_free < 0 && gamepads->gamepads[i].data == NULL) {
                        first_free = i;
                    }
                }
                if (first_free >= 0) {
                    SDL_GameController* controller = SDL_GameControllerOpen(which);
                    if (controller) {
                        gamepads->gamepads[first_free].data = controller;
                        gamepads->gamepads[first_free].available = nk_true;
                    }
                }
            }
            break;
        }
        case SDL_CONTROLLERDEVICEREMOVED: {
            /* For SDL_CONTROLLERDEVICEREMOVED, cdevice.which is a joystick instance id. */
            for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
                if (gamepads->gamepads[i].data != NULL &&
                    SDL_JoystickInstanceID(SDL_GameControllerGetJoystick((SDL_GameController*)gamepads->gamepads[i].data)) == event->cdevice.which) {
                    SDL_GameControllerClose((SDL_GameController*)gamepads->gamepads[i].data);
                    gamepads->gamepads[i].data = NULL;
                    nk_gamepad_set_available(gamepads, i, nk_false);
                    break;
                }
            }
            break;
        }
    }
}

NK_API nk_bool nk_gamepad_sdl_init(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    if (gamepads == NULL) {
        return nk_false;
    }

    for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
        if (SDL_IsGameController(i)) {
            SDL_GameController* controller = SDL_GameControllerOpen(i);
            if (controller != NULL) {
                gamepads->gamepads[i].data = controller;
                gamepads->gamepads[i].available = nk_true;
                continue;
            }
        }

        gamepads->gamepads[i].data = NULL;
        nk_gamepad_set_available(gamepads, i, nk_false);
    }

    return nk_true;
}

NK_API void nk_gamepad_sdl_free(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    if (!gamepads) {
        return;
    }

    for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
        if (gamepads->gamepads[i].data != NULL) {
            SDL_GameControllerClose((SDL_GameController*)gamepads->gamepads[i].data);
            gamepads->gamepads[i].data = NULL;
            nk_gamepad_set_available(gamepads, i, nk_false);
        }
    }
}

/**
 * Map an nk_gamepad_button value to the corresponding SDL_GameControllerButton.
 *
 * @return The SDL button, or SDL_CONTROLLER_BUTTON_INVALID if it has no SDL equivalent.
 * @internal
 */
static SDL_GameControllerButton nk_gamepad_sdl_map_button(int button) {
    switch (button) {
        case NK_GAMEPAD_BUTTON_UP: return SDL_CONTROLLER_BUTTON_DPAD_UP;
        case NK_GAMEPAD_BUTTON_DOWN: return SDL_CONTROLLER_BUTTON_DPAD_DOWN;
        case NK_GAMEPAD_BUTTON_LEFT: return SDL_CONTROLLER_BUTTON_DPAD_LEFT;
        case NK_GAMEPAD_BUTTON_RIGHT: return SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
        case NK_GAMEPAD_BUTTON_A: return SDL_CONTROLLER_BUTTON_A;
        case NK_GAMEPAD_BUTTON_B: return SDL_CONTROLLER_BUTTON_B;
        case NK_GAMEPAD_BUTTON_X: return SDL_CONTROLLER_BUTTON_X;
        case NK_GAMEPAD_BUTTON_Y: return SDL_CONTROLLER_BUTTON_Y;
        case NK_GAMEPAD_BUTTON_LB: return SDL_CONTROLLER_BUTTON_LEFTSHOULDER;
        case NK_GAMEPAD_BUTTON_RB: return SDL_CONTROLLER_BUTTON_RIGHTSHOULDER;
        case NK_GAMEPAD_BUTTON_BACK: return SDL_CONTROLLER_BUTTON_BACK;
        case NK_GAMEPAD_BUTTON_START: return SDL_CONTROLLER_BUTTON_START;
        case NK_GAMEPAD_BUTTON_GUIDE: return SDL_CONTROLLER_BUTTON_GUIDE;
        case NK_GAMEPAD_BUTTON_L3: return SDL_CONTROLLER_BUTTON_LEFTSTICK;
        case NK_GAMEPAD_BUTTON_R3: return SDL_CONTROLLER_BUTTON_RIGHTSTICK;
        default: return SDL_CONTROLLER_BUTTON_INVALID;
    }
}

NK_API void nk_gamepad_sdl_update(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    for (int num = 0; num < NK_GAMEPAD_MAX; num++) {
        if (gamepads->gamepads[num].data == NULL) {
            continue;
        }

        SDL_GameController* controller = (SDL_GameController*)gamepads->gamepads[num].data;

        /* Check to make sure it's still attached. */
        if (SDL_GameControllerGetAttached(controller) == SDL_FALSE) {
            nk_gamepad_set_available(gamepads, num, nk_false);
            SDL_GameControllerClose(controller);
            gamepads->gamepads[num].data = NULL;
            continue;
        }

        for (int i = NK_GAMEPAD_BUTTON_FIRST; i < NK_GAMEPAD_BUTTON_LAST; i++) {
            if (SDL_GameControllerGetButton(controller, nk_gamepad_sdl_map_button(i))) {
                nk_gamepad_button(gamepads, num, (enum nk_gamepad_button)i, nk_true);
            }
        }

        /* SDL reports the triggers as 0..32767, where 0 is released */
        float leftTrigger  = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_TRIGGERLEFT) / 32767.0f;
        float rightTrigger = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) / 32767.0f;

        /* Axes: SDL returns Sint16 in range -32768..32767 (sticks) */
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_X, SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX) / 32767.0f);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_Y, SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY) / 32767.0f);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_X, SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_RIGHTX) / 32767.0f);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_Y, SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_RIGHTY) / 32767.0f);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_LEFT_TRIGGER, leftTrigger);
        nk_gamepad_axis(gamepads, num, NK_GAMEPAD_AXIS_RIGHT_TRIGGER, rightTrigger);

        /* L2 / R2 */
        nk_gamepad_button(gamepads, num, NK_GAMEPAD_BUTTON_L2, leftTrigger  > NK_GAMEPAD_TRIGGER_THRESHOLD ? nk_true : nk_false);
        nk_gamepad_button(gamepads, num, NK_GAMEPAD_BUTTON_R2, rightTrigger > NK_GAMEPAD_TRIGGER_THRESHOLD ? nk_true : nk_false);
    }
}

NK_API const char* nk_gamepad_sdl_name(struct nk_gamepads* gamepads, int num, void* user_data) {
    NK_UNUSED(user_data);
    if (gamepads->gamepads[num].data == NULL) {
        return NULL;
    }

    const char* name = SDL_GameControllerName((SDL_GameController*)gamepads->gamepads[num].data);
    if (name == NULL || name[0] == '\0') {
        return gamepads->gamepads[num].name;
    }

    return name;
}

NK_API struct nk_gamepad_input_source nk_gamepad_sdl_input_source(void* user_data) {
    struct nk_gamepad_input_source source = {
        .user_data = user_data,
        .init = &nk_gamepad_sdl_init,
        .update = &nk_gamepad_sdl_update,
        .free = &nk_gamepad_sdl_free,
        .name = &nk_gamepad_sdl_name,
        .button_name = NULL,
        .axis_name = NULL,
        .input_source_name = "SDL",
        .id = NK_GAMEPAD_INPUT_SOURCE_SDL,
        .capabilities = NK_GAMEPAD_CAP_AXES | NK_GAMEPAD_CAP_HOTPLUG,
    };
    return source;
}

#ifdef __cplusplus
}
#endif

#endif
#endif
