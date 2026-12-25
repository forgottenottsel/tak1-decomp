#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct { u8 pad00[0x28]; Method id; } StateVtable;
typedef struct { u8 pad00[0xc]; s32 vtable; } State;
typedef struct { u8 pad00[0x10]; s32 state; } StateMachine;
typedef struct { u8 pad00[0x10]; s32 target; } AttachedState;
typedef struct { f32 xx, xy, xz, yx, yy, yz, zx, zy, zz; } Matrix3;
typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;          /* 0x40 */
    Matrix3 rotation;           /* 0x50 */
    u8 pad74[0x18];
    f32 view_angle;             /* 0x8c */
    f32 previous_view_angle;    /* 0x90 */
    u8 pad94[0xc];
    ps2_u128 previous_position; /* 0xa0 */
    Matrix3 previous_rotation;  /* 0xb0 */
} Camera;
typedef struct { ps2_u128 position; f32 distance; s32 object; } Nearest;

extern s32 av1_gp_0042820c;  /* the camera */
extern s32 av1_gp_0042c4b8;  /* state to go back to */
extern u8 av1_g_004442a8[];  /* the message manager */
extern s32 av1_fn_001b3588(s32 state, s32 mode);
extern void av1_fn_001b3750(s32 state);
extern s32 av1_fn_00226b30(s32 machine, s32 id);
extern s32 av1_fn_00226b80(s32 machine, s32 id);
extern void av1_fn_002271f8(s32 camera, f32 seconds);
extern s32 av1_fn_002be098(void);
extern void av1_fn_002c3920(void *manager, s32 message, void *data, s32 from, s32 to);

#define MESSAGE_FIND_NEAREST 0x10000
#define STATE_ATTACHED 13
#define ATTACH_MODE 9
#define STATES(camera) ((camera) + 0x74)

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ s32 current_state(s32 machine) {
    s32 state = ((const StateMachine *)PS2_PTR(machine))->state;
    const StateVtable *v;
    if (state == 0) return 0;
    v = (const StateVtable *)PS2_PTR(((const State *)PS2_PTR(state))->vtable);
    return PS2_CALLFN(s32, (s32), v->id.call)(state + v->id.adjust);
}
static __inline__ void matrix_copy(Matrix3 *to, const Matrix3 *from) {
    to->xx = from->xx;
    to->xy = from->xy;
    to->xz = from->xz;
    to->yx = from->yx;
    to->yy = from->yy;
    to->yz = from->yz;
    to->zx = from->zx;
    to->zy = from->zy;
    to->zz = from->zz;
}
static __inline__ void camera_cut(Camera *camera) {
    camera->previous_view_angle = camera->view_angle;
    camera->previous_position = camera->position;
    matrix_copy(&camera->previous_rotation, &camera->rotation);
}

/* Script command: attaches the camera to the nearest object of its kind, or lets it go back to the state before that. */
void func_00177240(void) {
    s32 attach = av1_fn_002be098() == 1;
    Nearest nearest;
    s32 object, camera;

    nearest.object = 0;
    nearest.distance = 100000.0f;
    nearest.position = vec_zero();
    av1_fn_002c3920(av1_g_004442a8, MESSAGE_FIND_NEAREST, &nearest, 0, 0);
    object = nearest.object;
    camera = av1_gp_0042820c;
    if (attach) {
        s32 state;
        av1_gp_0042c4b8 = current_state(STATES(camera));
        state = av1_fn_00226b80(STATES(camera), STATE_ATTACHED);
        ((AttachedState *)PS2_PTR(state))->target = object;
        av1_fn_001b3588(state, ATTACH_MODE);
    } else {
        s32 machine = STATES(camera);
        av1_fn_001b3750(av1_fn_00226b80(machine, STATE_ATTACHED));
        av1_fn_002271f8(camera, 1.0f);
        if (av1_fn_00226b30(machine, av1_gp_0042c4b8)) camera_cut((Camera *)PS2_PTR(camera));
    }
}
