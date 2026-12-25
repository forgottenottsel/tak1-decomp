#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00268f78(void *table, s32 count, f32 amplitude);

/* A wave that moves texture coordinates. */
typedef struct {
    s32 type;
    f32 amplitude;
    f32 period;
    void *table;
    s32 size;
} Wave;

typedef struct {
    Wave u;
    Wave v;
    u8 pad_28[0x38];
} Layer;

typedef struct {
    u8 pad_000[0x160];
    Layer layers[1];
} Material;

/* Sets up a wave; the two noise types get a table of random values. */
static __inline__ void wave_set(Wave *wave, s32 type, f32 amplitude, f32 period) {
    if (amplitude == 0.0f || period == 0.0f) type = 0;
    wave->type = type;
    wave->amplitude = amplitude;
    wave->period = period;
    if (type == 4 || type == 5) av1_fn_00268f78(&wave->table, 0x80, amplitude);
}

/* Sets the u and v waves of one layer of a material. */
void func_00262818(Material *material, s32 layer, s32 u_type, f32 u_amplitude, f32 u_period, s32 v_type, f32 v_amplitude,
                   f32 v_period) {
    wave_set(&material->layers[layer].u, u_type, u_amplitude, u_period);
    wave_set(&material->layers[layer].v, v_type, v_amplitude, v_period);
}
