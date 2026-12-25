#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_001515b0(void *clips, s32 clip);
extern void av1_fn_00124080(void *hints, s32 hint, s32 mode, f32 time);
extern s32 av1_fn_0013dd08(s32 speaker, const void *name, s32 flags);
extern void av1_fn_00151640(void *clips, s32 clip);
extern void av1_fn_001be388(s32 owner, s32 on);
extern void av1_fn_001be4d0(s32 owner, s32 on);
extern void av1_fn_001c0bf0(s32 owner, s32 clip, s32 blend);
extern void av1_fn_001c4490(void *bag);
extern void av1_fn_001c70a0(void *held, s32 on);
extern void av1_fn_002c1878(void *timer, f32 speed);
extern void av1_fn_002c3920(void *dispatcher, s32 event, s32 data, s32 sender, s32 target);
extern void av1_fn_0032ee80(void *thing);
/* The menu state and the game. */
extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;
/* "SPIP040" */
extern const char av1_g_00425f20[];
extern u8 av1_g_004442a8[];

/* Animation channel of the item in hand. */
typedef struct { u8 pad000[0x40]; u8 clips[0x1fc]; s32 mode; } HeldItem;
typedef struct {
    u8 pad0000[0xa4];
    s32 anim;           /* 0x00a4 */
    u8 pad00a8[0x3da8];
    HeldItem held;      /* 0x3e50 */
    u8 pad4090[0x404];
    s32 carried;        /* 0x4494 */
} Owner;
typedef struct { u8 pad000[0x660]; u8 in_use; } Thing;
typedef struct { u8 pad000[0x11c]; u8 timer[4]; } Anim;
typedef struct { u8 pad0000[0x5114]; u8 hints[4]; } MenuState;
typedef struct { s32 count; u32 flags; s32 unused; } Slot;
typedef struct {
    s32 unk00;
    s32 last_item;      /* 0x004 */
    u8 pad08[0x10];
    Slot slots[64];     /* 0x018 */
    s32 item;           /* 0x318 */
    s32 item_flags;     /* 0x31c */
    u8 pad320[0xc];
    s32 weapon;         /* 0x32c */
    u8 pad330[0x50];
    s32 owner;          /* 0x380 */
} Bag;

#define OWNER(bag) ((Owner *)PS2_PTR((bag)->owner))
#define THING_PTR(address) ((Thing *)PS2_PTR(address))
#define HINTS (((MenuState *)PS2_PTR(av1_gp_00421628))->hints)
#define NO_CLIP (-1)

static __inline__ void held_play(HeldItem *held, s32 clip, s32 mode) {
    av1_fn_00151640(held->clips, clip);
    held->mode = mode;
}
/* Starts a clip of the item in hand. */
static __inline__ void held_start(Bag *self, s32 clip, s32 mode) {
    av1_fn_001515b0(OWNER(self)->held.clips, clip);
    held_play(&OWNER(self)->held, clip, mode);
}
static __inline__ void held_show(Bag *self) { av1_fn_001c70a0(&OWNER(self)->held, 1); }
/* Whether the bag holds more than one of an item, counting the one in hand. */
static __inline__ u8 has_several(const Bag *self, s32 item) {
    u32 count = self->slots[item].count;
    return (self->item == item ? count + 1 : count) > 1;
}

/* Takes an item in hand: puts the old one away, then shows the new one and plays the move that goes with it. */
void func_001C4AD8(Bag *self, s32 item, s32 flags, s32 keep_old) {
    s32 clip;
    u8 use_thing;
    f32 speed;
    s32 move;

    if (keep_old == 0) av1_fn_001c4490(self);
    self->item_flags = flags;
    self->item = item;
    clip = NO_CLIP;
    use_thing = 0;
    speed = 0.0f;
    move = 0;
    switch (item) {
        case 2:
            if (has_several(self, 2)) held_start(self, 8, 7);
            else held_start(self, 0x1b, 12);
            held_show(self);
            av1_fn_001be4d0(self->owner, 1);
            av1_fn_001be388(self->owner, 0);
            self->weapon = 2;
            break;
        case 1:
            held_start(self, 0x2c, 14);
            held_show(self);
            av1_fn_001be4d0(self->owner, 0);
            av1_fn_001be388(self->owner, 1);
            if (self->slots[14].count != 0) av1_fn_00124080(HINTS, 15, 0, 5.0f);
            else av1_fn_00124080(HINTS, 14, 0, 5.0f);
            self->weapon = 1;
            break;
        case 4:
            clip = 4;
            use_thing = 1;
            speed = 0.6f;
            move = 0x3e8001e;
            break;
        case 25:
            clip = 0x15;
            use_thing = 1;
            speed = 0.6f;
            move = 0x3e8001e;
            break;
        case 17:
            clip = 10;
            use_thing = 1;
            speed = 0.84f;
            move = 0x3e8001e;
            break;
        case 15:
            clip = 7;
            use_thing = 1;
            speed = 0.6f;
            move = 0x3e8001e;
            break;
        case 7:
            clip = 5;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 8:
            clip = 6;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 12:
            clip = 12;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 5:
            clip = 0x2b;
            use_thing = 1;
            break;
        case 10:
            clip = 14;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 14:
            clip = 0x32;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 41:
            clip = 0x3c;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 38:
            clip = 0x33;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 22:
            clip = 0x10;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 23:
            clip = 0x11;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 11:
            clip = 1;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 27:
            clip = 0x1a;
            use_thing = 1;
            speed = 0.8f;
            move = 0x3e8008e;
            av1_fn_0013dd08(av1_gp_00421f38, av1_g_00425f20, 20);
            break;
        case 29:
            clip = 0x21;
            use_thing = 1;
            speed = 0.8f;
            move = 0x3e8008e;
            break;
        case 30:
            clip = 0x23;
            use_thing = 1;
            speed = 0.6f;
            move = 0x3e8001e;
            break;
        case 28:
            clip = 15;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 21:
            clip = 0x25;
            use_thing = 1;
            speed = 0.2f;
            move = 0x3e8001e;
            break;
        case 3:
            av1_fn_002c3920(av1_g_004442a8, 0x800c0, 0, 0, 0);
            clip = 3;
            use_thing = 1;
            break;
        case 0: case 6: case 9: case 13: case 16: case 18: case 19: case 20: case 24: case 26:
        case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 39: case 40:
            break;
    }
    if (clip != NO_CLIP) {
        held_start(self, clip, 1);
        held_show(self);
    }
    if (use_thing) {
        Thing *thing = THING_PTR(OWNER(self)->carried);
        if (thing != 0) {
            thing->in_use = 1;
            av1_fn_0032ee80(thing);
        }
    }
    if (speed > 0.0f) {
        av1_fn_001c0bf0(self->owner, move, 0x1000);
        av1_fn_002c1878(((Anim *)PS2_PTR(OWNER(self)->anim))->timer, speed);
    }
    self->last_item = self->item;
}
