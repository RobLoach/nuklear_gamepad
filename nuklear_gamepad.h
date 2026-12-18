/**
 * nuklear_gamepad: Gamepad API for Nuklear GUI
 * https://github.com/robloach/nuklear_gamepad
 *
 * @file nuklear_gamepad.h
 *
 * License:
 *
 * Copyright (c) 2026 Rob Loach (@RobLoach, https://robloach.net)
 *
 * This software is provided "as-is", without any express or implied warranty. In no event
 * will the authors be held liable for any damages arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose, including commercial
 * applications, and to alter it and redistribute it freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not claim that you
 * wrote the original software. If you use this software in a product, an acknowledgment
 * in the product documentation would be appreciated but is not required.
 *
 * 2. Altered source versions must be plainly marked as such, and must not be misrepresented
 * as being the original software.
 *
 * 3. This notice may not be removed or altered from any source distribution.
 */

#ifndef NUKLEAR_GAMEPAD_H__
#define NUKLEAR_GAMEPAD_H__

#define NK_GAMEPAD_VERSION "1.2.0"
#define NK_GAMEPAD_VERSION_MAJOR 1
#define NK_GAMEPAD_VERSION_MINOR 2
#define NK_GAMEPAD_VERSION_PATCH 0

#ifndef NK_GAMEPAD_MAX
/**
 * The maximum amount of gamepads that can be supported.
 *
 * Define this before including nuklear_gamepad.h to change the amount.
 */
#define NK_GAMEPAD_MAX 4
#endif

#ifndef NK_GAMEPAD_NAME_PREFIX
/**
 * The prefix to use for the default gamepad names.
 */
#define NK_GAMEPAD_NAME_PREFIX "Controller "
#endif

#ifndef NK_GAMEPAD_NAME_SIZE
/**
 * The maximum string size of gamepad names.
 */
#define NK_GAMEPAD_NAME_SIZE 32
#endif

#ifndef NK_GAMEPAD_TRIGGER_THRESHOLD
/**
 * How far an analog trigger has to travel, from 0.0f to 1.0f, before it reports as L2/R2.
 *
 * @see NK_GAMEPAD_BUTTON_L2
 * @see NK_GAMEPAD_BUTTON_R2
 */
#define NK_GAMEPAD_TRIGGER_THRESHOLD 0.5f
#endif

/**
 * Create a flag for the specified button.
 * @internal
 */
#define NK_GAMEPAD_BUTTON_FLAG(button) (1 << (button))

enum nk_gamepad_input_source_type {
    NK_GAMEPAD_INPUT_SOURCE_UNKNOWN = 0,
    NK_GAMEPAD_INPUT_SOURCE_NONE, // A gamepad input source which provides no callbacks. @see nk_gamepad_none_input_source()
    NK_GAMEPAD_INPUT_SOURCE_SDL, // A gamepad input source which uses SDL to retrieve its input. @see nk_gamepad_sdl_input_source()
    NK_GAMEPAD_INPUT_SOURCE_GLFW, // A gamepad input source which uses GLFW to retrieve its input. @see nk_gamepad_glfw_input_source()
    NK_GAMEPAD_INPUT_SOURCE_RAYLIB, // A gamepad input source which uses raylib to retrieve its input. @see nk_gamepad_raylib_input_source()
    NK_GAMEPAD_INPUT_SOURCE_PNTR, // A gamepad input source which uses pntr to retrieve its input. @see nk_gamepad_pntr_input_source()
    NK_GAMEPAD_INPUT_SOURCE_KEYBOARD, // A gamepad input source which uses nuklear's keyboard interface to retrieve its input. @see nuklear_gamepad_keyboard_input_source()
    NK_GAMEPAD_INPUT_SOURCE_SDL3, // A gamepad input source which uses SDL3 to retrieve its input. @see nk_gamepad_sdl3_input_source()
    NK_GAMEPAD_INPUT_SOURCE_MOUSE, // A gamepad input source which uses nuklear's mouse interface to retrieve its input. @see nk_gamepad_mouse_input_source()
    NK_GAMEPAD_INPUT_SOURCE_LAST
};

/**
 * The Gamepad Buttons.
 *
 * Represents the standard buttons found on most gamepads.
 *
 * @see nk_gamepad_is_button_down()
 * @see nk_gamepad_is_button_pressed()
 * @see nk_gamepad_is_button_released()
 */
enum nk_gamepad_button {
    NK_GAMEPAD_BUTTON_INVALID = -1,
    NK_GAMEPAD_BUTTON_FIRST = 0,
    NK_GAMEPAD_BUTTON_UP = 0,
    NK_GAMEPAD_BUTTON_DOWN,
    NK_GAMEPAD_BUTTON_LEFT,
    NK_GAMEPAD_BUTTON_RIGHT,
    NK_GAMEPAD_BUTTON_A, // Bottom face button.
    NK_GAMEPAD_BUTTON_B, // Right face button.
    NK_GAMEPAD_BUTTON_X, // Left face button.
    NK_GAMEPAD_BUTTON_Y, // Top face button.
    NK_GAMEPAD_BUTTON_LB, // Left Bumper.
    NK_GAMEPAD_BUTTON_RB, // Right Bumper.
    NK_GAMEPAD_BUTTON_BACK, // Select.
    NK_GAMEPAD_BUTTON_START, // Start.
    NK_GAMEPAD_BUTTON_GUIDE, // The Menu button.
    NK_GAMEPAD_BUTTON_L2, // Left trigger pressed as a digital button.
    NK_GAMEPAD_BUTTON_R2, // Right trigger pressed as a digital button.
    NK_GAMEPAD_BUTTON_L3, // Left thumbstick.
    NK_GAMEPAD_BUTTON_R3, // Right thumbstick.
    NK_GAMEPAD_BUTTON_LAST
};

