#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004442a8[];
/* pi and 2 pi */
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern s32 av1_fn_002c1580(s32 clip);
extern s32 av1_fn_002c1690(s32 timer);
extern void av1_fn_002c3920(void *dispatcher, s32 event, void *data, s32 sender, s32 target);

typedef struct { u8 pad0000[0xa4]; s32 anim; u8 pad00a8[0x43f0]; s32 mount; } Actor;
typedef struct { u8 pad000[0x108]; u8 timer[0xc]; s32 clip; } Anim;
typedef struct { s16 delta; s16 pad02; s32 function; } Method;
typedef struct { u8 pad00[0x88]; Method update; } MountVtbl;
typedef struct { u8 pad00[0x30]; s32 vtable; } Mount;
typedef struct { s32 actor; u8 pad004[0x100]; s32 state; } Rider;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define ANIM(self) ((Anim *)PS2_PTR(ACTOR(self)->anim))
#define STATE_TURNING 7
#define EVENT_TURN 0x20011

/* The same angle between -pi and pi; absurdly large ones become 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}
/* The part of a mount that receives events. */
static __inline__ s32 receiver(s32 mount) { return mount != 0 ? mount + 0x200 : 0; }

static __inline__ void mount_update(Mount *mount) {
    const MountVtbl *vtable = (const MountVtbl *)PS2_PTR(mount->vtable);
    PS2_CALLFN(void, (void *), vtable->update.function)((u8 *)mount + vtable->update.delta);
}

/* While turning, tells the mount the yaw (in thousandths) that goes with the time in the turn animation. */
void func_001FA178(Rider *self) {
    switch (self->state) {
        case STATE_TURNING: {
            s32 time = av1_fn_002c1690(PS2_ADDR(ANIM(self)->timer));
            f32 yaw = wrap_angle((f32)time / (f32)av1_fn_002c1580(ANIM(self)->clip) * av1_g_0042b844);
            {
                s32 data = (s32)(yaw * 1000.0f);
                av1_fn_002c3920(av1_g_004442a8, EVENT_TURN, &data, PS2_ADDR(self), receiver(ACTOR(self)->mount));
            }
            mount_update((Mount *)PS2_PTR(ACTOR(self)->mount));
            break;
        }
        case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9: case 10: case 11:
        case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
            break;
    }
}
