#include "ps2_types.h"

/* Clean-room Avalanche v1 (Tak 1, SLUS-20519) text.renderer3 light submission.
 * Verified against retail ELF (0x003d9e70, 540 B), Ghidra, and live PCSX2 runtime state.
 */

typedef struct Av1Renderer3State {
    u8 pad0[0x118];
    s32 force_enable;
    u8 enable_flag;
} Av1Renderer3State;

typedef struct Av1LightEntry {
    u32 flags;
    OpenTakVec3 dir;
    f32 pad10;
    f32 pad14;
    OpenTakVec3 color;
} Av1LightEntry;

typedef struct Av1R3Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Av1R3Vec4;

extern Av1Renderer3State av1_r3_state_004371B0;
extern u8 av1_r3_active_004410FC[16];
extern s32 av1_r3_light_count_004289E0;
extern s32 av1_r3_dirty_004289E4;
extern Av1LightEntry *av1_r3_lights_0042CBE8[16];

extern void av1_r3_get_tint_00397CF0(u8 *out_dirty, f32 *out_scale);
extern void av1_r3_submit_light_003999A0(
    s32 idx,
    const Av1R3Vec4 *dir,
    const Av1R3Vec4 *unk1,
    const Av1R3Vec4 *col0,
    const Av1R3Vec4 *col1,
    s32 flag_a,
    s32 flag_b,
    f32 extra);
extern void av1_r3_clear_tint_dirty_002A0298(void);

#if defined(__mips__)
#define AV1_LUI_ADDIU(dst, sym) \
    __asm__ __volatile__("lui %0, %%hi(" #sym ")\n\taddiu %0, %0, %%lo(" #sym ")" : "=r"(dst))
#else
#define AV1_LUI_ADDIU(dst, sym) ((dst) = (sym))
#endif

void av1_renderer3_entry_003D9E70(void) {
    u8 tint_dirty[16];
    Av1R3Vec4 dir;
    Av1R3Vec4 col0;
    Av1R3Vec4 unk;
    Av1R3Vec4 col1;
    f32 scale[4];
    s32 i;
    Av1LightEntry *light;
#if defined(__mips__)
    register Av1LightEntry **lights_base __asm__("$3");
#else
    Av1LightEntry **lights_base;
#endif
    b32 enabled;

    enabled = (av1_r3_state_004371B0.force_enable != 0 || av1_r3_state_004371B0.enable_flag == 0U)
                  ? (b32)av1_r3_active_004410FC[0]
                  : 0;
    if (enabled == 0) {
        return;
    }
    if (av1_r3_light_count_004289E0 == 0) {
        return;
    }
    av1_r3_get_tint_00397CF0(tint_dirty, scale);
    if (tint_dirty[0] == 0U && av1_r3_dirty_004289E4 == 0) {
        return;
    }
    for (i = 0; i < av1_r3_light_count_004289E0; i++) {
        AV1_LUI_ADDIU(lights_base, av1_r3_lights_0042CBE8);
        light = lights_base[i];
        if ((light->flags & 1U) != 0U) {
            col0.x = light->color.x * scale[0] * 128.0f;
            col0.y = light->color.y * scale[0] * 128.0f;
            col0.z = light->color.z * scale[0] * 128.0f;
            col0.w = 0.0f;
            unk.x = 0.0f;
            unk.y = 0.0f;
            unk.z = 0.0f;
            unk.w = 0.0f;
            col1.x = light->color.x * scale[0] * 128.0f;
            col1.y = light->color.y * scale[0] * 128.0f;
            col1.z = light->color.z * scale[0] * 128.0f;
            col1.w = 0.0f;
            switch (light->flags & 6U) {
                case 2U: {
                    const OpenTakVec3 *d = &light->dir;
                    dir.x = d->x;
                    dir.y = d->y;
                    dir.z = d->z;
                    dir.w = 1.0f;
                    av1_r3_submit_light_003999A0(i, &dir, &unk, &col0, &col1, 1, 1, 0.0f);
                    break;
                }
                case 4U: {
                    const OpenTakVec3 *d = &light->dir;
                    dir.x = -d->x;
                    dir.y = -d->y;
                    dir.z = -d->z;
                    dir.w = 0.0f;
                    av1_r3_submit_light_003999A0(i, &dir, &unk, &col0, &col1, 1, 0, 0.0f);
                    break;
                }
            }
        }
    }
    av1_r3_clear_tint_dirty_002A0298();
    av1_r3_dirty_004289E4 = 0;
}
