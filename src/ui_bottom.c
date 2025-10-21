// Bottom screen UI using citro2d: world list + inventory (4x9 visible) + hotbar (1x9)


#include "ui_bottom.h"
#include <citro2d.h>
#include <string.h>
#include <stdio.h>
#include "world/world.h"
#include "blocks/block.h"


#define INV_ROWS 4
#define INV_COLS 9
#define HOTBAR_SLOTS 9


static C2D_SpriteSheet sprites;
static C2D_Font font;


// Inventory state
static uint8_t inventory[INV_ROWS * INV_COLS];
static uint8_t hotbar[HOTBAR_SLOTS];
static int selected_hotbar = 0;


// World list UI state (simple fixed list)
#define MAX_WORLDS 8
static char world_names[MAX_WORLDS][32];
static int world_count = 0;
static int selected_world = 0;


static void ui_populate_demo_worlds(void) {
// In a full implementation we'd read directories from filesystem; for demo add sample names
strncpy(world_names[0], "DemoWorld", 31);
strncpy(world_names[1], "Island01", 31);
world_count = 2;
}


void ui_bottom_init(void) {
C2D_Init(NULL);
font = C2D_FontLoadMem((void*)romfs_get_file("/font.bin"), 0); // placeholder — ensure font in romfs
ui_populate_demo_worlds();


// init inventory with a few items
for (int i=0;i<INV_ROWS*INV_COLS;i++) inventory[i] = 0;
for (int i=0;i<HOTBAR_SLOTS;i++) hotbar[i] = 0;
hotbar[0] = 1; // dirt
hotbar[1] = 2; // grass
}


static void draw_world_list(void) {
C2D_TargetClear(NULL, C2D_Color32(80,80,80,255));
C2D_DrawText(&C2D_TextBufNew(4096), font, 18, 10, 10, 0, 0, "Worlds:");
for (int i=0;i<world_count;i++) {
int y = 30 + i*20;
char buf[64];
snprintf(buf, sizeof(buf), "%c %s", (i==selected_world)?'>':' ', world_names[i]);
C2D_DrawText(&C2D_TextBufNew(4096), font, 14, 20, y, 0, 0, buf);
}
}


static void draw_inventory(void) {
int base_y = 120;
int slot_w = 28;
int slot_h = 20;
for (int r=0;r<INV_ROWS;r++) for (int c=0;c<INV_COLS;c++) {
int idx = r*INV_COLS + c;
int x = 8 + c*(slot_w+4);
int y = base_y + r*(slot_h+4);
C2D_DrawRectSolid(x, y, 0, slot_w, slot_h, C2D_Color32(140,140,140,255));
const BlockDef* b = block_from_id(inventory[idx]);
if (b) {
char nbuf[32]; snprintf(nbuf, sizeof(nbuf), "%s", b->name);
C2D_DrawText(&C2D_TextBufNew(4096), font, 10, x+2, y+2, 0, 0, nbuf);
}
}