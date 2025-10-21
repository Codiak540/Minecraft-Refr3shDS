#ifndef BLOCK_H
#define BLOCK_H


#include <stdint.h>
#include <stdbool.h>


typedef enum { SIDE_TOP, SIDE_BOTTOM, SIDE_LEFT, SIDE_RIGHT, SIDE_FRONT, SIDE_BACK } BlockSide;
typedef enum { ORIENT_NONE, ORIENT_NORTH, ORIENT_SOUTH, ORIENT_WEST, ORIENT_EAST } BlockOrientation;


typedef struct {
uint8_t id; // assigned at registration
const char *name;
uint8_t r,g,b; // fallback color
const char *(*get_texture)(BlockSide side, BlockOrientation orient);
BlockOrientation default_orientation;
} BlockDef;


#define MAX_BLOCKS 256


void register_block(const BlockDef* bdef);
const BlockDef* block_from_id(uint8_t id);
uint8_t next_block_id(void);


void blocks_register_all(void);


#endif // BLOCK_H