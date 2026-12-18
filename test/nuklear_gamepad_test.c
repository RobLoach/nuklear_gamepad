#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NK_ASSERT(cond) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "Assertion failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            exit(1); \
        } \
    } while (0)

#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_IMPLEMENTATION
#include "../vendor/nuklear/nuklear.h"

#define NK_GAMEPAD_IMPLEMENTATION
#define NK_GAMEPAD_KEYBOARD
#define NK_GAMEPAD_MOUSE
#include "../nuklear_gamepad.h"

// A custom input source that only reports the first gamepad, and tracks how many are live.
static int test_source_live = 0;

static nk_bool test_source_init(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    // The previous input source must be freed before a new one is initialized.
    NK_ASSERT(test_source_live == 0);
    test_source_live++;
    nk_gamepad_set_available(gamepads, 0, nk_true);
    return nk_true;
}

static void test_source_free(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(gamepads);
    NK_UNUSED(user_data);
    test_source_live--;
}

static nk_bool test_source_init_fail(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(gamepads);
    NK_UNUSED(user_data);
    return nk_false;
}

// A custom input source that only initializes while it is allowed to.
static nk_bool test_source_allowed = nk_true;

static nk_bool test_source_init_flaky(struct nk_gamepads* gamepads, void* user_data) {
    NK_UNUSED(user_data);
    if (test_source_allowed == nk_false) {
        return nk_false;
    }
    nk_gamepad_set_available(gamepads, 0, nk_true);
    return nk_true;
}

