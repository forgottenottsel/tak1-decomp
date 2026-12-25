#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 channel; u8 curve[0x38]; } Track;
typedef struct { u8 p0[0x50]; ps2_u128 position; ps2_u128 rotation; ps2_u128 scale; s32 param_bits[6]; u8 p1[0x12c]; s32 tracks; s32 p2; s32 track_count; } Animator;
extern f32 av1_fn_002cdd98(void *curve, f32 time);
static __inline__ void set_x(ps2_u128 *v, s32 bits) { ps2_u128 q = *v; PS2_VU0J_SETI_K(x, q, bits); *v = q; }
static __inline__ void set_y(ps2_u128 *v, s32 bits) { ps2_u128 q = *v; PS2_VU0J_SETI_K(y, q, bits); *v = q; }
static __inline__ void set_z(ps2_u128 *v, s32 bits) { ps2_u128 q = *v; PS2_VU0J_SETI_K(z, q, bits); *v = q; }

/* Samples every animation track at the given time and writes the value to the channel it drives. */
void func_0010BBD0(Animator *self, f32 time) {
    s32 i;
    for (i = 0; i < self->track_count; i++) {
        f32 value = av1_fn_002cdd98(((Track *)PS2_PTR(self->tracks))[i].curve, time);
        s32 bits;
        PS2_FPU_MFC1(bits, value);
        switch (((Track *)PS2_PTR(self->tracks))[i].channel) {
        case 1:
            set_x(&self->position, bits);
            break;
        case 2:
            set_y(&self->position, bits);
            break;
        case 3:
            set_z(&self->position, bits);
            break;
        case 4:
            set_x(&self->rotation, bits);
            break;
        case 5:
            set_y(&self->rotation, bits);
            break;
        case 6:
            set_z(&self->rotation, bits);
            break;
        case 7:
            set_x(&self->scale, bits);
            break;
        case 8:
            set_y(&self->scale, bits);
            break;
        case 9:
            set_z(&self->scale, bits);
            break;
        case 10:
            self->param_bits[0] = bits;
            break;
        case 11:
            self->param_bits[1] = bits;
            break;
        case 12:
            self->param_bits[2] = bits;
            break;
        case 15:
            self->param_bits[3] = bits;
            break;
        case 16:
            self->param_bits[4] = bits;
            break;
        case 17:
            self->param_bits[5] = bits;
            break;
        }
    }
}
