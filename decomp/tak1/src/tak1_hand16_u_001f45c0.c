#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 q; } Vector;
typedef struct { u8 pad00[0x28]; s16 kind_delta; s16 pad2a; s32 kind; } Methods;
typedef struct { u8 pad00[0xc]; s32 methods; } Item;
typedef struct { u8 pad00[0x74]; u8 items[0x10]; s32 current; } Inventory;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity;  /* 0x080 */
    u8 pad090[0xf0];
    s32 collision;      /* 0x180 */
    u8 pad184[0x7c];
    u8 center[0x365];   /* 0x200 */
    u8 is_carried;      /* 0x565 */
    u8 pad566;
    u8 is_solid;        /* 0x567 */
} Mount;
typedef struct { u8 pad0000[0x40]; ps2_u128 position; u8 pad0050[0x334]; f32 angle; u8 pad0388[0x3ab4]; s32 inventory; u8 pad3e40[0x4e8]; s32 mount; } Player;
typedef struct { u8 pad000[0xe8]; u8 camera[0x50]; u8 far_view[0x168]; u8 near_view[4]; } Views;
typedef struct {
    s32 player;          /* 0x00 */
    u8 pad04[4];
    u8 listener[0x94];   /* 0x08 */
    s32 views;           /* 0x9c */
    u8 pada0[0x38];
    s32 old_collision;   /* 0xd8 */
    s32 flags;           /* 0xdc */
    f32 old_volume;      /* 0xe0 */
    s32 time;            /* 0xe4 */
} State;

enum { IS_RIDING = 2, VOLUME_ITEM = 10 };

extern s32 av1_g_0042ad48;    /* collision kinds of a mount that is ridden */
extern u8 av1_g_004442a8[];   /* event queue */
extern f32 av1_g_0042b864;    /* degrees in a radian */
extern const f32 av1_g_00426dbc[];
extern void av1_fn_001b9458(s32 player, void *listener);
extern s32 av1_fn_001c19a0(s32 player, s32 animation, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_002c3920(void *queue, s32 event, s32 a2, s32 player, const void *center);
extern void av1_fn_002d24e0(void *position, const void *to, f32 angle, f32 time);
extern void av1_fn_0030bee0(s32 mount, ps2_u128 position);
extern void av1_fn_001f4060(void *camera, const void *view);
extern void av1_fn_001f40b0(void *camera, const void *view);
extern void av1_fn_0030d218(s32 mount, s32 on);
extern s32 av1_fn_00226b80(void *items, s32 kind);
extern f32 av1_fn_001afe88(s32 item);
extern void av1_fn_001afe90(s32 item, f32 volume, f32 time);

#define PLAYER(self) ((Player *)PS2_PTR((self)->player))
#define MOUNT(self) ((Mount *)PS2_PTR(PLAYER(self)->mount))
#define VIEWS(self) ((Views *)PS2_PTR((self)->views))

static __inline__ void stop(Mount *mount) { ps2_u128 zero; PS2_MMI_ZERO_NV(zero); mount->velocity = zero; }
static __inline__ s32 kind_of(s32 address) {
    const Methods *methods;
    if (address == 0) return 0;
    methods = (const Methods *)PS2_PTR(((const Item *)PS2_PTR(address))->methods);
    return PS2_CALLFN(s32, (s32), methods->kind)(address + methods->kind_delta);
}
static __inline__ s32 current_kind(const Inventory *inventory) { return kind_of(inventory->current); }

/* Starts riding: puts the player on the mount, turns the camera to it and lowers the sound of the held item. */
void func_001F45C0(State *self) {
    Inventory *inventory;
    Vector position;
    self->time = 0;
    self->old_collision = MOUNT(self)->collision;
    MOUNT(self)->collision = av1_g_0042ad48;
    MOUNT(self)->is_carried = 1;
    av1_fn_001b9458(self->player, self->listener);
    av1_fn_001c19a0(self->player, 0x1800, 0, 0, 0, 1);
    av1_fn_002c3920(av1_g_004442a8, 0x2001a, 0, self->player, PLAYER(self)->mount ? MOUNT(self)->center : 0);
    position.q = MOUNT(self)->position;
    av1_fn_002d24e0(&PLAYER(self)->position, &position, PLAYER(self)->angle * av1_g_0042b864, 0.75f);
    av1_fn_0030bee0(PLAYER(self)->mount, position.q);
    stop(MOUNT(self));
    self->flags |= IS_RIDING;
    av1_fn_001f4060(VIEWS(self)->camera, VIEWS(self)->far_view);
    av1_fn_001f40b0(VIEWS(self)->camera, VIEWS(self)->near_view);
    MOUNT(self)->is_solid = 0;
    av1_fn_0030d218(PLAYER(self)->mount, 1);
    inventory = (Inventory *)PS2_PTR(PLAYER(self)->inventory);
    if (current_kind(inventory) == VOLUME_ITEM) {
        s32 item = av1_fn_00226b80(inventory->items, VOLUME_ITEM);
        self->old_volume = av1_fn_001afe88(item);
        av1_fn_001afe90(item, -3.5f, av1_g_00426dbc[0]);
    }
}
