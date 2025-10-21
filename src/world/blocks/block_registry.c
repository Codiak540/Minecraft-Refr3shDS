#include "block.h"

// Each block provides a small function that returns texture filenames for each side.

void register_grass_block(void) {
    static const char *grass_top = "grass_top.png";
    static const char *grass_side = "grass_side.png";
    static const char *dirt = "dirt.png";
    const char* grass_get_texture(BlockSide side, BlockOrientation orient) {
        (void)orient;
        switch (side) {
            case SIDE_TOP: return grass_top;
            case SIDE_BOTTOM: return dirt;
            default: return grass_side;
        }
    }

    BlockDef b = {0};
    b.id = next_block_id();
    b.name = "grass";
    b.r = 95; b.g = 159; b.b = 53;
    b.get_texture = grass_get_texture;
    b.default_orientation = ORIENT_NONE;
    register_block(&b);
}

void register_dirt_block(void) {
    const char* dirt_get_texture(BlockSide side, BlockOrientation orient) { (void)side; (void)orient; return "dirt.png"; }
    BlockDef b = {0}; b.id = next_block_id(); b.name = "dirt"; b.r=120;b.g=85;b.b=60; b.get_texture = dirt_get_texture; b.default_orientation = ORIENT_NONE; register_block(&b);
}

void register_stone_block(void) {
    const char* stone_get_texture(BlockSide s, BlockOrientation o) { (void)s;(void)o; return "stone.png"; }
    BlockDef b = {0}; b.id = next_block_id(); b.name = "stone"; b.r=100;b.g=100;b.b=100; b.get_texture = stone_get_texture; b.default_orientation = ORIENT_NONE; register_block(&b);
}

void register_wood_block(void) {
    const char* wood_get_texture(BlockSide s, BlockOrientation o) { (void)s;(void)o; return "wood.png"; }
    BlockDef b = {0}; b.id = next_block_id(); b.name = "wood"; b.r=150;b.g=110;b.b=70; b.get_texture = wood_get_texture; b.default_orientation = ORIENT_NONE; register_block(&b);
}

void register_glass_block(void) {
    const char* glass_get_texture(BlockSide s, BlockOrientation o) { (void)s;(void)o; return "glass.png"; }
    BlockDef b = {0}; b.id = next_block_id(); b.name = "glass"; b.r=200;b.g=220;b.b=240; b.get_texture = glass_get_texture; b.default_orientation = ORIENT_NONE; register_block(&b);
}

void register_sand_block(void) {
    const char* sand_get_texture(BlockSide s, BlockOrientation o) { (void)s;(void)o; return "sand.png"; }
    BlockDef b = {0}; b.id = next_block_id(); b.name = "sand"; b.r=220;b.g=210;b.b=150; b.get_texture = sand_get_texture; b.default_orientation = ORIENT_NONE; register_block(&b);
}