/**
 * The features an input source can provide.
 *
 * Input sources advertise what they support through
 * struct nk_gamepad_input_source::capabilities, so applications can adapt at
 * runtime instead of guessing per backend.
 *
 * @see nk_gamepad_input_source_supports()
 */
enum nk_gamepad_capability {
    NK_GAMEPAD_CAP_AXES = (1 << 0), // Reports analog axis values through nk_gamepad_get_axis().
    NK_GAMEPAD_CAP_HOTPLUG = (1 << 1), // Detects gamepads connecting and disconnecting while running.
    NK_GAMEPAD_CAP_BUTTON_NAMES = (1 << 2), // Provides its own button names rather than the built-in ones.
    NK_GAMEPAD_CAP_RUMBLE = (1 << 3) // Supports haptic rumble. Not yet used by any input source.
};

enum nk_gamepad_axis {
    NK_GAMEPAD_AXIS_INVALID = -1,
    NK_GAMEPAD_AXIS_FIRST = 0,
    NK_GAMEPAD_AXIS_LEFT_X = 0,
    NK_GAMEPAD_AXIS_LEFT_Y,
    NK_GAMEPAD_AXIS_RIGHT_X,
    NK_GAMEPAD_AXIS_RIGHT_Y,
    NK_GAMEPAD_AXIS_LEFT_TRIGGER,
    NK_GAMEPAD_AXIS_RIGHT_TRIGGER,
    NK_GAMEPAD_AXIS_LAST
};

struct nk_gamepads;

typedef nk_bool (*nk_gamepad_init_fn)(struct nk_gamepads *gamepads, void* user_data);
typedef void (*nk_gamepad_update_fn)(struct nk_gamepads *gamepads, void* user_data);
typedef void (*nk_gamepad_free_fn)(struct nk_gamepads *gamepads, void* user_data);
typedef const char *(*nk_gamepad_name_fn)(struct nk_gamepads *gamepads, int num, void* user_data);
typedef const char *(*nk_gamepad_button_name_fn)(struct nk_gamepads *gamepads, enum nk_gamepad_button button, void* user_data);
typedef const char *(*nk_gamepad_axis_name_fn)(struct nk_gamepads *gamepads, enum nk_gamepad_axis axis, void* user_data);

/**
 * A function to retrieve an input source definition.
 *
 * @param user_data Any user data to pass through to the input source.
 * @return The input source.
 *
 * @see nuklear_gamepad_none_input_source()
 */
typedef struct nk_gamepad_input_source (*nk_gamepad_input_source_fn)(void* user_data);

/**
 * Describes an input source and its callbacks.
 *
 * Input sources build this with designated initializers. List every member,
 * in declaration order, so that the headers also compile cleanly as C++20.
 */
struct nk_gamepad_input_source {
    void* user_data;
    nk_gamepad_init_fn init;
    nk_gamepad_update_fn update;
    nk_gamepad_free_fn free;
    nk_gamepad_name_fn name; // Callback to get the name of a plugged in controller.
    nk_gamepad_button_name_fn button_name; // Callback to get the name of a button. Falls back to built-in names if NULL.
    nk_gamepad_axis_name_fn axis_name; // Callback to get the name of an axis. Falls back to built-in names if NULL.
    const char* input_source_name; // The human-readable name of the input source.
    enum nk_gamepad_input_source_type id; // A unique identifier of the input source.
    unsigned int capabilities; // A bitmask of enum nk_gamepad_capability flags the input source supports.
};

struct nk_gamepad {
    nk_bool available;
    unsigned int buttons;
    unsigned int buttons_prev;
    unsigned int buttons_carried; // Buttons carried over from the previous input source, which do not trigger events on the next update.
    float axes[NK_GAMEPAD_AXIS_LAST];
    char name[NK_GAMEPAD_NAME_SIZE];
    void* data;
};

struct nk_gamepads {
    // TODO: Allow for infinite gamepads with a linked list, or similar.
    struct nk_gamepad gamepads[NK_GAMEPAD_MAX];
    struct nk_context* ctx;
    struct nk_gamepad_input_source input_source;
    nk_bool owns_subsystem; // nk_true when the input source's init() started an external subsystem that its free() must shut down. Owned by the input source.
};

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize a Nuklear Gamepad system with a default input source.
 *
 * @param gamepads The gamepad system to initialize.
 * @param ctx The Nuklear context.
 * @param user_data Any user data to pass through to the default input source.
 * @return True if the gamepads were initialized properly, false otherwise.
 *
 * @see NK_GAMEPAD_DEFAULT_INPUT_SOURCE
 */
NK_API nk_bool nk_gamepad_init(struct nk_gamepads* gamepads, struct nk_context* ctx, void* user_data);

/**
 * Initialize a Nuklear Gamepad system with a custom input source.
 *
 * @param gamepads The gamepad system to initialize.
 * @param ctx The Nuklear context.
 * @param input_source The input source to read gamepad state from.
 *
 * @return True if the gamepads were initialized properly, false otherwise.
 */
