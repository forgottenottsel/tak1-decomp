#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 b[4];
} av1_b4_t;

typedef struct {
    u8 b[16];
} av1_b16_t;

typedef struct {
    ps2_s128 q[0x3e0 / 16];
} av1_arr31_t;

u8 *av1_s9w6s5_002c2da0(u8 *arg0, u8 *arg1) {
    u8 *temp_v1;
    u8 *temp_a0;

    temp_v1 = arg1 + 0x30;
    temp_a0 = arg0 + 0x30;
    *(f32 *)(arg0 + 0) = *(f32 *)(arg1 + 0);
    *(f32 *)(arg0 + 4) = *(f32 *)(arg1 + 4);
    *(f32 *)(arg0 + 8) = *(f32 *)(arg1 + 8);
    *(f32 *)(arg0 + 0xc) = *(f32 *)(arg1 + 0xc);
    *(f32 *)(arg0 + 0x10) = *(f32 *)(arg1 + 0x10);
    *(f32 *)(arg0 + 0x14) = *(f32 *)(arg1 + 0x14);
    *(u8 *)(arg0 + 0x18) = *(u8 *)(arg1 + 0x18);
    *(av1_b4_t *)(arg0 + 0x19) = *(av1_b4_t *)(arg1 + 0x19);
    *(s32 *)(arg0 + 0x20) = *(s32 *)(arg1 + 0x20);
    *(f32 *)(arg0 + 0x24) = *(f32 *)(arg1 + 0x24);

    *(f32 *)(arg0 + 0x30) = *(f32 *)(arg1 + 0x30);
    *(f32 *)(temp_a0 + 4) = *(f32 *)(temp_v1 + 4);
    *(f32 *)(temp_a0 + 8) = *(f32 *)(temp_v1 + 8);
    *(f32 *)(temp_a0 + 0xc) = *(f32 *)(temp_v1 + 0xc);
    *(f32 *)(temp_a0 + 0x10) = *(f32 *)(temp_v1 + 0x10);
    *(f32 *)(temp_a0 + 0x14) = *(f32 *)(temp_v1 + 0x14);
    *(f32 *)(temp_a0 + 0x18) = *(f32 *)(temp_v1 + 0x18);
    *(f32 *)(temp_a0 + 0x1c) = *(f32 *)(temp_v1 + 0x1c);
    *(f32 *)(temp_a0 + 0x20) = *(f32 *)(temp_v1 + 0x20);
    *(f32 *)(temp_a0 + 0x24) = *(f32 *)(temp_v1 + 0x24);
    *(f32 *)(temp_a0 + 0x28) = *(f32 *)(temp_v1 + 0x28);
    *(f32 *)(temp_a0 + 0x2c) = *(f32 *)(temp_v1 + 0x2c);
    *(f32 *)(temp_a0 + 0x30) = *(f32 *)(temp_v1 + 0x30);
    *(f32 *)(temp_a0 + 0x34) = *(f32 *)(temp_v1 + 0x34);
    *(f32 *)(temp_a0 + 0x38) = *(f32 *)(temp_v1 + 0x38);
    *(f32 *)(temp_a0 + 0x3c) = *(f32 *)(temp_v1 + 0x3c);

    *(u8 *)(arg0 + 0x70) = *(u8 *)(arg1 + 0x70);
    *(av1_b16_t *)(arg0 + 0x74) = *(av1_b16_t *)(arg1 + 0x74);
    *(u8 *)(arg0 + 0x84) = *(u8 *)(arg1 + 0x84);
    *(s32 *)(arg0 + 0x88) = *(s32 *)(arg1 + 0x88);
    *(s32 *)(arg0 + 0x8c) = *(s32 *)(arg1 + 0x8c);
    *(u8 *)(arg0 + 0x90) = *(u8 *)(arg1 + 0x90);

    *(av1_arr31_t *)(arg0 + 0xa0) = *(av1_arr31_t *)(arg1 + 0xa0);
    *(av1_arr31_t *)(arg0 + 0x480) = *(av1_arr31_t *)(arg1 + 0x480);

    *(av1_b4_t *)(arg0 + 0x860) = *(av1_b4_t *)(arg1 + 0x860);
    *(s32 *)(arg0 + 0x864) = *(s32 *)(arg1 + 0x864);
    *(u8 *)(arg0 + 0x868) = *(u8 *)(arg1 + 0x868);
    *(u8 *)(arg0 + 0x869) = *(u8 *)(arg1 + 0x869);
    *(u8 *)(arg0 + 0x86a) = *(u8 *)(arg1 + 0x86a);
    *(u8 *)(arg0 + 0x86b) = *(u8 *)(arg1 + 0x86b);
    return arg0;
}
