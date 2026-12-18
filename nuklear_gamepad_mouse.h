#ifndef NUKLEAR_GAMEPAD_MOUSE_H__
#define NUKLEAR_GAMEPAD_MOUSE_H__

#ifndef NK_GAMEPAD_MOUSE_SENSITIVITY
/**
 * Default mouse sensitivity: Pixels of delta per frame to reach full axis.
 */
#define NK_GAMEPAD_MOUSE_SENSITIVITY 12.0f
#endif

#ifndef NK_GAMEPAD_MOUSE_SCROLL_SENSITIVITY
/**
 * Default scroll sensitivity: Wheel notches of scroll delta per frame to reach full axis.
 */
#define NK_GAMEPAD_MOUSE_SCROLL_SENSITIVITY 1.0f
#endif

#ifndef NK_GAMEPAD_MOUSE_DPAD_THRESHOLD
/**
 * Axis magnitude at or beyond which D-pad buttons are considered pressed (0.0 to 1.0).
 * Using a threshold instead of exact equality avoids fragility with future sensitivity scaling.
 */
#define NK_GAMEPAD_MOUSE_DPAD_THRESHOLD 0.999f
#endif

/**
 * Mouse mapping to gamepad buttons and axes.
 *
 * Custom maps should be initialized with nk_gamepad_mouse_map_init() before setting entries. A
 * zero-initialized map would map every mouse button to NK_GAMEPAD_BUTTON_UP, since that button's value is 0.
 *
 * @see nk_gamepad_mouse_map_init()
 * @see nk_gamepad_mouse_input_source()
 */
struct nk_gamepad_mouse_map {
    enum nk_gamepad_button buttons[NK_BUTTON_MAX]; // Mapping from Nuklear's mouse enum nk_buttons.
    float sensitivity; // Pixels of mouse delta per frame that maps to a full axis deflection of 1.0. @see NK_GAMEPAD_MOUSE_SENSITIVITY
};

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Mouse input source for the gamepad.
 *
 * Maps...
 * - Buttons to the gamepad face buttons
 * - Movement to the left stick axes
 * - Scroll to the right stick axes
 *
 * @param user_data [nk_gamepad_mouse_map*] A custom mouse map. If NULL, the default mouse map is used.
 *
 * @return The input source for the mouse.
 */
NK_API struct nk_gamepad_input_source nk_gamepad_mouse_input_source(void* user_data);

/**
 * Fills a mouse map with the default mouse mapping.
 *
 * @param map The mouse map to initialize.
 */
NK_API void nk_gamepad_mouse_map_init(struct nk_gamepad_mouse_map* map);

/**
 * Initializes the mouse input source.
 *
 * @param gamepads The gamepad system to initialize.
 * @param user_data [nk_gamepad_mouse_map*] A custom mouse map. If NULL, the default mouse map is used.
 *
 * @return True on success, false if gamepads is NULL.
 */
NK_API nk_bool nk_gamepad_mouse_init(struct nk_gamepads* gamepads, void* user_data);

/**
 * Updates the gamepad state from the mouse.
 *
 * @param gamepads The gamepad system to update.
 * @param user_data [nk_gamepad_mouse_map*] A custom mouse map. If NULL, the default mouse map is used.
 */
NK_API void nk_gamepad_mouse_update(struct nk_gamepads* gamepads, void* user_data);

/**
 * Returns the name of the given mouse.
 *
 * @param gamepads The gamepad system.
 * @param num The gamepad slot. Only slot 0 is valid.
 * @param user_data Unused.
 *
 * @return "Mouse" for slot 0, NULL for any other slot.
 */
NK_API const char* nk_gamepad_mouse_name(struct nk_gamepads* gamepads, int num, void* user_data);
NK_API const char* nk_gamepad_mouse_button_name(struct nk_gamepads* gamepads, enum nk_gamepad_button button, void* user_data);

#ifdef __cplusplus
}
#endif

#endif

#if defined(NK_GAMEPAD_IMPLEMENTATION) && !defined(NK_GAMEPAD_HEADER_ONLY)
#ifndef NUKLEAR_GAMEPAD_MOUSE_IMPLEMENTATION_ONCE
#define NUKLEAR_GAMEPAD_MOUSE_IMPLEMENTATION_ONCE

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Default mouse mapping for the gamepad.
 */