NK_API nk_bool nk_gamepad_init_with_source(struct nk_gamepads* gamepads, struct nk_context* ctx, struct nk_gamepad_input_source input_source);

/**
 * Disconnect all the gamepads and frees associated memory.
 *
 * @param gamepads The gamepad system to free up.
 * @see nk_gamepad_init()
 */
NK_API void nk_gamepad_free(struct nk_gamepads* gamepads);

/**
 * Updates the state of all the gamepads.
 *
 * @param gamepads The gamepad system to update.
 */
NK_API void nk_gamepad_update(struct nk_gamepads* gamepads);

/**
 * Check whether or not a gamepad is available.
 *
 * @param gamepads The gamepad system.
 * @param num Which gamepad to check is available or not. -1 will check if any gamepad is available.
 *
 * @return True if the gamepads is available, false otherwise.
 */
NK_API nk_bool nk_gamepad_is_available(struct nk_gamepads* gamepads, int num);

/**
 * Set whether or not the given gamepad number is available.
 *
 * @param gamepads The gamepad system.
 * @param num Which gamepad to set as available or not. -1 will set all gamepads.
 * @param available True or false depending on whether or not the gamepad is available. Setting false also clears its button and axis state.
 */
NK_API void nk_gamepad_set_available(struct nk_gamepads* gamepads, int num, nk_bool available);

/**
 * Checks whether the specified button of the given gamepad is currently down.
 *
 * @param gamepads The associated gamepad system.
 * @param num Which gamepad to check. -1 will check for any available gamepad.
 * @param button The button to check.
 *
 * @return True if the button is down, false otherwise.
 *
 * @see nk_gamepad_is_button_pressed()
 */
NK_API nk_bool nk_gamepad_is_button_down(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button);

/**
 * Checks whether the specified button of the given gamepad was just pressed.
 *
 * @param gamepads The associated gamepad system.
 * @param num Which gamepad to check. -1 will check for any available gamepad.
 * @param button The button to check.
 *
 * @return True if the button was just pressed, false otherwise.
 */
NK_API nk_bool nk_gamepad_is_button_pressed(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button);

/**
 * Checks whether the specified button of the given gamepad was just released.
 *
 * @param gamepads The associated gamepad system.
 * @param num Which gamepad to check. -1 will check for any available gamepad.
 * @param button The button to check.
 *
 * @return True if the button was just released, false otherwise.
 *
 * @see nk_gamepad_is_button_pressed()
 */
NK_API nk_bool nk_gamepad_is_button_released(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button);

/**
 * Get the first gamepad button that is found to be pressed.
 *
 * @param gamepads The associated gamepad system.
 * @param num The gamepad number to check against. Provide -1 to check all gamepads.
 * @param out_num The gamepad number that the button is pressed on.
 * @param out_button The button that was pressed.
 *
 * @return True or False depending on whether or not a button was pressed.
 *
 * @code
 * int num;
 * enum nk_gamepad_button button;
 * if (nk_gamepad_any_button_pressed(gamepads, -1, &num, &button)) {
 *   printf("Gamepad: %d. Button: %d\n", num, button);
 * }
 * @endcode
 */
NK_API nk_bool nk_gamepad_any_button_pressed(struct nk_gamepads* gamepads, int num, int* out_num, enum nk_gamepad_button* out_button);

/**
 * Get the first gamepad button that was released.
 *
 * @param gamepads The associated gamepad system.
 * @param num The gamepad number to check against. Provide -1 to check all gamepads.
 * @param out_num The gamepad number that the button is pressed on. Can be NULL.
 * @param out_button The button that was pressed. Can be NULL.
 *
 * @return True or False depending on whether or not a button was pressed.
 *
 * @code
 * int num;
 * enum nk_gamepad_button button;
 * if (nk_gamepad_any_button_released(gamepads, -1, &num, &button)) {
 *   printf("Gamepad: %d. Button: %d\n", num, button);
 * }
 * @endcode
 */
NK_API nk_bool nk_gamepad_any_button_released(struct nk_gamepads* gamepads, int num, int* out_num, enum nk_gamepad_button* out_button);

/**
 * Get the first gamepad button that is currently held down.
 *
 * @param gamepads The associated gamepad system.
 * @param num The gamepad number to check against. Provide -1 to check all gamepads.
 * @param out_num The gamepad number that the button is down on.
 * @param out_button The button that is down.
 *
 * @return True or False depending on whether or not a button is down.
 *
 * @code
 * int num;
 * enum nk_gamepad_button button;
 * if (nk_gamepad_any_button_down(gamepads, -1, &num, &button)) {
 *   printf("Gamepad: %d. Button: %d\n", num, button);
 * }
 * @endcode
 */
NK_API nk_bool nk_gamepad_any_button_down(struct nk_gamepads* gamepads, int num, int* out_num, enum nk_gamepad_button* out_button);

/**
 * Get the human-readable name of a gamepad button.
 *
 * Uses the input source's button_name callback if available, otherwise falls
 * back to built-in names ("A", "B", "Start", etc.).
 *
 * @param gamepads The associated gamepad system. May be NULL to use built-in names only.
 * @param button The button to get the name of.
 *
 * @return The name of the button, or NULL if invalid.
 *
 * @code
 * printf("Button: %s\n", nk_gamepad_button_name(&gamepads, NK_GAMEPAD_BUTTON_A)); // "A"
 * @endcode
 */
