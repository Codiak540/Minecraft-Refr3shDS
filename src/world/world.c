// World management + VBO generation for chunks. Uses the chunk interface for data storage.


#include "world.h"
#include "chunk.h"
#include <citro3d.h>
#include <stdlib.h>
#include <stdio.h>


#define MAX_ACTIVE_CHUNKS 27


typedef struct ChunkRender {
Chunk chunk;
C3D_BufInfo bufinfo;
void *vbo_mem;
size_t vbo_size;
bool has_vbo;
} ChunkRender;


static ChunkRender active[MAX_ACTIVE_CHUNKS];
static int active_count = 0;


static void build_vbo_for_chunk(ChunkRender* cr) {
// Free previous VBO memory
if (cr->has_vbo && cr->vbo_mem) linearFree(cr->vbo_mem);
// Build a simple VBO: iterate blocks, add quad verts only for visible faces
// Each face = 6 vertices (two triangles), each vertex includes position (3 floats) + uv (2 floats)
const size_t max_faces = CHUNK_SIZE_X*CHUNK_SIZE_Y*CHUNK_SIZE_Z*6; // upper bound
const size_t vert_size = sizeof(float)*5;
size_t estimated_size = max_faces * 6 * vert_size;
cr->vbo_mem = linearAlloc(estimated_size);
float *ptr = (float*)cr->vbo_mem;
size_t used = 0;


for (int x=0;x<CHUNK_SIZE_X;x++) for (int y=0;y<CHUNK_SIZE_Y;y++) for (int z=0;z<CHUNK_SIZE_Z;z++) {
uint8_t id = chunk_get_block(&cr->chunk, x,y,z);
if (id==0) continue; // air
// For each of 6 faces, if neighbor is air -> add face
// We'll add a single-colored quad using block id as color in vertex attributes or use atlas UV 0
// For brevity, create a single small quad per block center (not accurate cube) — but demonstrates pipeline
float vx = (cr->chunk.x * CHUNK_SIZE_X + x);
float vy = (cr->chunk.y * CHUNK_SIZE_Y + y);
float vz = (cr->chunk.z * CHUNK_SIZE_Z + z);
// simple billboard quad (2 triangles)
float s = 0.5f;
// tri 1
*ptr++ = vx - s; *ptr