#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c5d20(void *, void *, const void *, f32, f32, f32, s32);
extern const char av1_g_003fc8c0[];
extern const char av1_g_003fc8d8[];
extern const char av1_g_003fc8f0[];
extern const char av1_g_003fc918[];
extern const char av1_g_003fc940[];
extern const char av1_g_003fc958[];
extern const char av1_g_003fc978[];
extern const char av1_g_003fc990[];
extern const char av1_g_003fc9b0[];
extern const char av1_g_003fc9d0[];
extern const char av1_g_003fc9f0[];
extern const char av1_g_003fca18[];
extern const char av1_g_003fca38[];
extern const char av1_g_003fca58[];

typedef struct {
    s32 owner;
    u8 pad_04[0x14];
    s32 vector_18; /* the vectors these point to are inside this object */
    s32 vector_1c;
    u8 pad_20[0x78];
    s32 vector_98;
    u8 pad_9c[4];
    u8 store_a0[0x10];
    u8 store_b0[0x10];
    u8 store_c0[0x1c];
    s32 field_dc;
    f32 flap_time; /* 0xe0 */
    f32 speed_step; /* 0xe4 */
    f32 overshoot_speed; /* 0xe8 */
    f32 max_speed; /* 0xec */
    f32 target_pressed; /* 0xf0 */
    f32 target_released; /* 0xf4 */
    f32 speed_tau; /* 0xf8 */
    f32 time_constant; /* 0xfc */
    f32 max_turn_rate; /* 0x100 */
    f32 max_flap_speed; /* 0x104 */
    f32 horizontal_time; /* 0x108 */
    f32 turn_time; /* 0x10c */
    f32 cushion_slope; /* 0x110 */
    f32 cushion_height; /* 0x114 */
} ChickenUpdraft;

/* Adds one named, adjustable value (default, lowest, highest) to the owner's list at 0x2a8. */
#define TUNABLE(field, name, initial, low, high) \
    av1_fn_001c5d20((u8 *)PS2_PTR(self->owner) + 0x2a8, &self->field, name, initial, low, high, 0)

/* Sets up the state for the chicken riding an updraft and registers its tuning values. */
void func_001D5100(ChickenUpdraft *self) {
    self->vector_18 = PS2_ADDR(self->store_b0);
    self->vector_1c = PS2_ADDR(self->store_c0);
    self->vector_98 = PS2_ADDR(self->store_a0);
    self->field_dc = 0;
    TUNABLE(flap_time, av1_g_003fc8c0, 0.5f, 0.0f, 5.0f);
    TUNABLE(speed_step, av1_g_003fc8d8, 0.5f, 0.0f, 5.0f);
    TUNABLE(target_released, av1_g_003fc8f0, -1.0f, -10.0f, 10.0f);
    TUNABLE(target_pressed, av1_g_003fc918, 1.0f, -10.0f, 10.0f);
    TUNABLE(max_speed, av1_g_003fc940, 2.0f, -10.0f, 10.0f);
    TUNABLE(overshoot_speed, av1_g_003fc958, 2.2f, -10.0f, 10.0f);
    TUNABLE(speed_tau, av1_g_003fc978, 1.0f, 0.0f, 5.0f);
    TUNABLE(time_constant, av1_g_003fc990, 0.2f, 0.0f, 2.0f);
    TUNABLE(max_turn_rate, av1_g_003fc9b0, 4.5f, 0.0f, 10.0f);
    TUNABLE(max_flap_speed, av1_g_003fc9d0, 1.0f, 0.0f, 10.0f);
    TUNABLE(horizontal_time, av1_g_003fc9f0, 0.0f, 0.0f, 2.0f);
    TUNABLE(turn_time, av1_g_003fca18, 0.0f, 0.0f, 2.0f);
    TUNABLE(cushion_slope, av1_g_003fca38, -5.0f, -10.0f, 0.0f);
    TUNABLE(cushion_height, av1_g_003fca58, 0.15f, 0.0f, 2.0f);
}