NK_API const char* nk_gamepad_button_name(struct nk_gamepads* gamepads, enum nk_gamepad_button button);

/**
 * Get the human-readable name of a gamepad axis.
 *
 * @param gamepads The associated gamepad system. Can be NULL to use built-in names.
 * @param axis The axis to get the name for.
 * @return The name of the axis, or NULL if the axis is invalid.
 */
NK_API const char* nk_gamepad_axis_name(struct nk_gamepads* gamepads, enum nk_gamepad_axis axis);

/**
 * Invoke a button press or release event for the specified gamepad.
 *
 * @param gamepads The associated gamepad system.
 * @param num The gamepad number.
 * @param button The button to invoke.
 * @param down True to indicate a button press, false to indicate a button release.
 */
NK_API void nk_gamepad_button(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button, nk_bool down);

/**
 * Set the value of an axis for the specified gamepad.
 *
 * @param gamepads The associated gamepad system.
 * @param num The gamepad number.
 * @param axis The axis to set.
 * @param value The axis value. Sticks range from -1.0 to 1.0, triggers from 0.0 to 1.0.
 */
NK_API void nk_gamepad_axis(struct nk_gamepads* gamepads, int num, enum nk_gamepad_axis axis, float value);

/**
 * Get the current value of an axis for the specified gamepad.
 *
 * @param gamepads The associated gamepad system.
 * @param num The gamepad number. -1 will return the first non-zero value across all available gamepads.
 * @param axis The axis to query.
 *
 * @return The axis value. Sticks range from -1.0 to 1.0, triggers from 0.0 to 1.0. Returns 0.0 if unavailable.
 */
NK_API float nk_gamepad_get_axis(struct nk_gamepads* gamepads, int num, enum nk_gamepad_axis axis);

/**
 * Returns the amount of gamepads that could become available.
 *
 * @param gamepads The associated gamepad system.
 *
 * @return The amount of gamepads.
 *
 * @see NK_GAMEPAD_MAX
 */
NK_API int nk_gamepad_count(struct nk_gamepads* gamepads);

/**
 * Get the name of the specified gamepad.
 *
 * @param gamepads The associated gamepad system.
 * @param num The gamepad number.
 *
 * @return The name of the gamepad.
 */
NK_API const char* nk_gamepad_name(struct nk_gamepads* gamepads, int num);

/**
 * Get the input source of the specified gamepad.
 *
 * @param gamepads The associated gamepad system.
 *
 * @return A pointer to the specified gamepad's input source.
 */
NK_API struct nk_gamepad_input_source* nk_gamepad_input_source(struct nk_gamepads* gamepads);

/**
 * Set the input source of the gamepad system.
 *
 * The gamepad system must already be initialized. The old input source is freed before the new one
 * is initialized, and button and axis state is carried over to the gamepads that are still available.
 * Carried over buttons do not report pressed or released events on the next nk_gamepad_update(), so
 * switching sources while a button is held does not trigger it.
 *
 * If the new input source fails to initialize, the previous input source is re-initialized and its
 * state restored. If that also fails, the gamepad system falls back to the "none" input source, so
 * that its context and callbacks remain valid.
 *
 * @param gamepads The associated gamepad system.
 * @param input_source The input source to set.
 * @return True if the input source was set, false otherwise.
 *
 * @see nk_gamepad_none_input_source()
 */
NK_API nk_bool nk_gamepad_set_input_source(struct nk_gamepads* gamepads, struct nk_gamepad_input_source input_source);

/**
 * Check whether the active input source supports the given capabilities.
 *
 * Lets an application discover at runtime what its backend can do, instead of
 * hard-coding the differences between them. For example, pntr reports no axes,
 * and only SDL3 provides per-controller button names.
 *
 * @param gamepads The associated gamepad system.
 * @param capabilities A bitmask of one or more enum nk_gamepad_capability flags.
 *
 * @return True if the input source supports *every* requested capability, false otherwise.
 *
 * @code
 * if (nk_gamepad_input_source_supports(&gamepads, NK_GAMEPAD_CAP_AXES)) {
 *   float x = nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X);
 * }
 * @endcode
 *
 * @see enum nk_gamepad_capability
 */
NK_API nk_bool nk_gamepad_input_source_supports(struct nk_gamepads* gamepads, unsigned int capabilities);

/**
 * An null-terminated array of the available compiled gamepad input sources.
 */
extern nk_gamepad_input_source_fn nk_gamepad_input_sources[];

/**
 * Returns the number of available compiled gamepad input sources.
 *
 * @return The count of entries in nk_gamepad_input_sources[], not counting the NULL terminator.
 */
NK_API int nk_gamepad_input_source_count(void);

#ifdef __cplusplus
}
#endif

#endif

#if defined(NK_GAMEPAD_IMPLEMENTATION) && !defined(NK_GAMEPAD_HEADER_ONLY)
#ifndef NK_GAMEPAD_IMPLEMENTATION_ONCE
#define NK_GAMEPAD_IMPLEMENTATION_ONCE

