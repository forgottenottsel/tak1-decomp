#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0022a950(void *console, const char *name);
extern s32 av1_fn_0022ad28(void *console, const char *name, void *owner);
extern s32 av1_fn_0022adc8(void *console, void *owner);
extern void av1_fn_0022b5c0(void *console, const char *group, const char *name, void *value, s32 low, s32 high, s32 flags, s32 changed, f32 step);
extern s32 av1_g_004283ac;
extern f32 av1_gp_00428184; /* distance */
extern f32 av1_gp_00428188; /* height */
extern f32 av1_gp_0042818c; /* least height */
extern f32 av1_gp_00428190; /* greatest height */
extern f32 av1_gp_00428194; /* lead distance */
extern f32 av1_gp_00428198; /* lead height */
extern f32 av1_gp_0042819c; /* lead gain */
extern u8 av1_g_004281a0[]; /* "PlatCam" */
extern u8 av1_g_004281a8[]; /* "Distance" */
extern u8 av1_g_004281b8[]; /* "Height" */
extern u8 av1_g_004281c0[]; /* "MinHeight" */
extern u8 av1_g_004281d0[]; /* "MaxHeight" */
extern u8 av1_g_004281e0[]; /* "LeadDistance" */
extern u8 av1_g_004281f0[]; /* "LeadHeight" */
extern u8 av1_g_00428200[]; /* "LeadGain" */

#define CONSOLE PS2_PTR(av1_g_004283ac)
#define GROUP ((const char *)av1_g_004281a0)

typedef struct { u8 pad0[0x14]; f32 height; f32 distance; } PlatformCamera;

#define TUNE(name, value) \
    av1_fn_0022b5c0(CONSOLE, GROUP, (const char *)(name), &(value), 0, 0, -1, 0, 1.0f)

/* Registers the camera's settings with the debug console and takes over their values. */
void func_00224A50(PlatformCamera *self, void *owner) {
    av1_fn_0022a950(CONSOLE, GROUP);
    av1_fn_0022ad28(CONSOLE, GROUP, owner);
    TUNE(av1_g_004281a8, av1_gp_00428184);
    TUNE(av1_g_004281b8, av1_gp_00428188);
    TUNE(av1_g_004281c0, av1_gp_0042818c);
    TUNE(av1_g_004281d0, av1_gp_00428190);
    TUNE(av1_g_004281e0, av1_gp_00428194);
    TUNE(av1_g_004281f0, av1_gp_00428198);
    TUNE(av1_g_00428200, av1_gp_0042819c);
    av1_fn_0022adc8(CONSOLE, owner);
    av1_fn_0022a950(CONSOLE, GROUP);
    av1_fn_0022a950(CONSOLE, GROUP);
    self->height = av1_gp_00428188;
    self->distance = av1_gp_00428184;
}
