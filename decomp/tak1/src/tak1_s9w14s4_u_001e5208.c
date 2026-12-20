#include "ps2_types.h"

typedef struct av1_s9w14s4_bf_s {
    u8 b0;
    u8 b1;
    __extension__ u8 bf16 : 1;
    __extension__ u8 bf17 : 1;
    u8 pad[5];
} OPENTAK_ALIGNED(8) av1_s9w14s4_bf;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    s32 f0c;
    OpenTakVec4 f10;
    av1_s9w14s4_bf f20;
} av1_s9w14s4_a1;

extern s32 av1_s9w14s4_fn_001e5200(void *);

void av1_s9w14s4_001e5208(void *arg0, void *arg1, s32 arg2) {
    u8 *p0 = (u8 *)arg0;
    av1_s9w14s4_a1 *p1 = (av1_s9w14s4_a1 *)arg1;

    if (arg2 != 0) {
        p1->f00 = *(f32 *)(p0 + 0x1b8);
        p1->f04 = *(f32 *)(p0 + 0x1bc);
        p1->f08 = *(f32 *)(p0 + 0x1c0);
        p1->f0c = *(s32 *)(p0 + 0x1c4);
        p1->f20.b0 = *(u8 *)(p0 + 0x1e0);
        p1->f20.b1 = *(u8 *)(p0 + 0x1e1);
        p1->f20.bf16 = *(u8 *)(p0 + 0x1e2);
        p1->f20.bf17 = *(u8 *)(p0 + 0x1e3);
        p1->f10 = *(OpenTakVec4 *)(p0 + 0x1d0);
    } else {
        *(f32 *)(p0 + 0x1b8) = (f32)p1->f20.bf16;
        *(f32 *)(p0 + 0x1bc) = p1->f04;
        *(f32 *)(p0 + 0x1c0) = p1->f08;
        *(s32 *)(p0 + 0x1c4) = p1->f0c;
        *(u8 *)(p0 + 0x1e0) = p1->f20.b0;
        *(u8 *)(p0 + 0x1e1) = p1->f20.b1;
        *(u8 *)(p0 + 0x1e2) = p1->f20.bf16;
        *(u8 *)(p0 + 0x1e3) = p1->f20.bf17;
        *(OpenTakVec4 *)(p0 + 0x1d0) = p1->f10;
    }
    av1_s9w14s4_fn_001e5200(p0);
}