// Platform detection.
#if !defined(NK_GAMEPAD_SDL) && \
    !defined(NK_GAMEPAD_SDL3) && \
    !defined(NK_GAMEPAD_GLFW) && \
    !defined(NK_GAMEPAD_RAYLIB) && \
    !defined(NK_GAMEPAD_PNTR) && \
    !defined(NK_GAMEPAD_KEYBOARD) && \
    !defined(NK_GAMEPAD_MOUSE) && \
    !defined(NK_GAMEPAD_NONE)
    #if defined(NK_SDL_RENDERER_IMPLEMENTATION) || defined(NK_SDL_GL2_IMPLEMENTATION) || defined(NK_SDL_GL3_IMPLEMENTATION) || defined(NK_SDL_GLES2_IMPLEMENTATION)
        #define NK_GAMEPAD_SDL
    #elif defined(NK_SDL3_RENDERER_IMPLEMENTATION) || defined(NK_SDL3_GL2_IMPLEMENTATION) || defined(NK_SDL3_GL3_IMPLEMENTATION) || defined(NK_SDL3_GLES2_IMPLEMENTATION)
        #define NK_GAMEPAD_SDL3
    #elif defined(NK_GLFW_RENDERER_IMPLEMENTATION) || defined(NK_GLFW_GL2_IMPLEMENTATION) || defined(NK_GLFW_GL3_IMPLEMENTATION) || defined(GLFW_INCLUDE_VULKAN)
        #define NK_GAMEPAD_GLFW
    #elif defined(RAYLIB_NUKLEAR_IMPLEMENTATION) || defined(NK_RAYLIB_IMPLEMENTATION)
        #define NK_GAMEPAD_RAYLIB
    #elif defined(PNTR_NUKLEAR_IMPLEMENTATION)
        #define NK_GAMEPAD_PNTR
    #endif
#endif

// Include all the enabled platform-specific implementations.
#ifdef NK_GAMEPAD_SDL
#include "nuklear_gamepad_sdl.h"
#endif
#ifdef NK_GAMEPAD_SDL3
#include "nuklear_gamepad_sdl3.h"
#endif
#ifdef NK_GAMEPAD_GLFW
#include "nuklear_gamepad_glfw.h"
#endif
#ifdef NK_GAMEPAD_RAYLIB
#include "nuklear_gamepad_raylib.h"
#endif
#ifdef NK_GAMEPAD_PNTR
#include "nuklear_gamepad_pntr.h"
#endif
#ifdef NK_GAMEPAD_KEYBOARD
#include "nuklear_gamepad_keyboard.h"
#endif
#ifdef NK_GAMEPAD_MOUSE
#include "nuklear_gamepad_mouse.h"
#endif

// Gamepad Source: None - Always available
#include "nuklear_gamepad_none.h"

nk_gamepad_input_source_fn nk_gamepad_input_sources[] = {
#ifdef NK_GAMEPAD_SDL
    &nk_gamepad_sdl_input_source,
#endif
#ifdef NK_GAMEPAD_SDL3
    &nk_gamepad_sdl3_input_source,
#endif
#ifdef NK_GAMEPAD_GLFW
    &nk_gamepad_glfw_input_source,
#endif
#ifdef NK_GAMEPAD_RAYLIB
    &nk_gamepad_raylib_input_source,
#endif
#ifdef NK_GAMEPAD_PNTR
    &nk_gamepad_pntr_input_source,
#endif
#ifdef NK_GAMEPAD_KEYBOARD
    &nk_gamepad_keyboard_input_source,
#endif
#ifdef NK_GAMEPAD_MOUSE
    &nk_gamepad_mouse_input_source,
#endif

    // Dummy Gamepad Source
    &nk_gamepad_none_input_source,

    // NULL terminator
    NULL,
};

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NK_GAMEPAD_DEFAULT_INPUT_SOURCE
/**
 * The default input source to use for the gamepad when using nk_gamepad_init().
 *
 * When not explicitly set, will be the first available input source.
 *
 * @see nk_gamepad_init()
 * @see nk_gamepad_input_sources
 */
#define NK_GAMEPAD_DEFAULT_INPUT_SOURCE nk_gamepad_input_sources[0]
#endif

NK_API nk_bool nk_gamepad_init(struct nk_gamepads* gamepads, struct nk_context* ctx, void* user_data) {
    return nk_gamepad_init_with_source(gamepads, ctx, NK_GAMEPAD_DEFAULT_INPUT_SOURCE(user_data));
}

NK_API nk_bool nk_gamepad_init_with_source(struct nk_gamepads* gamepads, struct nk_context* ctx, struct nk_gamepad_input_source input_source) {
    if (gamepads == NULL) {
        return nk_false;
    }

    // Initialize the gamepads as a default state.
    nk_zero(gamepads, sizeof(struct nk_gamepads));
    gamepads->ctx = ctx;
    gamepads->input_source = input_source;

    // Set the default state for all gamepads.
    const char* name_prefix = NK_GAMEPAD_NAME_PREFIX;
    int name_prefix_len = nk_strlen(name_prefix);
    for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
        // Name, truncated to fit within NK_GAMEPAD_NAME_SIZE.
        int len = 0;
        char number[24];
        char* name = gamepads->gamepads[i].name;
        for (int j = 0; j < name_prefix_len && len < NK_GAMEPAD_NAME_SIZE - 1; j++) {
            name[len++] = name_prefix[j];
        }

        // Add the # of the controller to the name.
        nk_itoa(number, (long)(i + 1));
        for (int j = 0; number[j] != '\0' && len < NK_GAMEPAD_NAME_SIZE - 1; j++) {
            name[len++] = number[j];
        }
        name[len] = '\0';
    }

    // Run the init() callback, or update() if it's not available.
    if (input_source.init != NULL) {
        if (input_source.init(gamepads, input_source.user_data) == nk_false) {
            nk_zero(gamepads, sizeof(struct nk_gamepads));
            return nk_false;
        }
    }
    else if (gamepads->input_source.update != NULL) {
        gamepads->input_source.update(gamepads, gamepads->input_source.user_data);
    }

    // Set all the states as the same as their previous states so that they don't trigger any events.
    for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
        gamepads->gamepads[i].buttons_prev = gamepads->gamepads[i].buttons;
    }

    return nk_true;
}

