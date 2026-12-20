#include "ps2_types.h"

extern u8 av1_s9w13s5_g_0041ced0[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} av1_s9w13s5_vec3;

typedef struct {
    f32 m[9];
} av1_s9w13s5_mat3;

void * av1_s9w13s5_00364cd0(void *arg0, s32 arg1, void *arg2) {
    u8 *sub;
    av1_s9w13s5_mat3 *src_m;
    f32 *dst_m;

    *(s32 *)((u8 *)arg0 + 0x0) = arg1;
    *(u8 **)((u8 *)arg0 + 0x4) = av1_s9w13s5_g_0041ced0;
    sub = (u8 *)arg0 + 8;
    *(s32 *)sub = 2;
    dst_m = (f32 *)((u8 *)arg0 + 0x30);
    *(f32 **)(sub + 0x20) = dst_m;
    *(void **)(sub + 0x24) = (u8 *)arg0 + 0x54;
    *(av1_s9w13s5_vec3 *)((u8 *)arg0 + 0xc) = *(av1_s9w13s5_vec3 *)((u8 *)arg2 + 0x4);
    *(av1_s9w13s5_vec3 *)((u8 *)arg0 + 0x18) = *(av1_s9w13s5_vec3 *)((u8 *)arg2 + 0x10);
    *(f32 *)(sub + 0x1c) = *(f32 *)((u8 *)arg2 + 0x1c);
    src_m = *(av1_s9w13s5_mat3 **)((u8 *)arg2 + 0x20);
    dst_m[0] = src_m->m[0];
    dst_m[1] = src_m->m[1];
    dst_m[2] = src_m->m[2];
    dst_m[3] = src_m->m[3];
    dst_m[4] = src_m->m[4];
    dst_m[5] = src_m->m[5];
    dst_m[6] = src_m->m[6];
    dst_m[7] = src_m->m[7];
    dst_m[8] = src_m->m[8];
    *(av1_s9w13s5_vec3 *)((u8 *)arg0 + 0x54) = **(av1_s9w13s5_vec3 **)((u8 *)arg2 + 0x24);
    return arg0;
}
