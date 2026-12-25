#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0xc]; s32 vtable; } Ground;
typedef struct { u8 pad0[0x84]; s32 ground; } Collider;
typedef struct {
    u8 pad0[0x384]; f32 heading;
    u8 pad388[0x3ab4]; s32 collider; u8 pad3e40[8]; s32 inventory;
    u8 pad3e4c[0x644]; s32 next_weapon; s32 weapon; u8 pad4498[0xc]; f32 camera_low; f32 camera_high; u8 pad44ac[4];
    ps2_u128 camera_target;
} Actor;
typedef struct {
    s32 actor;
    u8 pad4[0xf4]; u16 animation; u8 padfa[2]; s32 ground; f32 heading; s32 action; u8 pad108; u8 finished;
    u8 pad10a[0x26]; s32 start[4];
} ActionState;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define HINTS ((u8 *)PS2_PTR(av1_gp_00421628) + 0x5114)
#define PLAY(self, animation) av1_fn_001c19a0((self)->actor, animation, 1, 1, 0, 1)

extern void av1_fn_00124080(void *hints, s32 hint, s32 mode, f32 time);
extern void av1_fn_0018fa18(s32 weapon);
extern void av1_fn_001b9458(s32 actor, void *start);
extern s32 av1_fn_001c19a0(s32 actor, u16 animation, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_001c48a8(s32 inventory, s32 a1);
extern s32 av1_gp_00421628;

static __inline__ void set_vector(ps2_u128 *v, f32 x, f32 y, f32 z) {
    ps2_u128 xz;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(*v, y, xz);
}
/* Id of the ground the actor stands on, 0 in the air. */
static __inline__ s32 ground_id(const Actor *actor) {
    s32 ground = ((Collider *)PS2_PTR(actor->collider))->ground;
    const VEntry *method;

    if (ground == 0) return 0;
    method = (const VEntry *)PS2_PTR(((Ground *)PS2_PTR(ground))->vtable + 0x28);
    return PS2_CALLFN(s32, (s32), method->fn)(ground + method->delta);
}

/* Starts the chosen action: remembers where the actor stands and plays the action's animation. */
void func_001F98E8(ActionState *self) {
    Actor *actor;

    av1_fn_001b9458(self->actor, self->start);
    self->ground = ground_id(ACTOR(self));
    self->heading = ACTOR(self)->heading;
    self->animation = 0;
    self->finished = 0;
    switch (self->action) {
    case 1:
        PLAY(self, 0xD00);
        self->animation = 0xD00;
        ACTOR(self)->weapon = ACTOR(self)->next_weapon;
        break;
    case 2:
        PLAY(self, 0xD02);
        self->animation = 0xD02;
        ACTOR(self)->weapon = ACTOR(self)->next_weapon;
        break;
    case 15:
        PLAY(self, 0xD01);
        self->animation = 0xD01;
        break;
    case 19:
        PLAY(self, 0xD03);
        self->animation = 0xD03;
        break;
    case 11:
        PLAY(self, 0x2200);
        self->animation = 0x2200;
        break;
    case 14:
        PLAY(self, 0x2A00);
        self->animation = 0x2A00;
        break;
    case 12:
        PLAY(self, 0x2400);
        self->animation = 0x2400;
        break;
    case 9:
        PLAY(self, 0x1B00);
        self->animation = 0x1B00;
        ACTOR(self)->weapon = ACTOR(self)->next_weapon;
        av1_fn_0018fa18(ACTOR(self)->weapon);
        break;
    case 4:
        av1_fn_00124080(HINTS, 0, 0, 0.0f);
        PLAY(self, 0xE00);
        self->animation = 0xE00;
        break;
    case 5:
        PLAY(self, 0xF00);
        self->animation = 0xF00;
        break;
    case 13:
        PLAY(self, 0x2600);
        self->animation = 0x2600;
        break;
    case 6:
        PLAY(self, 0x500);
        self->animation = 0x500;
        break;
    case 16:
        PLAY(self, 0x3600);
        self->animation = 0x3600;
        break;
    case 17:
        PLAY(self, 0x3900);
        self->animation = 0x3900;
        break;
    case 7:
        actor = ACTOR(self);
        actor->camera_low = 43.9f;
        actor->camera_high = 91.6f;
        set_vector(&ACTOR(self)->camera_target, 53.4f, 11.4f, -122.2f);
        PLAY(self, 0x1000);
        break;
    case 8:
        PLAY(self, 0x1600);
        self->animation = 0x1600;
        av1_fn_001c48a8(ACTOR(self)->inventory, 0);
        break;
    case 10:
        PLAY(self, 0x2100);
        self->animation = 0;
        break;
    case 18:
        PLAY(self, 0x3700);
        self->animation = 0;
        break;
    case 3:
        break;
    }
}
