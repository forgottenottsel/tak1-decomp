#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x40]; ps2_u128 pos; u8 pad50[0x270]; ps2_u128 rot; } Actor;
typedef struct { u8 pad0[0xc8]; s32 actor; } Script;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0xa4]; s32 nodes; } Object;

extern void av1_fn_002bdfe0(void *a0, s32 a1, f32 a2);
extern void *av1_fn_002be098(void *a0, s32 a1);
extern void *av1_fn_002be530(void *a0, s32 a1, const char *a2);
extern s32 av1_fn_003821d0(char *a0, const char *a1, ...);
extern const char av1_g_00423cd8[];

/* x of the point one unit along the actor's side axis (microprogram 0x88 returns the sine in vf2.x). */
static __inline__ f32 side_x(Actor *a) {
    ps2_u128 q = a->rot;
    f32 yaw;
    ps2_u128 pos;
    ps2_u128 k;
    s32 bits;
    f32 out;
    PS2_MMI_PROT3W_W1_NV(yaw, q);
    pos = a->pos;
    PS2_VU0J_MICRO1(bits, 0x88, yaw);
    PS2_VU0J_QMTC2(k, bits);
    PS2_VU0J_VBC(add, x, x, pos, pos, k);
    PS2_VU0J_QMFC2(out, pos);
    return out;
}
/* z of the point one unit along the actor's side axis (microprogram 0xb0 returns the cosine in vf2.x). */
static __inline__ f32 side_z(Actor *a) {
    ps2_u128 q = a->rot;
    f32 yaw;
    ps2_u128 pos;
    ps2_u128 k;
    s32 bits;
    f32 out;
    PS2_MMI_PROT3W_W1_NV(yaw, q);
    pos = a->pos;
    PS2_VU0J_MICRO1(bits, 0xb0, yaw);
    PS2_VU0J_QMTC2(k, bits);
    PS2_VU0J_VBC(add, z, x, k, k, pos);
    PS2_VU0J_QMFC2(out, k);
    return out;
}

/* Script op: returns the x and z of the object's first numbered marker (1 to 8), else a point beside the caller. */
void func_00168068(Script *script, s32 args) {
    char name[16];
    Object *obj = av1_fn_002be098(script, args);
    Actor *actor;
    s32 i;

    if (obj != 0) {
        for (i = 0; i < 8; i++) {
            Vec3 *marker;
            av1_fn_003821d0(name, av1_g_00423cd8, i + 1);
            marker = av1_fn_002be530(PS2_PTR(obj->nodes), 3, name);
            if (marker != 0) {
                av1_fn_002bdfe0(script, args, marker->x);
                av1_fn_002bdfe0(script, args, marker->z);
                return;
            }
        }
    }
    actor = (Actor *)PS2_PTR(script->actor);
    av1_fn_002bdfe0(script, args, side_x(actor));
    av1_fn_002bdfe0(script, args, side_z(actor));
}
