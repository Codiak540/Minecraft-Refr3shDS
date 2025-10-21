#ifndef CHUNK_H
#define CHUNK_H
#include <stdint.h>

#define CHUNK_SIZE_X 16
#define CHUNK_SIZE_Y 16
#define CHUNK_SIZE_Z 16

typedef struct {
int16_t x, y, z; // chunk coords
uint8_t blocks[CHUNK_SIZE_X * CHUNK_SIZE_Y * CHUNK_SIZE_Z];
bool dirty;
} Chunk;

void chunk_init(Chunk* c, int16_t cx, int16_t cy, int16_t cz);
uint8_t chunk_get_block(const Chunk* c, int x,int y,int z);
void chunk_set_block(Chunk* c, int x,int y,int z, uint8_t id);

#endif