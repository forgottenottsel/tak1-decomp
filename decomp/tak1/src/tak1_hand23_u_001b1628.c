#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 code; } Virtual;
typedef struct { u8 pad00[0x28]; Virtual pad_state; } InputTable;
typedef struct {
    u8 pad00[0x2c];
    f32 stick_x;       /* 0x2c */
    f32 stick_y;       /* 0x30 */
    u8 pad34[0x38];
    u8 is_connected;   /* 0x6c */
} Pad;
typedef struct { u8 pad000[0x384]; f32 heading; } Camera;
typedef struct { u8 pad00[0x40]; s32 camera; } Owner;

extern s32 av1_g_0042a8fc;   /* the input object, which starts with its vtable */
extern f32 av1_g_0043f9bc[]; /* turning speed */
extern void av1_fn_00227e40(void *self, f32 turn);
extern void av1_fn_002280b0(void *self, f32 tilt);
extern void av1_fn_00228430(void *self, s32 frame);

static __inline__ const Pad *pad_state(s32 *input, s32 player) {
    const Virtual *v = &((const InputTable *)PS2_PTR(*input))->pad_state;
    return (const Pad *)PS2_PTR(PS2_CALLFN(s32, (void *, s32), v->code)((u8 *)input + v->delta, player));
}
static __inline__ f32 stick_x(const Pad *pad) { if (pad->is_connected) return pad->stick_x; return 0.0f; }
static __inline__ f32 stick_y(const Pad *pad) { if (pad->is_connected) return pad->stick_y; return 0.0f; }

static __inline__ f32 magnitude(f32 v) { f32 r; PS2_FPU_ABS_S(r, v); return r; }

/* Turns and tilts the camera with the stick of the first player, finer near the centre. */
void func_001B1628(Owner *self, s32 frame) {
    const Pad *pad = pad_state((s32 *)PS2_PTR(av1_g_0042a8fc), 0);
    Camera *camera = (Camera *)PS2_PTR(self->camera);
    f32 heading = camera->heading;
    f32 speed = av1_g_0043f9bc[0];
    f32 tilt, turn;
    tilt = -stick_y(pad);
    tilt *= magnitude(tilt) * speed;
    turn = -stick_x(pad);
    turn *= magnitude(turn) * speed;
    camera->heading = heading + turn;
    av1_fn_00227e40(self, turn);
    av1_fn_002280b0(self, tilt);
    av1_fn_00228430(self, frame);
}
