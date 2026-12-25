#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042b988;  /* the registry */
extern u8 av1_g_00422368[]; /* "EnvironmentalAI" */
extern u8 av1_g_00422378[]; /* "Plants" */
extern void av1_fn_00287ce0(void);
extern s32 av1_fn_00349470(s32 registry, s32 on);
extern s32 av1_fn_00349b00(s32 registry);
extern s32 av1_fn_0034ab30(s32 registry, const u8 *name);
extern s32 av1_fn_0034b260(s32 registry, s32 node, s32 unused);

typedef struct {
    u8 pad_0000[0x38f0];
    s32 registration; /* 0x38f0 */
} Level;

/* Takes the level's own entries out of the registry. */
void func_0013DBC8(Level *level) {
    av1_fn_00349470(av1_g_0042b988, 1);
    av1_fn_0034b260(av1_g_0042b988, level->registration, 0);
    level->registration = 0;
    av1_fn_0034ab30(av1_g_0042b988, av1_g_00422378);
    av1_fn_0034ab30(av1_g_0042b988, av1_g_00422368);
    av1_fn_00287ce0();
    av1_fn_00349b00(av1_g_0042b988);
}