static struct nk_gamepad_mouse_map nk_gamepad_mouse_map_default;

NK_API void nk_gamepad_mouse_update(struct nk_gamepads* gamepads, void* user_data) {
    if (gamepads == NULL || gamepads->ctx == NULL) {
        return;
    }

    struct nk_gamepad_mouse_map* map = (user_data == NULL) ? &nk_gamepad_mouse_map_default : (struct nk_gamepad_mouse_map*)user_data;
    struct nk_mouse* mouse = &gamepads->ctx->input.mouse;

    // A zero-initialized user map has no sensitivity set; fall back to the default.
    float sensitivity = (map->sensitivity == 0.0f) ? NK_GAMEPAD_MOUSE_SENSITIVITY : map->sensitivity;

    // Mouse delta maps to left stick axes
    float dx = mouse->delta.x / sensitivity;
    float dy = mouse->delta.y / sensitivity;

    // Nuklear's mouse.prev starts at (0,0), so the first motion reports the absolute cursor position as its delta.
    // Ignore it until a real position has been seen, flagged by a non-NULL data. A cursor really at (0,0) loses one frame.
    if (gamepads->gamepads[0].data == NULL && (mouse->pos.x != 0.0f || mouse->pos.y != 0.0f)) {
        if (mouse->prev.x == 0.0f && mouse->prev.y == 0.0f) {
            dx = dy = 0.0f;
        }
        gamepads->gamepads[0].data = gamepads;
    }
    if (dx >  1.0f) dx =  1.0f;
    if (dx < -1.0f) dx = -1.0f;
    if (dy >  1.0f) dy =  1.0f;
    if (dy < -1.0f) dy = -1.0f;
    nk_gamepad_axis(gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X, dx);
    nk_gamepad_axis(gamepads, 0, NK_GAMEPAD_AXIS_LEFT_Y, dy);

    // When axis reaches threshold, consider it a D-Pad press.
    nk_bool left  = dx <= -NK_GAMEPAD_MOUSE_DPAD_THRESHOLD;
    nk_bool right = dx >=  NK_GAMEPAD_MOUSE_DPAD_THRESHOLD;
    nk_bool up    = dy <= -NK_GAMEPAD_MOUSE_DPAD_THRESHOLD;
    nk_bool down  = dy >=  NK_GAMEPAD_MOUSE_DPAD_THRESHOLD;

    // Mouse buttons. D-pad mappings are combined with movement rather than overwritten by it.
    for (int i = 0; i < NK_BUTTON_MAX; i++) {
        nk_bool pressed = nk_input_is_mouse_down(&gamepads->ctx->input, (enum nk_buttons)i);
        switch (map->buttons[i]) {
            case NK_GAMEPAD_BUTTON_INVALID: break;
            case NK_GAMEPAD_BUTTON_UP:    up    = up    || pressed; break;
            case NK_GAMEPAD_BUTTON_DOWN:  down  = down  || pressed; break;
            case NK_GAMEPAD_BUTTON_LEFT:  left  = left  || pressed; break;
            case NK_GAMEPAD_BUTTON_RIGHT: right = right || pressed; break;
            default:
                nk_gamepad_button(gamepads, 0, map->buttons[i], pressed);
                break;
        }
    }

    nk_gamepad_button(gamepads, 0, NK_GAMEPAD_BUTTON_LEFT,  left);
    nk_gamepad_button(gamepads, 0, NK_GAMEPAD_BUTTON_RIGHT, right);
    nk_gamepad_button(gamepads, 0, NK_GAMEPAD_BUTTON_UP,    up);
    nk_gamepad_button(gamepads, 0, NK_GAMEPAD_BUTTON_DOWN,  down);

    // Scroll maps to right stick axes, clamped by nk_gamepad_axis(). Wheel-up is positive in Nuklear but up is negative on a stick.
    nk_gamepad_axis(gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_X, mouse->scroll_delta.x / NK_GAMEPAD_MOUSE_SCROLL_SENSITIVITY);
    nk_gamepad_axis(gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_Y, -mouse->scroll_delta.y / NK_GAMEPAD_MOUSE_SCROLL_SENSITIVITY);
}

