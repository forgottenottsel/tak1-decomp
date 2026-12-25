#include "ps2_types.h"

extern u8 av1_g_004374b0[];

typedef struct Vec_00254BF8 {
    s32 x;
    s32 y;
    s32 z;
} Vec_00254BF8;

typedef struct Entry_00254BF8 {
    s32 f00;
    Vec_00254BF8 v1;
    Vec_00254BF8 v2;
} Entry_00254BF8;

typedef struct State_00254BF8 {
    u8 pad00[0x44];
    Entry_00254BF8 entries[1];
    u8 pad60[0x50];
    u8 dirty;
} State_00254BF8;

#define S ((State_00254BF8 *)av1_g_004374b0)

void func_00254BF8(s32 idx, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    if (a1 == 0) {
        if (S->entries[idx].f00 != 0) {
            S->dirty = 1;
        }
        S->entries[idx].f00 = 0;
        return;
    }
    if (a6 == 0) {
        a6 = a3;
        a7 = a4;
        a5 = a2;
    }
    if (S->entries[idx].f00 != a1 ||
        S->entries[idx].v1.z != a2 ||
        S->entries[idx].v1.x != a3 ||
        S->entries[idx].v1.y != a4 ||
        S->entries[idx].v2.z != a5 ||
        S->entries[idx].v2.x != a6 ||
        S->entries[idx].v2.y != a7) {
        S->dirty = 1;
    }
    S->entries[idx].f00 = a1;
    S->entries[idx].v1.z = a2;
    S->entries[idx].v1.x = a3;
    S->entries[idx].v1.y = a4;
    S->entries[idx].v2.z = a5;
    S->entries[idx].v2.x = a6;
    S->entries[idx].v2.y = a7;
}
