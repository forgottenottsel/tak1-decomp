#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w1s4_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    s32 ptr;
    s32 unk4;
    s32 count;
    s32 unkC;
    u8 flag;
    u8 pad[3];
} Sub158AA8;

void av1_s9w1s4_00158aa8(void *arg0) {
    u8 *base = (u8 *)arg0;
    Sub158AA8 *s1;
    s32 *arr;
    s32 i;

    *(s32 *)(base + 0x5F0) = 10;
    *(s32 *)(base + 0x5F4) = 2;
    *(f32 *)(base + 0x600) = 1.8000001f;
    *(f32 *)(base + 0x5FC) = 2.25f;
    *(f32 *)(base + 0x604) = 1.0f;
    *(f32 *)(base + 0x60C) = 4.0f;
    *(f32 *)(base + 0x5F8) = 1.5f;
    *(f32 *)(base + 0x610) = 1.5f;
    *(u8 *)(base + 0x608) = 0;
    *(s32 *)(base + 0x614) = 0;

    s1 = (Sub158AA8 *)(base + 0x564);
    if (s1->flag != 0) {
        if (s1->ptr != 0) {
            av1_s9w1s4_fn_00380e38(PS2_PTR(s1->ptr), 0, (u32)(s1->count * 16));
        }
    }
    s1->unk4 = 0;

    s1 = (Sub158AA8 *)(base + 0x578);
    if (s1->flag != 0) {
        if (s1->ptr != 0) {
            av1_s9w1s4_fn_00380e38(PS2_PTR(s1->ptr), 0, (u32)(s1->count * 4));
        }
    }
    s1->unk4 = 0;

    s1 = (Sub158AA8 *)(base + 0x58C);
    if (s1->flag != 0) {
        if (s1->ptr != 0) {
            av1_s9w1s4_fn_00380e38(PS2_PTR(s1->ptr), 0, (u32)(s1->count * 16));
        }
    }
    s1->unk4 = 0;

    s1 = (Sub158AA8 *)(base + 0x5A0);
    if (s1->flag != 0) {
        if (s1->ptr != 0) {
            av1_s9w1s4_fn_00380e38(PS2_PTR(s1->ptr), 0, (u32)(s1->count * 16));
        }
    }
    s1->unk4 = 0;

    s1 = (Sub158AA8 *)(base + 0x5B4);
    if (s1->flag != 0) {
        if (s1->ptr != 0) {
            av1_s9w1s4_fn_00380e38(PS2_PTR(s1->ptr), 0, (u32)(s1->count * 4));
        }
    }
    s1->unk4 = 0;

    arr = (s32 *)(base + 0x5EC);
    for (i = 9; i >= 0; i--) {
        *arr = 0;
        arr--;
    }
}
