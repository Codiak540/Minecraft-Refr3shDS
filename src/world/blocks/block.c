#include "block.h"
#include <stdio.h>


static BlockDef registry[MAX_BLOCKS];
static int registry_count = 0;


void register_block(const BlockDef* bdef) {
if (registry_count >= MAX_BLOCKS) {
printf("[block] registry full, cannot register %s\n", bdef->name);
return;
}
registry[registry_count] = *bdef;
registry[registry_count].id = (uint8_t)registry_count;
printf("[block] registered '%s' as id %d\n", registry[registry_count].name, registry_count);
registry_count++;
}


const BlockDef* block_from_id(uint8_t id) {
if (id >= registry_count) return NULL;
return &registry[id];
}


uint8_t next_block_id(void) {
return (uint8_t)registry_count;
}


// Forward declarations for example block registration functions (implemented in block_registry.c)
void register_grass_block(void);
void register_dirt_block(void);
void register_stone_block(void);
void register_wood_block(void);
void register_glass_block(void);
void register_sand_block(void);


void blocks_register_all(void) {
// Call each block's registration function
register_grass_block();
register_dirt_block();
register_stone_block();
register_wood_block();
register_glass_block();
register_sand_block();
}