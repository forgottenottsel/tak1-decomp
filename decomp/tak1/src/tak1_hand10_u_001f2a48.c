#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x320]; s32 kind; } Costume;
typedef struct { u8 pad0[0x40]; ps2_u128 position; u8 pad50[0x3df8]; s32 costume; } Character;
typedef struct { s32 character; u8 pad4[0x98]; s32 mover; u8 pada0[0x38]; s32 kind; f32 timer; } CostumeEffect;
extern u8 av1_g_004240d8[];
extern u8 av1_g_0043f9a0[];
extern s32 av1_fn_001c19a0(void *character, u16 id, s32 a2, s32 a3, s32 t0, s32 filter);
extern s32 av1_fn_002a2f48(const void *name, void *position, s32 angles, s32 a3, s32 t0, s32 t1, f32 delay, f32 r, f32 g, f32 b, s32 t2, s32 t3, s32 last);
extern s32 av1_fn_00288230(const void *name, ps2_u128 position, s32 a2);
extern void av1_fn_001e72b8(s32 mover);

/* Plays the "transform" effect when the character's costume has changed, then updates its mover. */
void func_001F2A48(CostumeEffect *self) {
    if (((const Costume *)PS2_PTR(((Character *)PS2_PTR(self->character))->costume))->kind != self->kind) {
        av1_fn_001c19a0(PS2_PTR(self->character), 0xf000, 1, 1, 0, 1);
        self->kind = ((const Costume *)PS2_PTR(((Character *)PS2_PTR(self->character))->costume))->kind;
        self->timer = *(const f32 *)(const void *)(av1_g_0043f9a0 + 0x20);
        av1_fn_002a2f48(av1_g_004240d8, &((Character *)PS2_PTR(self->character))->position, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        av1_fn_00288230(av1_g_004240d8, ((Character *)PS2_PTR(self->character))->position, 0);
    }
    av1_fn_001e72b8(self->mover);
}
