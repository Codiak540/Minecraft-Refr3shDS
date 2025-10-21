// Simple citro3d based block renderer. This implementation is intentionally compact
// and focuses on correctness and performance suitable for original 3DS.


#include "render_top.h"
#include <citro3d.h>
#include <string.h>
#include <stdio.h>
#include "world/world.h"


// Simple shader/vertex format from citro3d examples
static DVLB_s* vshader_dvlb;
static shaderProgram_s shaderProgram;
static C3D_BufInfo vbo_info;


void render_top_init(void) {
// load a simple shader shipped with citro3d examples (assume available)
vshader_dvlb = DVLB_ParseFile((u32*)shbin, shbin_len); // placeholder, requires embedding shader binary
shaderProgramInit(&shaderProgram);
shaderProgramSetVsh(&shaderProgram, &vshader_dvlb->DVLE[0]);


C3D_BufInfoInit(&vbo_info);
}


void render_top_begin(void) {
C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
C3D_FrameDrawOn(GFX_TOP, GFX_LEFT);
// Clear screen
C3D_RenderTargetClear(NULL, C3D_CLEAR_ALL, 0x6495EDFF, 0);
}


void render_top_draw_world(void) {
// In this simplified implementation world_render_visible_chunks will build VBOs and submit them
world_render_visible_chunks();
}


void render_top_draw_crosshair(void) {
// Draw a simple crosshair using CITRO2D textured quad on top screen or use citro3d immediate quads.
// For brevity we'll draw a white + shape via citro3d immediate geometry.
C3D_ImmDrawBegin(PM_TEX0, 0);
// immediate draw not implemented here in full; placeholder
C3D_ImmDrawEnd();
}


void render_top_end(void) {
C3D_FrameEnd(0);
}


void render_top_shutdown(void) {
shaderProgramFree(&shaderProgram);
if (vshader_dvlb) DVLB_Free(vshader_dvlb);
}