NK_API void nk_gamepad_free(struct nk_gamepads* gamepads) {
    if (gamepads == NULL) {
        return;
    }

    // Tell the runner that we are freeing the gamepads.
    if (gamepads->input_source.free != NULL) {
        gamepads->input_source.free(gamepads, gamepads->input_source.user_data);
    }

    // Reset the default state of the gamepad data.
    nk_zero(gamepads, sizeof(struct nk_gamepads));
}

NK_API void nk_gamepad_button(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button, nk_bool down) {
    if (gamepads == NULL || num < 0 || num >= NK_GAMEPAD_MAX || button < 0 || button >= NK_GAMEPAD_BUTTON_LAST) {
        return;
    }
    if (gamepads->gamepads[num].available == nk_false) {
        return;
    }

    if (down) {
        gamepads->gamepads[num].buttons |= NK_GAMEPAD_BUTTON_FLAG(button);
    }
    else {
        gamepads->gamepads[num].buttons &= (unsigned int)~NK_GAMEPAD_BUTTON_FLAG(button);
    }
}

NK_API void nk_gamepad_axis(struct nk_gamepads* gamepads, int num, enum nk_gamepad_axis axis, float value) {
    if (gamepads == NULL || num < 0 || num >= NK_GAMEPAD_MAX || axis < 0 || axis >= NK_GAMEPAD_AXIS_LAST) {
        return;
    }
    if (gamepads->gamepads[num].available == nk_false) {
        return;
    }
    if (axis == NK_GAMEPAD_AXIS_LEFT_TRIGGER || axis == NK_GAMEPAD_AXIS_RIGHT_TRIGGER) {
        if (value < 0.0f) value = 0.0f;
        else if (value > 1.0f) value = 1.0f;
    } else {
        if (value < -1.0f) value = -1.0f;
        else if (value > 1.0f) value = 1.0f;
    }
    gamepads->gamepads[num].axes[axis] = value;
}

NK_API float nk_gamepad_get_axis(struct nk_gamepads* gamepads, int num, enum nk_gamepad_axis axis) {
    if (gamepads == NULL || axis < 0 || axis >= NK_GAMEPAD_AXIS_LAST) {
        return 0.0f;
    }

    if (num < 0) {
        for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
            if (gamepads->gamepads[i].available && gamepads->gamepads[i].axes[axis] != 0.0f) {
                return gamepads->gamepads[i].axes[axis];
            }
        }
        return 0.0f;
    }

    if (num >= NK_GAMEPAD_MAX || gamepads->gamepads[num].available == nk_false) {
        return 0.0f;
    }

    return gamepads->gamepads[num].axes[axis];
}

NK_API void nk_gamepad_update(struct nk_gamepads* gamepads) {
    if (gamepads == NULL) {
        return;
    }

    for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
        if (gamepads->gamepads[i].available == nk_false) {
            continue;
        }
        gamepads->gamepads[i].buttons_prev = gamepads->gamepads[i].buttons;
        gamepads->gamepads[i].buttons = 0;
        nk_zero(gamepads->gamepads[i].axes, sizeof(gamepads->gamepads[i].axes));
    }

    if (gamepads->input_source.update != NULL) {
        gamepads->input_source.update(gamepads, gamepads->input_source.user_data);
    }

    // Carried over buttons are only seen as previously down if the new input source still reports them.
    for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
        gamepads->gamepads[i].buttons_prev &= gamepads->gamepads[i].buttons | ~gamepads->gamepads[i].buttons_carried;
        gamepads->gamepads[i].buttons_carried = 0;
    }
}

NK_API nk_bool nk_gamepad_is_button_down(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button) {
    if (gamepads == NULL || button < 0 || button >= NK_GAMEPAD_BUTTON_LAST) {
        return nk_false;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (nk_gamepad_is_button_down(gamepads, num, button)) {
                return nk_true;
            }
        }
        return nk_false;
    }

    if (num >= NK_GAMEPAD_MAX || gamepads->gamepads[num].available == nk_false) {
        return nk_false;
    }

    return (gamepads->gamepads[num].buttons & NK_GAMEPAD_BUTTON_FLAG(button)) != 0;
}

NK_API nk_bool nk_gamepad_is_button_pressed(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button) {
    if (gamepads == NULL || button < 0 || button >= NK_GAMEPAD_BUTTON_LAST) {
        return nk_false;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (nk_gamepad_is_button_pressed(gamepads, num, button)) {
                return nk_true;
            }
        }
        return nk_false;
    }

    if (num >= NK_GAMEPAD_MAX || gamepads->gamepads[num].available == nk_false) {
        return nk_false;
    }

    return ((gamepads->gamepads[num].buttons_prev & NK_GAMEPAD_BUTTON_FLAG(button)) == 0 &&
			(gamepads->gamepads[num].buttons & NK_GAMEPAD_BUTTON_FLAG(button)) != 0);
}

