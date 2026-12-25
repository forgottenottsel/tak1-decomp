#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_s9w7s1_gp_00421608;
extern u8 av1_s9w7s1_gp_00421609;
extern u8 av1_s9w7s1_gp_0042160a;
extern u8 av1_s9w7s1_gp_0042160b;
extern u8 av1_s9w7s1_gp_0042160c;
extern s32 av1_s9w7s1_gp_00421610;
extern s32 av1_s9w7s1_gp_00421614;

extern u8 av1_s9w7s1_g_00162ea0[];
extern u8 av1_s9w7s1_g_00420af0[];
extern u8 av1_s9w7s1_g_00421d60[];
extern u8 av1_s9w7s1_g_00423c28[];
extern u8 av1_s9w7s1_g_00423c30[];
extern u8 av1_s9w7s1_g_00423c38[];
extern u8 av1_s9w7s1_g_00423c48[];
extern u8 av1_s9w7s1_g_00423c50[];
extern u8 av1_s9w7s1_g_0042e380[];
extern u8 av1_s9w7s1_g_0042e3c0[];
extern u8 av1_s9w7s1_g_0042e400[];
extern u8 av1_s9w7s1_g_0042e440[];

extern void av1_s9w7s1_fn_002c26f0(s32 a0, u8 *a1, void *a2, s32 a3, s32 a4, s32 a5, void **a6);
extern u32 av1_s9w7s1_fn_002dcd88(void *a0, u8 *a1, u8 *a2);
extern s32 av1_s9w7s1_fn_002dcdb8(void *a0, s32 a1);
extern void av1_s9w7s1_fn_002c0568(s32 a0, u8 *a1);
extern s32 av1_s9w7s1_fn_002be650(void *a0, s32 a1, u8 *a2);
extern void av1_s9w7s1_fn_002bdf98(void *a0, s32 a1, void *a2);

struct av1_s9w7s1_fa4 {
    u8 pad0[0x174];
    s32 f174;
};

struct av1_s9w7s1_s0 {
    u8 pad0[0xA4];
    s32 fa4; /* struct av1_s9w7s1_fa4 * */
};

struct av1_s9w7s1_a0 {
    u8 pad0[0xC8];
    s32 fc8; /* struct av1_s9w7s1_s0 * */
};

void av1_s9w7s1_00163d28(void *arg0, s32 arg1) {
    struct av1_s9w7s1_s0 *s0 = (struct av1_s9w7s1_s0 *)PS2_PTR(((struct av1_s9w7s1_a0 *)arg0)->fc8);
    void *sp0 = NULL;

    av1_s9w7s1_fn_002c26f0(((struct av1_s9w7s1_fa4 *)PS2_PTR(s0->fa4))->f174, av1_s9w7s1_g_00162ea0, s0, 3, 2, 0, &sp0);
    av1_s9w7s1_fn_002dcd88(s0, av1_s9w7s1_g_00420af0, &av1_s9w7s1_gp_00421608);
    av1_s9w7s1_fn_002dcd88(s0, av1_s9w7s1_g_00421d60, &av1_s9w7s1_gp_00421609);
    av1_s9w7s1_fn_002dcd88(s0, av1_s9w7s1_g_00423c28, &av1_s9w7s1_gp_0042160a);
    av1_s9w7s1_fn_002dcd88(s0, av1_s9w7s1_g_00423c30, &av1_s9w7s1_gp_0042160b);
    av1_s9w7s1_fn_002dcd88(s0, av1_s9w7s1_g_00423c38, &av1_s9w7s1_gp_0042160c);
    av1_s9w7s1_fn_002c0568(av1_s9w7s1_fn_002dcdb8(s0, av1_s9w7s1_gp_00421609), av1_s9w7s1_g_0042e380);
    av1_s9w7s1_fn_002c0568(av1_s9w7s1_fn_002dcdb8(s0, av1_s9w7s1_gp_00421608), av1_s9w7s1_g_0042e3c0);
    av1_s9w7s1_fn_002c0568(av1_s9w7s1_fn_002dcdb8(s0, av1_s9w7s1_gp_0042160b), av1_s9w7s1_g_0042e400);
    av1_s9w7s1_fn_002c0568(av1_s9w7s1_fn_002dcdb8(s0, av1_s9w7s1_gp_0042160c), av1_s9w7s1_g_0042e440);
    av1_s9w7s1_gp_00421610 = av1_s9w7s1_fn_002be650((struct av1_s9w7s1_fa4 *)PS2_PTR(s0->fa4), 3, av1_s9w7s1_g_00423c48);
    av1_s9w7s1_gp_00421614 = av1_s9w7s1_fn_002be650((struct av1_s9w7s1_fa4 *)PS2_PTR(s0->fa4), 0, av1_s9w7s1_g_00423c50);
    av1_s9w7s1_fn_002bdf98(arg0, arg1, sp0);
}
