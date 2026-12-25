#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w11s4_fn_001585b8(u8 *arg0, void *arg1, s32 arg2);
extern s32 av1_s9w11s4_fn_00189b80(u8 *a0);
extern s32 av1_s9w11s4_fn_0018c748(u8 *a0);
extern s32 av1_s9w11s4_fn_0018c750(u8 *a0);
extern s32 av1_s9w11s4_fn_002a8b38(u32 id);
extern u32 av1_s9w11s4_fn_002a8c08(u32 handle);
extern u8 av1_s9w11s4_g_00424500[];
extern void *av1_s9w11s4_fn_002b8c28(s32 a0);
extern void av1_s9w11s4_fn_00189ad8(u8 *self, s32 a1);
extern void av1_s9w11s4_fn_002be390(u8 *a0, u8 *a1, u8 *a2, u8 *a3);

struct av1_sub_18c790 {
    u8 pad0[0x160];
    s32 f160;
};

struct av1_obj_18c790 {
    u8 pad0[0xa4];
    s32 fa4; /* u8 * */
    u8 pada8[0x720];
    s32 f7c8;
    u8 pad7cc[8];
    f32 f7d4;
    u8 pad7d8[8];
    s32 f7e0;
    u8 f7e4;
    u8 pad7e5[3];
    s32 f7e8;
    f32 f7ec;
    f32 f7f0;
    f32 f7f4;
    f32 f7f8;
    f32 f7fc;
    f32 f800;
    s32 f804; /* struct av1_sub_18c790 * */
    u8 f808;
    u8 pad809[2];
    u8 f80b[6];
    u8 f811;
    u8 pad812;
    u8 f813;
    u8 f814;
    u8 f815;
    u8 f816;
    u8 pad817[0x21];
    s32 f838;
    u8 pad83c[4];
    ps2_s128 f840;
    ps2_s128 f850;
    f32 f860;
    u8 pad864[0x2c];
    ps2_s128 f890;
    f32 f8a0;
    u8 pad8a4[0x4c];
    u8 f8f0;
    u8 f8f1;
    u8 pad8f2[2];
    u32 f8f4;
    u8 pad8f8[4];
    s32 f8fc[3]; /* struct av1_sub_18c790 * */
};

struct av1_pkt_18c790 {
    s32 f00;
    f32 f04;
    s32 f08;
    u8 f0c;
    u8 pad0d[3];
    s32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
    f32 f28;
    s32 f2c;
    s32 f30[3];
    u8 f3c;
    u8 f3d[6];
    u8 f43;
    u8 f44;
    u8 f45;
    u8 f46;
    u8 f47;
    s32 f48;
    u8 pad4c[4];
    ps2_s128 f50;
    ps2_s128 f60;
    f32 f70;
    u8 pad74[0xc];
    ps2_s128 f80;
    f32 f90;
    u8 f94;
    u8 f95;
    u8 f96;
};

void av1_s9w11s4_0018c790(u8 *arg0, u8 *arg1, s32 arg2) {
    struct av1_obj_18c790 *o = (struct av1_obj_18c790 *)arg0;
    struct av1_pkt_18c790 *p = (struct av1_pkt_18c790 *)arg1;
    s32 i;

    if (arg2 != 0) {
        p->f00 = o->f7c8;
        p->f04 = o->f7d4;
        p->f08 = o->f7e0;
        p->f0c = o->f7e4;
        p->f10 = o->f7e8;
        p->f14 = o->f7ec;
        p->f18 = o->f7f0;
        p->f3c = o->f808;
        for (i = 0; i < 6; i++) {
            p->f3d[i] = o->f80b[i];
        }
        p->f43 = o->f811;
        p->f48 = o->f838;
        p->f50 = o->f840;
        p->f60 = o->f850;
        p->f70 = o->f860;
        p->f80 = o->f890;
        p->f90 = o->f8a0;
        p->f28 = o->f800;
        p->f94 = o->f8f0;
        p->f95 = o->f8f1;
        p->f20 = o->f7f8;
        p->f1c = o->f7f4;
        p->f24 = o->f7fc;
        p->f2c = 0;
        p->f44 = o->f813;
        p->f45 = o->f814;
        p->f46 = o->f815;
        p->f47 = o->f816;
        if (o->f804 != 0) {
            p->f2c = ((struct av1_sub_18c790 *)PS2_PTR(o->f804))->f160;
        }
        for (i = 0; i < 3; i++) {
            if (o->f8fc[i] != 0) {
                p->f30[i] = ((struct av1_sub_18c790 *)PS2_PTR(o->f8fc[i]))->f160;
            }
        }
        if (av1_s9w11s4_fn_002a8c08(o->f8f4) != 0) {
            p->f96 = 1U;
        } else {
            p->f96 = 0U;
        }
    } else {
        o->f7c8 = p->f00;
        o->f7d4 = p->f04;
        o->f7e0 = p->f08;
        o->f7e4 = p->f0c;
        o->f7e8 = p->f10;
        o->f7ec = p->f14;
        o->f7f0 = p->f18;
        o->f808 = p->f3c;
        for (i = 0; i < 6; i++) {
            o->f80b[i] = p->f3d[i];
        }
        o->f811 = p->f43;
        o->f838 = p->f48;
        o->f840 = p->f50;
        o->f850 = p->f60;
        o->f860 = p->f70;
        o->f890 = p->f80;
        o->f8a0 = p->f90;
        o->f800 = p->f28;
        o->f7f8 = p->f20;
        o->f7f4 = p->f1c;
        o->f7fc = p->f24;
        o->f813 = p->f44;
        o->f814 = p->f45;
        o->f815 = p->f46;
        o->f816 = p->f47;
        if (p->f95 != 0) {
            av1_s9w11s4_fn_00189ad8(arg0, 1);
        } else {
            av1_s9w11s4_fn_00189ad8(arg0, 0);
        }
        if (p->f94 != 0) {
            av1_s9w11s4_fn_00189b80(arg0);
        }
        if (p->f96 != 0) {
            av1_s9w11s4_fn_002a8b38(o->f8f4);
        }
        av1_s9w11s4_fn_002be390((u8 *)PS2_PTR(o->fa4), NULL, av1_s9w11s4_g_00424500, (u8 *)(size_t)o->f8f4);
        if (p->f2c != 0) {
            o->f804 = PS2_ADDR((struct av1_sub_18c790 *)av1_s9w11s4_fn_002b8c28(p->f2c));
        }
        for (i = 0; i < 3; i++) {
            if (p->f30[i] != 0) {
                o->f8fc[i] = PS2_ADDR((struct av1_sub_18c790 *)av1_s9w11s4_fn_002b8c28(p->f30[i]));
            }
        }
    }
    av1_s9w11s4_fn_001585b8(arg0, arg1 + av1_s9w11s4_fn_0018c748(arg0), arg2);
    av1_s9w11s4_fn_0018c750(arg0);
}
