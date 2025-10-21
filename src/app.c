#include <3ds.h>
#include <stdio.h>
#include "app.h"
#include "input.h"
#include "render_top.h"
#include "ui_bottom.h"
#include "world/world.h"
#include "blocks/block.h"


static bool running = true;


void app_init(void) {
gfxInitDefault();
consoleInit(GFX_BOTTOM, NULL);


citro3dInit();
citro2dInit();


input_init();
render_top_init();
ui_bottom_init();


blocks_register_all();
world_init();


printf("MicroCraft initialized.
");
}


void app_run(void) {
while (aptMainLoop() && running) {
hidScanInput();
input_update();


if (input_get_exit()) break;


world_update();


// Render top (3D world)
render_top_begin();
render_top_draw_world();
render_top_draw_crosshair();
render_top_end();


// Render bottom (UI)
ui_bottom_frame();


gfxSwapBuffers();
gspWaitForVBlank();
}
}


void app_shutdown(void) {
world_shutdown();
ui_bottom_shutdown();
render_top_shutdown();
citro2dExit();
citro3dExit();
gfxExit();
}