int main(void) {
    struct nk_context ctx;
    struct nk_gamepads gamepads;
    NK_UNUSED(nk_inv_sqrt); // Small fix for unused function
    printf("nuklear_gamepad_test\n");
    printf("--------------------\n");

    // NK_GAMEPAD_VERSION macros
    NK_ASSERT(NK_GAMEPAD_VERSION_MAJOR == 1);
    NK_ASSERT(NK_GAMEPAD_VERSION_MINOR == 2);
    NK_ASSERT(NK_GAMEPAD_VERSION_PATCH == 0);
    NK_ASSERT(strcmp(NK_GAMEPAD_VERSION, "1.2.0") == 0);

    // NK_GAMEPAD_BUTTON is used with int flags, so we need it to be <32
    NK_ASSERT(NK_GAMEPAD_BUTTON_LAST < (32 - 1));

    // Initialize the Nuklear context
    nk_init_default(&ctx, 0);

    // Set up the gamepads.
    printf("nk_gamepad_init()\n");
    nk_gamepad_init(&gamepads, &ctx, NULL);

    printf("nk_gamepad_input_source_count()\n");
    NK_ASSERT(nk_gamepad_input_source_count() >= 1);

    printf("nk_gamepad_count()\n");
    NK_ASSERT(nk_gamepad_count(&gamepads) == NK_GAMEPAD_MAX);

    printf("nk_gamepad_is_available()\n");
    {
        NK_ASSERT(nk_gamepad_is_available(&gamepads, 0) == nk_true);
        NK_ASSERT(nk_gamepad_is_available(&gamepads, 1) == nk_false);
        NK_ASSERT(nk_gamepad_is_available(&gamepads, -1) == nk_true);
    }

    printf("nk_gamepad_set_available()\n");
    {
        nk_gamepad_set_available(&gamepads, 0, nk_true);
        NK_ASSERT(nk_gamepad_is_available(&gamepads, 0) == nk_true);
        NK_ASSERT(nk_gamepad_is_available(&gamepads, 1) == nk_false);
        nk_gamepad_set_available(&gamepads, -1, nk_true);
        NK_ASSERT(nk_gamepad_is_available(&gamepads, 0) == nk_true);
        NK_ASSERT(nk_gamepad_is_available(&gamepads, 1) == nk_true);
    }

    printf("nk_gamepad_name()\n");
    {
        const char* controller_name = nk_gamepad_name(&gamepads, 0);
        NK_ASSERT(controller_name != NULL);
        NK_ASSERT(strcmp(controller_name, "Keyboard") == 0);
    }

    {
        const char* controller_name = nk_gamepad_name(&gamepads, 1);
        NK_ASSERT(controller_name == NULL);
    }

    // Update the state of the gamepads.
    printf("nk_gamepad_update()\n");
    nk_gamepad_update(&gamepads);

    // Make sure the buttons are not pushed.
    NK_ASSERT(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_false);
    NK_ASSERT(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_B) == nk_false);

    // Manually state that a button was pushed.
    printf("nk_gamepad_button()\n");
    nk_gamepad_button(&gamepads, 0, NK_GAMEPAD_BUTTON_A, nk_true);
    NK_ASSERT(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_true);
    NK_ASSERT(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_B) == nk_false);
    NK_ASSERT(nk_gamepad_is_button_down(&gamepads, -1, NK_GAMEPAD_BUTTON_A) == nk_true);
    NK_ASSERT(nk_gamepad_is_button_down(&gamepads, -1, NK_GAMEPAD_BUTTON_B) == nk_false);

    // Invalid button values are safely rejected.
    printf("invalid button values\n");
    {
        nk_gamepad_button(&gamepads, 0, NK_GAMEPAD_BUTTON_INVALID, nk_true);
        nk_gamepad_button(&gamepads, 0, NK_GAMEPAD_BUTTON_LAST, nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_INVALID) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_LAST) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_down(&gamepads, -1, NK_GAMEPAD_BUTTON_INVALID) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_pressed(&gamepads, 0, NK_GAMEPAD_BUTTON_INVALID) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_pressed(&gamepads, 0, NK_GAMEPAD_BUTTON_LAST) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_pressed(&gamepads, -1, NK_GAMEPAD_BUTTON_LAST) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_released(&gamepads, 0, NK_GAMEPAD_BUTTON_INVALID) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_released(&gamepads, 0, NK_GAMEPAD_BUTTON_LAST) == nk_false);
    }

    // nk_gamepad_any_button_pressed()
    {
        int num = 9999;
        enum nk_gamepad_button button = NK_GAMEPAD_BUTTON_B;
        NK_ASSERT(nk_gamepad_any_button_pressed(&gamepads, -1, &num, &button) == nk_true);
        NK_ASSERT(num == 0);
        NK_ASSERT(button == NK_GAMEPAD_BUTTON_A);
    }

    // Update the state so that the release checks can be processed
    nk_gamepad_update(&gamepads);

    // nk_gamepad_any_button_released()
    {
        int num = 9999;
        enum nk_gamepad_button button = NK_GAMEPAD_BUTTON_B;
        NK_ASSERT(!nk_gamepad_is_button_down(&gamepads, -1, NK_GAMEPAD_BUTTON_A));
        NK_ASSERT(nk_gamepad_is_button_released(&gamepads, -1, NK_GAMEPAD_BUTTON_A));
        NK_ASSERT(!nk_gamepad_is_button_released(&gamepads, -1, NK_GAMEPAD_BUTTON_B));
        NK_ASSERT(nk_gamepad_any_button_released(&gamepads, -1, &num, &button) == nk_true);
        NK_ASSERT(num == 0);
        NK_ASSERT(button == NK_GAMEPAD_BUTTON_A);
    }

    // nk_gamepad_button_name()
    NK_ASSERT(strcmp(nk_gamepad_button_name(NULL, NK_GAMEPAD_BUTTON_B), "B") == 0);
    NK_ASSERT(strcmp(nk_gamepad_button_name(NULL, NK_GAMEPAD_BUTTON_START), "Start") == 0);
    NK_ASSERT(strcmp(nk_gamepad_button_name(&gamepads, NK_GAMEPAD_BUTTON_UP), "Up") == 0);
    NK_ASSERT(strcmp(nk_gamepad_button_name(&gamepads, NK_GAMEPAD_BUTTON_A), "Ctrl") == 0);

    // nk_gamepad_axis_name()
    NK_ASSERT(strcmp(nk_gamepad_axis_name(NULL, NK_GAMEPAD_AXIS_LEFT_X), "Left Stick X") == 0);
    NK_ASSERT(strcmp(nk_gamepad_axis_name(NULL, NK_GAMEPAD_AXIS_RIGHT_TRIGGER), "Right Trigger") == 0);
    NK_ASSERT(strcmp(nk_gamepad_axis_name(&gamepads, NK_GAMEPAD_AXIS_LEFT_Y), "Left Stick Y") == 0);
    NK_ASSERT(nk_gamepad_axis_name(NULL, NK_GAMEPAD_AXIS_INVALID) == NULL);

    // keyboard: F-key and Alt names
    {
        struct nk_gamepad_keyboard_map fmap = {
            .keys[NK_GAMEPAD_BUTTON_A] = NK_KEY_F5,
            .keys[NK_GAMEPAD_BUTTON_B] = NK_KEY_ALT,
        };
        struct nk_gamepads kbd_gamepads;
        nk_gamepad_init_with_source(&kbd_gamepads, &ctx, nk_gamepad_keyboard_input_source(&fmap));
        NK_ASSERT(strcmp(nk_gamepad_button_name(&kbd_gamepads, NK_GAMEPAD_BUTTON_A), "F5") == 0);
        NK_ASSERT(strcmp(nk_gamepad_button_name(&kbd_gamepads, NK_GAMEPAD_BUTTON_B), "Alt") == 0);
        nk_gamepad_free(&kbd_gamepads);
    }

    // keyboard: a NULL context does not crash the update
    printf("nk_gamepad_keyboard_update() with NULL ctx\n");
    {
        struct nk_gamepads null_gamepads;
        nk_zero(&null_gamepads, sizeof(null_gamepads));
        nk_gamepad_keyboard_update(&null_gamepads, NULL);
        nk_gamepad_keyboard_update(NULL, NULL);
    }

    // keyboard: an initialized custom map with no entries maps nothing
    printf("nk_gamepad_keyboard_map_init()\n");
    {
        struct nk_gamepad_keyboard_map emap;
        struct nk_gamepads kbd_gamepads;
        int pressed_num;
        enum nk_gamepad_button pressed_button;
        nk_gamepad_keyboard_map_init(&emap);
        nk_gamepad_init_with_source(&kbd_gamepads, &ctx, nk_gamepad_keyboard_input_source(&emap));
        ctx.input.keyboard.text[0] = 'a';
        ctx.input.keyboard.text[1] = 'Z';
        ctx.input.keyboard.text[2] = '1';
        ctx.input.keyboard.text_len = 3;
        nk_gamepad_update(&kbd_gamepads);
        NK_ASSERT(nk_gamepad_any_button_pressed(&kbd_gamepads, -1, &pressed_num, &pressed_button) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_down(&kbd_gamepads, 0, NK_GAMEPAD_BUTTON_UP) == nk_false);
        ctx.input.keyboard.text_len = 0;
        nk_gamepad_free(&kbd_gamepads);
    }

    // keyboard: L2/R2/L3/R3 have default char mappings
    printf("keyboard L2/R2/L3/R3 defaults\n");
    {
        struct nk_gamepads kbd_gamepads;
        nk_gamepad_init_with_source(&kbd_gamepads, &ctx, nk_gamepad_keyboard_input_source(NULL));
        ctx.input.keyboard.text[0] = 'e';
        ctx.input.keyboard.text[1] = 'R';
        ctx.input.keyboard.text[2] = 'd';
        ctx.input.keyboard.text[3] = 'F';
        ctx.input.keyboard.text_len = 4;
        nk_gamepad_update(&kbd_gamepads);
        NK_ASSERT(nk_gamepad_is_button_down(&kbd_gamepads, 0, NK_GAMEPAD_BUTTON_L2) == nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&kbd_gamepads, 0, NK_GAMEPAD_BUTTON_R2) == nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&kbd_gamepads, 0, NK_GAMEPAD_BUTTON_L3) == nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&kbd_gamepads, 0, NK_GAMEPAD_BUTTON_R3) == nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&kbd_gamepads, 0, NK_GAMEPAD_BUTTON_UP) == nk_false);
        NK_ASSERT(strcmp(nk_gamepad_button_name(&kbd_gamepads, NK_GAMEPAD_BUTTON_L2), "E") == 0);
        NK_ASSERT(strcmp(nk_gamepad_button_name(&kbd_gamepads, NK_GAMEPAD_BUTTON_R2), "R") == 0);
        NK_ASSERT(strcmp(nk_gamepad_button_name(&kbd_gamepads, NK_GAMEPAD_BUTTON_L3), "D") == 0);
        NK_ASSERT(strcmp(nk_gamepad_button_name(&kbd_gamepads, NK_GAMEPAD_BUTTON_R3), "F") == 0);
        ctx.input.keyboard.text_len = 0;
        nk_gamepad_free(&kbd_gamepads);
    }

    // nk_gamepad_mouse D-pad threshold
    printf("nk_gamepad_mouse D-pad threshold\n");
    {
        // Custom map: default sensitivity, no button bindings
        struct nk_gamepad_mouse_map map = { .sensitivity = NK_GAMEPAD_MOUSE_SENSITIVITY };
        for (int j = 0; j < NK_BUTTON_MAX; j++) {
            map.buttons[j] = NK_GAMEPAD_BUTTON_INVALID;
        }

        // Full positive x-delta triggers RIGHT only
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.x = map.sensitivity;
        gamepads.ctx->input.mouse.delta.y = 0.0f;
        nk_gamepad_mouse_update(&gamepads, &map);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_RIGHT) == nk_true);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_LEFT)  == nk_false);

        // Full negative x-delta triggers LEFT only
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.x = -map.sensitivity;
        gamepads.ctx->input.mouse.delta.y = 0.0f;
        nk_gamepad_mouse_update(&gamepads, &map);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_LEFT)  == nk_true);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_RIGHT) == nk_false);

        // Half deflection does not trigger D-pad
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.x = map.sensitivity * 0.5f;
        gamepads.ctx->input.mouse.delta.y = 0.0f;
        nk_gamepad_mouse_update(&gamepads, &map);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_RIGHT) == nk_false);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_LEFT)  == nk_false);

        // Different sensitivity: delta equal to sensitivity triggers
        map.sensitivity = 6.0f;
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.x = 6.0f;
        gamepads.ctx->input.mouse.delta.y = 6.0f;
        nk_gamepad_mouse_update(&gamepads, &map);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_RIGHT) == nk_true);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_DOWN)  == nk_true);
    }

    // nk_gamepad_mouse zero-initialized map falls back to default sensitivity
    printf("nk_gamepad_mouse zero-initialized map\n");
    {
        struct nk_gamepad_mouse_map zmap = {0};

        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.x = NK_GAMEPAD_MOUSE_SENSITIVITY * 0.5f;
        gamepads.ctx->input.mouse.delta.y = -NK_GAMEPAD_MOUSE_SENSITIVITY;
        nk_gamepad_mouse_update(&gamepads, &zmap);
        float ax = nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X);
        float ay = nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_Y);
        // ax == ax rejects NaN without requiring math.h
        assert(ax == ax && ay == ay);
        assert(ax == 0.5f);
        assert(ay == -1.0f);
    }

    // nk_gamepad_mouse_map_init() fills the map with the defaults
    printf("nk_gamepad_mouse_map_init()\n");
    {
        struct nk_gamepad_mouse_map imap;
        nk_zero(&imap, sizeof(imap));
        nk_gamepad_mouse_map_init(&imap);
        assert(imap.sensitivity == NK_GAMEPAD_MOUSE_SENSITIVITY);
        assert(imap.buttons[NK_BUTTON_LEFT]   == NK_GAMEPAD_BUTTON_A);
        assert(imap.buttons[NK_BUTTON_RIGHT]  == NK_GAMEPAD_BUTTON_B);
        assert(imap.buttons[NK_BUTTON_MIDDLE] == NK_GAMEPAD_BUTTON_X);
        assert(imap.buttons[NK_BUTTON_DOUBLE] == NK_GAMEPAD_BUTTON_Y);
        assert(imap.buttons[NK_BUTTON_X1]     == NK_GAMEPAD_BUTTON_LB);
        assert(imap.buttons[NK_BUTTON_X2]     == NK_GAMEPAD_BUTTON_RB);
        nk_gamepad_mouse_map_init(NULL);
    }

    // nk_gamepad_mouse: a mouse button mapped to a D-pad direction is not overwritten by movement
    printf("nk_gamepad_mouse D-pad button mapping\n");
    {
        struct nk_gamepad_mouse_map dmap;
        nk_gamepad_mouse_map_init(&dmap);
        dmap.buttons[NK_BUTTON_LEFT] = NK_GAMEPAD_BUTTON_UP;

        // Mapped button held with no movement registers the D-pad direction
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.x = 0.0f;
        gamepads.ctx->input.mouse.delta.y = 0.0f;
        gamepads.ctx->input.mouse.buttons[NK_BUTTON_LEFT].down = nk_true;
        nk_gamepad_mouse_update(&gamepads, &dmap);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_UP) == nk_true);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_DOWN) == nk_false);

        // Releasing the mapped button releases the D-pad direction
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.buttons[NK_BUTTON_LEFT].down = nk_false;
        nk_gamepad_mouse_update(&gamepads, &dmap);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_UP) == nk_false);

        // Movement still drives the D-pad while the mapped button is released
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.y = -dmap.sensitivity;
        nk_gamepad_mouse_update(&gamepads, &dmap);
        assert(nk_gamepad_is_button_down(&gamepads, 0, NK_GAMEPAD_BUTTON_UP) == nk_true);
        gamepads.ctx->input.mouse.delta.y = 0.0f;
    }

    // nk_gamepad_mouse: scroll maps to the right stick, wheel-up as stick up
    printf("nk_gamepad_mouse scroll\n");
    {
        nk_gamepad_update(&gamepads);
        gamepads.ctx->input.mouse.delta.x = 0.0f;
        gamepads.ctx->input.mouse.delta.y = 0.0f;

        // One notch up
        gamepads.ctx->input.mouse.scroll_delta.x = 0.0f;
        gamepads.ctx->input.mouse.scroll_delta.y = 1.0f;
        nk_gamepad_mouse_update(&gamepads, NULL);
        assert(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_Y) == -1.0f);
        assert(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_X) == 0.0f);

        // One notch down
        gamepads.ctx->input.mouse.scroll_delta.y = -1.0f;
        nk_gamepad_mouse_update(&gamepads, NULL);
        assert(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_Y) == 1.0f);

        // Horizontal scroll
        gamepads.ctx->input.mouse.scroll_delta.x = 1.0f;
        gamepads.ctx->input.mouse.scroll_delta.y = 0.0f;
        nk_gamepad_mouse_update(&gamepads, NULL);
        assert(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_X) == 1.0f);
        assert(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_Y) == 0.0f);

        // Multiple notches are clamped to a full deflection
        gamepads.ctx->input.mouse.scroll_delta.x = -3.0f;
        nk_gamepad_mouse_update(&gamepads, NULL);
        assert(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_X) == -1.0f);

        gamepads.ctx->input.mouse.scroll_delta.x = 0.0f;
        gamepads.ctx->input.mouse.scroll_delta.y = 0.0f;
    }

    // nk_gamepad_axis() / nk_gamepad_get_axis()
    printf("nk_gamepad_axis()\n");
    nk_gamepad_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X, 0.75f);
    NK_ASSERT(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X) == 0.75f);
    NK_ASSERT(nk_gamepad_get_axis(&gamepads, -1, NK_GAMEPAD_AXIS_LEFT_X) == 0.75f);
    NK_ASSERT(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_INVALID) == 0.0f);
    nk_gamepad_update(&gamepads);
    NK_ASSERT(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X) == 0.0f);

    // Unplugging a gamepad clears its state, so a reconnect has no phantom input
    printf("nk_gamepad_set_available() clears state\n");
    {
        nk_gamepad_set_available(&gamepads, 1, nk_true);
        nk_gamepad_button(&gamepads, 1, NK_GAMEPAD_BUTTON_A, nk_true);
        nk_gamepad_axis(&gamepads, 1, NK_GAMEPAD_AXIS_LEFT_X, 0.5f);
        nk_gamepad_set_available(&gamepads, 1, nk_false);
        nk_gamepad_set_available(&gamepads, 1, nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&gamepads, 1, NK_GAMEPAD_BUTTON_A) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_pressed(&gamepads, 1, NK_GAMEPAD_BUTTON_A) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_released(&gamepads, 1, NK_GAMEPAD_BUTTON_A) == nk_false);
        NK_ASSERT(nk_gamepad_get_axis(&gamepads, 1, NK_GAMEPAD_AXIS_LEFT_X) == 0.0f);
    }

    // Triggers always report 0..1, whatever range the platform used
    printf("NK_GAMEPAD_TRIGGER_THRESHOLD\n");
    {
        NK_ASSERT(NK_GAMEPAD_TRIGGER_THRESHOLD > 0.0f);
        NK_ASSERT(NK_GAMEPAD_TRIGGER_THRESHOLD < 1.0f);

        // A released trigger on a -1..1 platform remaps to 0.0f
        nk_gamepad_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_TRIGGER, (-1.0f + 1.0f) * 0.5f);
        NK_ASSERT(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_TRIGGER) == 0.0f);

        // A half-pressed trigger stays half, rather than clamping away to zero
        nk_gamepad_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_TRIGGER, (0.0f + 1.0f) * 0.5f);
        NK_ASSERT(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_LEFT_TRIGGER) == 0.5f);

        // Out-of-range trigger values clamp into 0..1
        nk_gamepad_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_TRIGGER, -0.5f);
        NK_ASSERT(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_TRIGGER) == 0.0f);
        nk_gamepad_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_TRIGGER, 1.5f);
        NK_ASSERT(nk_gamepad_get_axis(&gamepads, 0, NK_GAMEPAD_AXIS_RIGHT_TRIGGER) == 1.0f);

        // The shoulder and trigger button names line up with the enum
        NK_ASSERT(strcmp(nk_gamepad_button_name(NULL, NK_GAMEPAD_BUTTON_LB), "LB") == 0);
        NK_ASSERT(strcmp(nk_gamepad_button_name(NULL, NK_GAMEPAD_BUTTON_RB), "RB") == 0);
        NK_ASSERT(strcmp(nk_gamepad_button_name(NULL, NK_GAMEPAD_BUTTON_L2), "L2") == 0);
        NK_ASSERT(strcmp(nk_gamepad_button_name(NULL, NK_GAMEPAD_BUTTON_R2), "R2") == 0);
    }

    // nk_gamepad_input_source_supports()
    printf("nk_gamepad_input_source_supports()\n");
    {
        // The keyboard names its own buttons, but has no axes and no hotplug.
        NK_ASSERT(nk_gamepad_input_source_supports(&gamepads, NK_GAMEPAD_CAP_BUTTON_NAMES) == nk_true);
        NK_ASSERT(nk_gamepad_input_source_supports(&gamepads, NK_GAMEPAD_CAP_AXES) == nk_false);
        NK_ASSERT(nk_gamepad_input_source_supports(&gamepads, NK_GAMEPAD_CAP_HOTPLUG) == nk_false);
        NK_ASSERT(nk_gamepad_input_source_supports(&gamepads, NK_GAMEPAD_CAP_RUMBLE) == nk_false);

        // Invalid queries are rejected.
        NK_ASSERT(nk_gamepad_input_source_supports(NULL, NK_GAMEPAD_CAP_AXES) == nk_false);
        NK_ASSERT(nk_gamepad_input_source_supports(&gamepads, 0) == nk_false);
    }

    // The mouse reports axes as well as button names.
    {
        struct nk_gamepads mouse_gamepads;
        nk_gamepad_init_with_source(&mouse_gamepads, &ctx, nk_gamepad_mouse_input_source(NULL));
        NK_ASSERT(nk_gamepad_input_source_supports(&mouse_gamepads, NK_GAMEPAD_CAP_AXES) == nk_true);
        NK_ASSERT(nk_gamepad_input_source_supports(&mouse_gamepads, NK_GAMEPAD_CAP_BUTTON_NAMES) == nk_true);
        // All requested capabilities must be present for the query to pass.
        NK_ASSERT(nk_gamepad_input_source_supports(&mouse_gamepads,
            NK_GAMEPAD_CAP_AXES | NK_GAMEPAD_CAP_BUTTON_NAMES) == nk_true);
        NK_ASSERT(nk_gamepad_input_source_supports(&mouse_gamepads,
            NK_GAMEPAD_CAP_AXES | NK_GAMEPAD_CAP_HOTPLUG) == nk_false);
        nk_gamepad_free(&mouse_gamepads);
    }

    // The "none" input source supports nothing at all.
    {
        struct nk_gamepads none_gamepads;
        nk_gamepad_init_with_source(&none_gamepads, &ctx, nk_gamepad_none_input_source(NULL));
        NK_ASSERT(nk_gamepad_input_source_supports(&none_gamepads, NK_GAMEPAD_CAP_AXES) == nk_false);
        NK_ASSERT(nk_gamepad_input_source_supports(&none_gamepads, NK_GAMEPAD_CAP_HOTPLUG) == nk_false);
        NK_ASSERT(nk_gamepad_input_source_supports(&none_gamepads, NK_GAMEPAD_CAP_BUTTON_NAMES) == nk_false);
        nk_gamepad_free(&none_gamepads);
    }

    // nk_gamepad_set_input_source()
    printf("nk_gamepad_set_input_source()\n");
    {
        struct nk_gamepads switch_gamepads;
        struct nk_gamepad_input_source test_source = { .init = test_source_init, .free = test_source_free };
        struct nk_gamepad_input_source fail_source = { .init = test_source_init_fail };

        NK_ASSERT(nk_gamepad_set_input_source(NULL, test_source) == nk_false);

        // Start with state on two gamepads.
        NK_ASSERT(nk_gamepad_init_with_source(&switch_gamepads, &ctx, test_source) == nk_true);
        NK_ASSERT(test_source_live == 1);
        nk_gamepad_set_available(&switch_gamepads, 1, nk_true);
        nk_gamepad_button(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A, nk_true);
        nk_gamepad_button(&switch_gamepads, 1, NK_GAMEPAD_BUTTON_B, nk_true);
        nk_gamepad_axis(&switch_gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X, 0.5f);
        nk_gamepad_axis(&switch_gamepads, 1, NK_GAMEPAD_AXIS_LEFT_X, 0.25f);

        // Re-selecting the source frees the old one first, and keeps the context.
        NK_ASSERT(nk_gamepad_set_input_source(&switch_gamepads, test_source) == nk_true);
        NK_ASSERT(test_source_live == 1);
        NK_ASSERT(switch_gamepads.ctx == &ctx);

        // State is carried over only to gamepads the new source reports as available.
        NK_ASSERT(nk_gamepad_is_available(&switch_gamepads, 0) == nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_true);
        NK_ASSERT(nk_gamepad_get_axis(&switch_gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X) == 0.5f);
        NK_ASSERT(nk_gamepad_is_available(&switch_gamepads, 1) == nk_false);
        NK_ASSERT(switch_gamepads.gamepads[1].buttons == 0);
        NK_ASSERT(switch_gamepads.gamepads[1].buttons_prev == 0);
        NK_ASSERT(switch_gamepads.gamepads[1].axes[NK_GAMEPAD_AXIS_LEFT_X] == 0.0f);

        // A source that fails to initialize leaves the previous source in place.
        NK_ASSERT(nk_gamepad_set_input_source(&switch_gamepads, fail_source) == nk_false);
        NK_ASSERT(test_source_live == 1);
        NK_ASSERT(switch_gamepads.ctx == &ctx);
        NK_ASSERT(switch_gamepads.input_source.init == test_source_init);
        NK_ASSERT(nk_gamepad_is_available(&switch_gamepads, 0) == nk_true);

        // Held button and axis state survives a failed switch.
        NK_ASSERT(nk_gamepad_is_button_down(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_true);
        NK_ASSERT(nk_gamepad_get_axis(&switch_gamepads, 0, NK_GAMEPAD_AXIS_LEFT_X) == 0.5f);

        nk_gamepad_free(&switch_gamepads);
        NK_ASSERT(test_source_live == 0);
    }

    // When both the new and the previous source fail, fall back to the none source.
    {
        struct nk_gamepads switch_gamepads;
        struct nk_gamepad_input_source flaky_source = { .init = test_source_init_flaky };
        struct nk_gamepad_input_source fail_source = { .init = test_source_init_fail };

        test_source_allowed = nk_true;
        NK_ASSERT(nk_gamepad_init_with_source(&switch_gamepads, &ctx, flaky_source) == nk_true);
        NK_ASSERT(nk_gamepad_is_available(&switch_gamepads, 0) == nk_true);

        test_source_allowed = nk_false;
        NK_ASSERT(nk_gamepad_set_input_source(&switch_gamepads, fail_source) == nk_false);
        NK_ASSERT(switch_gamepads.ctx == &ctx);
        NK_ASSERT(switch_gamepads.input_source.id == NK_GAMEPAD_INPUT_SOURCE_NONE);
        NK_ASSERT(nk_gamepad_is_available(&switch_gamepads, -1) == nk_false);

        // The struct is still usable.
        nk_gamepad_update(&switch_gamepads);
        NK_ASSERT(strcmp(switch_gamepads.gamepads[0].name, "Controller 1") == 0);
        test_source_allowed = nk_true;
        NK_ASSERT(nk_gamepad_set_input_source(&switch_gamepads, flaky_source) == nk_true);
        NK_ASSERT(nk_gamepad_is_available(&switch_gamepads, 0) == nk_true);
        nk_gamepad_free(&switch_gamepads);
    }

    // Switching sources does not report pressed or released edges for carried over buttons.
    {
        struct nk_gamepads switch_gamepads;
        NK_ASSERT(nk_gamepad_init_with_source(&switch_gamepads, &ctx, nk_gamepad_mouse_input_source(NULL)) == nk_true);
        nk_input_begin(&ctx);
        nk_input_button(&ctx, NK_BUTTON_LEFT, 0, 0, nk_true);
        nk_input_end(&ctx);
        nk_gamepad_update(&switch_gamepads);
        NK_ASSERT(nk_gamepad_is_button_down(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_true);

        // The keyboard never reports A, so it is neither pressed nor released.
        NK_ASSERT(nk_gamepad_set_input_source(&switch_gamepads, nk_gamepad_keyboard_input_source(NULL)) == nk_true);
        NK_ASSERT(nk_gamepad_is_button_down(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_true);
        nk_gamepad_update(&switch_gamepads);
        NK_ASSERT(nk_gamepad_is_button_down(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_pressed(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_false);
        NK_ASSERT(nk_gamepad_is_button_released(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_false);

        // Re-selecting the mouse while A is held does not press it again, but releasing it does.
        NK_ASSERT(nk_gamepad_set_input_source(&switch_gamepads, nk_gamepad_mouse_input_source(NULL)) == nk_true);
        nk_gamepad_update(&switch_gamepads);
        NK_ASSERT(nk_gamepad_set_input_source(&switch_gamepads, nk_gamepad_mouse_input_source(NULL)) == nk_true);
        nk_gamepad_update(&switch_gamepads);
        NK_ASSERT(nk_gamepad_is_button_down(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_true);
        NK_ASSERT(nk_gamepad_is_button_pressed(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_false);
        nk_input_begin(&ctx);
        nk_input_button(&ctx, NK_BUTTON_LEFT, 0, 0, nk_false);
        nk_input_end(&ctx);
        nk_gamepad_update(&switch_gamepads);
        NK_ASSERT(nk_gamepad_is_button_released(&switch_gamepads, 0, NK_GAMEPAD_BUTTON_A) == nk_true);
        nk_gamepad_free(&switch_gamepads);
    }

    printf("nk_gamepad_free()\n");
    nk_gamepad_free(&gamepads);

    nk_free(&ctx);

    printf("--------------------\n");
    printf("nuklear_gamepad_test: Tests passed!\n");

    return 0;
}
