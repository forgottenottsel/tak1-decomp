#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern s32 av1_fn_002b4798(s32 owner, s32 kind, s32 a2, s32 a3, f32 scale);
extern u8 av1_g_00441550[];

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define SLOTS 10

/* Per-type limits: a known type may only have so many live users. */
typedef struct {
    u8 pad[0x2c];
    s32 type[SLOTS];
    s32 limit[SLOTS];
    s32 used[SLOTS];
} TypeLimits;

#define LIMITS ((TypeLimits *)(void *)av1_g_00441550)

/* Reserves a user of the given type (a type without a slot is unlimited), then allocates and creates its elements. */
void func_002B56D8(s32 self, s32 type) {
    s32 i;

    for (i = 0; i < SLOTS; i++) {
        if (type == LIMITS->type[i]) {
            break;
        }
    }
    if (i == SLOTS) {
        S32_AT(self, 0x10) = -1;
    } else {
        S32_AT(self, 0x10) = i;
        if (LIMITS->used[i] >= LIMITS->limit[i]) {
            return;
        }
        LIMITS->used[i]++;
    }
    S32_AT(self, 0x44) = av1_fn_0021ca78(S32_AT(self, 0x40) * 4, 16, 0);
    S32_AT(self, 0x48) = av1_fn_0021ca78(S32_AT(self, 0x40) * 12, 16, 0);
    S32_AT(self, 0x4c) = av1_fn_0021ca78(S32_AT(self, 0x40) * 12, 16, 0);
    for (i = 0; i < S32_AT(self, 0x40); i++) {
        ((s32 *)PS2_PTR(S32_AT(self, 0x44)))[i] = av1_fn_002b4798(S32_AT(self, 0xc), *(u16 *)PS2_PTR(type),
            S32_AT(self, 0x48) + i * 12, S32_AT(self, 0x4c) + i * 12, 1.0f);
    }
}
