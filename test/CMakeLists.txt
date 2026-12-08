# nuklear_gamepad_test
add_executable(nuklear_gamepad_test nuklear_gamepad_test.c)

# C99 Standard
set_property(TARGET nuklear_gamepad_test PROPERTY C_STANDARD 99)
set_property(TARGET nuklear_gamepad_test PROPERTY C_STANDARD_REQUIRED TRUE)
set_property(TARGET nuklear_gamepad_test PROPERTY C_EXTENSIONS OFF)

# Strict Warnings and Errors
if(MSVC)
    target_compile_options(nuklear_gamepad_test PRIVATE /W4 /WX /UNDEBUG)
else()
    target_compile_options(nuklear_gamepad_test PRIVATE -Wall -Wextra -Wpedantic -UNDEBUG)
endif()

# Set up the test
list(APPEND CMAKE_CTEST_ARGUMENTS "--output-on-failure")
set(CTEST_OUTPUT_ON_FAILURE TRUE)
add_test(NAME nuklear_gamepad_test COMMAND nuklear_gamepad_test)
