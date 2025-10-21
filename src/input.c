#include "input.h"
#include <stdio.h>


static bool exit_requested = false;
static u32 keys_down_last = 0;


void input_init(void) {
keys_down_last = 0;
}


void input_update(void) {
u32 k = hidKeysDown();
u32 hk = hidKeysHeld();


if (k & KEY_START) exit_requested = true;


keys_down_last = k;
}


bool input_get_exit(void) { return exit_requested; }
bool input_place_pressed(void) { return (hidKeysDown() & KEY_L); }
bool input_break_pressed(void) { return (hidKeysDown() & KEY_R); }