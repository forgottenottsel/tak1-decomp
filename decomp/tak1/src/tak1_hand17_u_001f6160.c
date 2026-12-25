#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[8]; s16 set_delta; s16 pad0a; s32 set; } Setting;
typedef struct { u8 pad00[0x28]; s16 kind_delta; s16 pad2a; s32 kind; } Methods;
typedef struct { s32 pad00; s32 methods; } Object;
typedef struct { u8 pad00[0xc]; s32 methods; } Weapon;
typedef struct { u8 pad00[0x74]; u8 list[0x10]; s32 weapon; } Hands;
typedef struct { u8 pad0000[0x28]; s32 target; u8 pad002c[0x3f0]; s32 speed; u8 pad0420[0x3a1c]; s32 hands; } Body;
typedef struct { s32 body; u8 pad004[0xb8]; f32 blend; u8 pad0c0[0x30]; u8 swing[0x30]; u8 trail[4]; } State;

enum { THROWN = 10 };

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern s32 av1_gp_00421628;
extern void av1_fn_001f67a8(void *state);
extern void av1_fn_00288480(void *swing);
extern void av1_fn_001f9048(void *trail);
extern void av1_fn_00124080(s32 camera, s32 a1, f32 amount, s32 a2);
extern s32 av1_fn_00226b80(const void *list, s32 kind);
extern void av1_fn_001afe90(s32 item, f32 blend, f32 speed);

static __inline__ s32 weapon_kind(s32 address) {
    s32 kind = 0;
    if (address) {
        const Methods *methods = (const Methods *)PS2_PTR(((const Weapon *)PS2_PTR(address))->methods);
        kind = PS2_CALLFN(s32, (s32), methods->kind)(address + methods->kind_delta);
    }
    return kind;
}
static __inline__ void set(s32 address, const void *value) {
    const Setting *methods = (const Setting *)PS2_PTR(((const Object *)PS2_PTR(address))->methods);
    PS2_CALLFN(void, (s32, const void *), methods->set)(address + methods->set_delta, value);
}

/* Leaves the attack: ends its swing, trail and camera effect, lets a thrown weapon go and stops the body. */
void func_001F6160(State *self) {
    const Hands *hands;
    s32 speed;
    av1_fn_001f67a8(self);
    av1_fn_00288480(self->swing);
    av1_fn_001f9048(self->trail);
    av1_fn_00124080(av1_gp_00421628 + 0x5114, 0, 0.0f, 0);
    hands = (const Hands *)PS2_PTR(BODY(self)->hands);
    if (weapon_kind(hands->weapon) == THROWN) av1_fn_001afe90(av1_fn_00226b80(hands->list, THROWN), self->blend, 1.0f);
    speed = 0;
    set(BODY(self)->speed, &speed);
    BODY(self)->target = 0;
}
