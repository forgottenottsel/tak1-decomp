#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00437330[];
extern s32 av1_gp_004289dc;
extern s32 av1_gp_004289fc;
extern void av1_fn_0024ce38(void);
extern void av1_fn_0025cfc8(s32);
extern void av1_fn_0025cfd0(s32, s32);
extern void av1_fn_0025cff0(s32, s32);
extern void av1_fn_0025d148(s32, s32);
extern void av1_fn_0025d168(s32, s32);
extern void av1_fn_0025d1b8(s32, s32);
extern void av1_fn_0025d208(s32, s32);
extern void av1_fn_0025d258(s32, s32);

typedef struct {
    s32 val;
    s32 dirty;
    u8 lock;
    u8 pad[3];
} E_0024D578;

void func_0024D578(s32 ctx, u32 which, s32 val) {
    E_0024D578 *e = &((E_0024D578(*)[7])av1_g_00437330)[ctx][which];
    if (e->lock) {
        return;
    }
    if (e->val == val && e->dirty == 0) {
        return;
    }
    if (av1_gp_004289dc) {
        av1_fn_0024ce38();
    }
    if (ctx != av1_gp_004289fc) {
        av1_fn_0025cfc8(ctx);
    }
    switch (which) {
    case 0: av1_fn_0025cfd0(ctx, val); break;
    case 1: av1_fn_0025cff0(ctx, val); break;
    case 2: av1_fn_0025d148(ctx, val); break;
    case 3: av1_fn_0025d168(ctx, val); break;
    case 4: av1_fn_0025d1b8(ctx, val); break;
    case 5: av1_fn_0025d208(ctx, val); break;
    case 6: av1_fn_0025d258(ctx, val); break;
    }
}
