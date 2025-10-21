#include "chunk.h"
#include <string.h>


void chunk_init(Chunk* c, int16_t cx, int16_t cy, int16_t cz) {
c->x = cx; c->y = cy; c->z = cz;
memset(c->blocks, 0, sizeof(c->blocks));
c->dirty = true;
}


uint8_t chunk_get_block(const Chunk* c, int x,int y,int z) {
if (x<0||y<0||z<0||x>=CHUNK_SIZE_X||y>=CHUNK_SIZE_Y||z>=CHUNK_SIZE_Z) return 0;
return c->blocks[(y*CHUNK_SIZE_Z + z)*CHUNK_SIZE_X + x];
}


void chunk_set_block(Chunk* c, int x,int y,int z, uint8_t id) {
if (x<0||y<0||z<0||x>=CHUNK_SIZE_X||y>=CHUNK_SIZE_Y||z>=CHUNK_SIZE_Z) return;
c->blocks[(y*CHUNK_SIZE_Z + z)*CHUNK_SIZE_X + x] = id;
c->dirty = true;
}