NK_API nk_bool nk_gamepad_is_button_released(struct nk_gamepads* gamepads, int num, enum nk_gamepad_button button) {
    if (gamepads == NULL || button < 0 || button >= NK_GAMEPAD_BUTTON_LAST) {
        return nk_false;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (nk_gamepad_is_button_released(gamepads, num, button)) {
                return nk_true;
            }
        }
        return nk_false;
    }

    if (num >= NK_GAMEPAD_MAX || gamepads->gamepads[num].available == nk_false) {
        return nk_false;
    }

    return ((gamepads->gamepads[num].buttons & NK_GAMEPAD_BUTTON_FLAG(button)) == 0 &&
			(gamepads->gamepads[num].buttons_prev & NK_GAMEPAD_BUTTON_FLAG(button)) != 0);
}

NK_API int nk_gamepad_count(struct nk_gamepads* gamepads) {
    if (gamepads == NULL) {
        return 0;
    }

    return NK_GAMEPAD_MAX;
}

NK_API void nk_gamepad_set_available(struct nk_gamepads* gamepads, int num, nk_bool available) {
    if (gamepads == NULL) {
        return;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            nk_gamepad_set_available(gamepads, num, available);
        }
    }
    else if (num < NK_GAMEPAD_MAX) {
        gamepads->gamepads[num].available = available;

        // Clear any held state so a reconnect does not report phantom presses or releases.
        if (available == nk_false) {
            gamepads->gamepads[num].buttons = 0;
            gamepads->gamepads[num].buttons_prev = 0;
            nk_zero(gamepads->gamepads[num].axes, sizeof(gamepads->gamepads[num].axes));
        }
    }
}

NK_API const char* nk_gamepad_name(struct nk_gamepads* gamepads, int num) {
    if (gamepads == NULL || num < 0 || num >= NK_GAMEPAD_MAX || gamepads->gamepads[num].available == nk_false) {
        return NULL;
    }

    if (gamepads->input_source.name) {
        return gamepads->input_source.name(gamepads, num, gamepads->input_source.user_data);
    }
    else {
        return gamepads->gamepads[num].name;
    }
}

NK_API struct nk_gamepad_input_source* nk_gamepad_input_source(struct nk_gamepads* gamepads) {
    if (gamepads == NULL) {
        return NULL;
    }

    return &gamepads->input_source;
}

NK_API nk_bool nk_gamepad_any_button_pressed(struct nk_gamepads* gamepads, int num, int* out_num, enum nk_gamepad_button* out_button) {
    if (gamepads == NULL || num >= NK_GAMEPAD_MAX) {
        return nk_false;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (nk_gamepad_any_button_pressed(gamepads, num, out_num, out_button)) {
                return nk_true;
            }
        }

        return nk_false;
    }

    if (gamepads->gamepads[num].available == nk_false) {
        return nk_false;
    }

    for (int button = NK_GAMEPAD_BUTTON_FIRST; button < NK_GAMEPAD_BUTTON_LAST; button++) {
        if (nk_gamepad_is_button_pressed(gamepads, num, (enum nk_gamepad_button)button)) {
            if (out_num != NULL) {
                *out_num = num;
            }
            if (out_button != NULL) {
                *out_button = (enum nk_gamepad_button)button;
            }
            return nk_true;
        }
    }

    return nk_false;
}

NK_API nk_bool nk_gamepad_any_button_released(struct nk_gamepads* gamepads, int num, int* out_num, enum nk_gamepad_button* out_button) {
    if (gamepads == NULL || num >= NK_GAMEPAD_MAX) {
        return nk_false;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (nk_gamepad_any_button_released(gamepads, num, out_num, out_button)) {
                return nk_true;
            }
        }

        return nk_false;
    }

    if (gamepads->gamepads[num].available == nk_false) {
        return nk_false;
    }

    for (int button = NK_GAMEPAD_BUTTON_FIRST; button < NK_GAMEPAD_BUTTON_LAST; button++) {
        if (nk_gamepad_is_button_released(gamepads, num, (enum nk_gamepad_button)button)) {
            if (out_num != NULL) {
                *out_num = num;
            }
            if (out_button != NULL) {
                *out_button = (enum nk_gamepad_button)button;
            }
            return nk_true;
        }
    }

    return nk_false;
}

NK_API nk_bool nk_gamepad_any_button_down(struct nk_gamepads* gamepads, int num, int* out_num, enum nk_gamepad_button* out_button) {
    if (gamepads == NULL || num >= NK_GAMEPAD_MAX) {
        return nk_false;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (nk_gamepad_any_button_down(gamepads, num, out_num, out_button)) {
                return nk_true;
            }
        }
        return nk_false;
    }

    if (gamepads->gamepads[num].available == nk_false) {
        return nk_false;
    }

    for (int button = NK_GAMEPAD_BUTTON_FIRST; button < NK_GAMEPAD_BUTTON_LAST; button++) {
        if (nk_gamepad_is_button_down(gamepads, num, (enum nk_gamepad_button)button)) {
            if (out_num != NULL) {
                *out_num = num;
            }
            if (out_button != NULL) {
                *out_button = (enum nk_gamepad_button)button;
            }
            return nk_true;
        }
    }

    return nk_false;
}