NK_API void nk_gamepad_mouse_map_init(struct nk_gamepad_mouse_map* map) {
    if (map == NULL) {
        return;
    }
    map->sensitivity = NK_GAMEPAD_MOUSE_SENSITIVITY;

    // Initialize all button slots to invalid.
    for (int i = 0; i < NK_BUTTON_MAX; i++) {
        map->buttons[i] = NK_GAMEPAD_BUTTON_INVALID;
    }

    // Mouse buttons
    map->buttons[NK_BUTTON_LEFT]   = NK_GAMEPAD_BUTTON_A;
    map->buttons[NK_BUTTON_RIGHT]  = NK_GAMEPAD_BUTTON_B;
    map->buttons[NK_BUTTON_MIDDLE] = NK_GAMEPAD_BUTTON_X;
    map->buttons[NK_BUTTON_DOUBLE] = NK_GAMEPAD_BUTTON_Y;
    map->buttons[NK_BUTTON_X1]     = NK_GAMEPAD_BUTTON_LB;
    map->buttons[NK_BUTTON_X2]     = NK_GAMEPAD_BUTTON_RB;
}

NK_API nk_bool nk_gamepad_mouse_init(struct nk_gamepads* gamepads, void* user_data) {
    if (gamepads == NULL) {
        return nk_false;
    }
    NK_UNUSED(user_data);

    // Only one mouse is available.
    gamepads->gamepads[0].available = nk_true;
    for (int i = 1; i < NK_GAMEPAD_MAX; i++) {
        gamepads->gamepads[i].available = nk_false;
    }

    // Initialize the default mouse mapping.
    nk_gamepad_mouse_map_init(&nk_gamepad_mouse_map_default);

    return nk_true;
}

NK_API const char* nk_gamepad_mouse_button_name(struct nk_gamepads* gamepads, enum nk_gamepad_button button, void* user_data) {
    NK_UNUSED(gamepads);

    // D-pad directions are driven by mouse movement, not button clicks.
    switch (button) {
        case NK_GAMEPAD_BUTTON_UP:    return "Move Up";
        case NK_GAMEPAD_BUTTON_DOWN:  return "Move Down";
        case NK_GAMEPAD_BUTTON_LEFT:  return "Move Left";
        case NK_GAMEPAD_BUTTON_RIGHT: return "Move Right";
        default: break;
    }

    struct nk_gamepad_mouse_map* map = (user_data == NULL) ? &nk_gamepad_mouse_map_default : (struct nk_gamepad_mouse_map*)user_data;

    // Reverse-lookup: find which nk_buttons maps to this gamepad button.
    for (int i = 0; i < NK_BUTTON_MAX; i++) {
        if (map->buttons[i] != button) {
            continue;
        }
        switch ((enum nk_buttons)i) {
            case NK_BUTTON_LEFT:   return "Left Click";
            case NK_BUTTON_RIGHT:  return "Right Click";
            case NK_BUTTON_MIDDLE: return "Middle Click";
            case NK_BUTTON_DOUBLE: return "Double Click";
            case NK_BUTTON_X1:     return "Mouse X1";
            case NK_BUTTON_X2:     return "Mouse X2";
            default: break;
        }
    }

    return nk_gamepad_button_name(NULL, button);
}

NK_API struct nk_gamepad_input_source nk_gamepad_mouse_input_source(void* user_data) {
    struct nk_gamepad_input_source source = {
        .user_data = user_data,
        .init = &nk_gamepad_mouse_init,
        .update = &nk_gamepad_mouse_update,
        .free = NULL,
        .name = &nk_gamepad_mouse_name,
        .button_name = &nk_gamepad_mouse_button_name,
        .axis_name = NULL,
        .input_source_name = "Mouse",
        .id = NK_GAMEPAD_INPUT_SOURCE_MOUSE,
        .capabilities = NK_GAMEPAD_CAP_AXES | NK_GAMEPAD_CAP_BUTTON_NAMES,
    };
    return source;
}

NK_API const char* nk_gamepad_mouse_name(struct nk_gamepads* gamepads, int num, void* user_data) {
    NK_UNUSED(gamepads);
    NK_UNUSED(user_data);
    if (num == 0) {
        return "Mouse";
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif

#endif
#endif