NK_API const char* nk_gamepad_button_name(struct nk_gamepads* gamepads, enum nk_gamepad_button button) {
    if (gamepads != NULL && gamepads->input_source.button_name != NULL) {
        return gamepads->input_source.button_name(gamepads, button, gamepads->input_source.user_data);
    }
    switch (button) {
        case NK_GAMEPAD_BUTTON_UP:    return "Up";
        case NK_GAMEPAD_BUTTON_DOWN:  return "Down";
        case NK_GAMEPAD_BUTTON_LEFT:  return "Left";
        case NK_GAMEPAD_BUTTON_RIGHT: return "Right";
        case NK_GAMEPAD_BUTTON_A:     return "A";
        case NK_GAMEPAD_BUTTON_B:     return "B";
        case NK_GAMEPAD_BUTTON_X:     return "X";
        case NK_GAMEPAD_BUTTON_Y:     return "Y";
        case NK_GAMEPAD_BUTTON_LB:    return "LB";
        case NK_GAMEPAD_BUTTON_RB:    return "RB";
        case NK_GAMEPAD_BUTTON_BACK:  return "Back";
        case NK_GAMEPAD_BUTTON_START: return "Start";
        case NK_GAMEPAD_BUTTON_GUIDE: return "Guide";
        case NK_GAMEPAD_BUTTON_L2:    return "L2";
        case NK_GAMEPAD_BUTTON_R2:    return "R2";
        case NK_GAMEPAD_BUTTON_L3:    return "L3";
        case NK_GAMEPAD_BUTTON_R3:    return "R3";
        default:                      return NULL;
    }
}

NK_API const char* nk_gamepad_axis_name(struct nk_gamepads* gamepads, enum nk_gamepad_axis axis) {
    if (gamepads != NULL && gamepads->input_source.axis_name != NULL) {
        return gamepads->input_source.axis_name(gamepads, axis, gamepads->input_source.user_data);
    }
    switch (axis) {
        case NK_GAMEPAD_AXIS_LEFT_X:        return "Left Stick X";
        case NK_GAMEPAD_AXIS_LEFT_Y:        return "Left Stick Y";
        case NK_GAMEPAD_AXIS_RIGHT_X:       return "Right Stick X";
        case NK_GAMEPAD_AXIS_RIGHT_Y:       return "Right Stick Y";
        case NK_GAMEPAD_AXIS_LEFT_TRIGGER:  return "Left Trigger";
        case NK_GAMEPAD_AXIS_RIGHT_TRIGGER: return "Right Trigger";
        default:                            return NULL;
    }
}

NK_API nk_bool nk_gamepad_is_available(struct nk_gamepads* gamepads, int num) {
    if (gamepads == NULL) {
        return nk_false;
    }

    if (num < 0) {
        for (num = 0; num < NK_GAMEPAD_MAX; num++) {
            if (gamepads->gamepads[num].available) {
                return nk_true;
            }
        }
        return nk_false;
    }

    if (num >= NK_GAMEPAD_MAX) {
        return nk_false;
    }

    return gamepads->gamepads[num].available;
}

NK_API nk_bool nk_gamepad_set_input_source(struct nk_gamepads* gamepads, struct nk_gamepad_input_source input_source) {
    if (gamepads == NULL) {
        return nk_false;
    }

    // Keep the old state, and free the old input source before initializing the new one.
    struct nk_gamepads old_gamepads;
    NK_MEMCPY(&old_gamepads, gamepads, sizeof(struct nk_gamepads));
    nk_gamepad_free(gamepads);

    // Initialize the new input source, restoring the previous one if it fails.
    nk_bool result = nk_true;
    if (nk_gamepad_init_with_source(gamepads, old_gamepads.ctx, input_source) == nk_false) {
        result = nk_false;
        if (nk_gamepad_init_with_source(gamepads, old_gamepads.ctx, old_gamepads.input_source) == nk_false) {
            // The previous source failed too, so fall back to the none source to stay usable.
            nk_gamepad_init_with_source(gamepads, old_gamepads.ctx, nk_gamepad_none_input_source(NULL));
        }
    }

    // Copy button and axis state over to the gamepads that are still available.
    for (int i = 0; i < NK_GAMEPAD_MAX; i++) {
        if (gamepads->gamepads[i].available == nk_false) {
            continue;
        }
        gamepads->gamepads[i].buttons = old_gamepads.gamepads[i].buttons;
        gamepads->gamepads[i].buttons_prev = old_gamepads.gamepads[i].buttons_prev;
        gamepads->gamepads[i].buttons_carried = old_gamepads.gamepads[i].buttons;
        NK_MEMCPY(gamepads->gamepads[i].axes, old_gamepads.gamepads[i].axes, sizeof(gamepads->gamepads[i].axes));
    }

    return result;
}

NK_API nk_bool nk_gamepad_input_source_supports(struct nk_gamepads* gamepads, unsigned int capabilities) {
    if (gamepads == NULL || capabilities == 0) {
        return nk_false;
    }

    return (gamepads->input_source.capabilities & capabilities) == capabilities ? nk_true : nk_false;
}

NK_API int nk_gamepad_input_source_count(void) {
    int i = 0;
    while (nk_gamepad_input_sources[i] != NULL) i++;
    return i;
}

#ifdef __cplusplus
}
#endif

#endif  // NK_GAMEPAD_IMPLEMENTATION_ONCE
#endif  // NK_GAMEPAD_IMPLEMENTATION
