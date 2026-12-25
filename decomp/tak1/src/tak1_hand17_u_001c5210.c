#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x60]; s16 stop_delta; s16 pad62; s32 stop; } Methods;
typedef struct { u8 pad000[0x1c]; s32 id; } Kind;
typedef struct { u8 pad000[0x30]; s32 methods; u8 pad034[0x620]; s32 type; s32 pad658; s32 kind; u8 is_taken; u8 pad661[0x23]; s32 amount; } Item;
typedef struct { s32 flags; u8 pad04[0xcc]; } Slot;
typedef struct { u8 pad000[0x30c]; s32 slots; u8 pad310[8]; s32 current; } Hands;
typedef struct { u8 pad0000[0xbc]; s32 voice; u8 pad00c0[0x3d88]; s32 hands; u8 pad3e4c[0x648]; s32 item; u8 pad4498[0x50]; f32 flash; } Body;
typedef struct { u8 pad000[0x380]; s32 body; } Player;

enum { TYPE_HEART = 30 };

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define ITEM(address) ((Item *)PS2_PTR(address))

extern s32 av1_gp_00421f38;
extern const char av1_g_003fc358[];
extern void av1_fn_0018fa18(s32 item);
extern void av1_fn_0032ee80(s32 item);
extern void av1_fn_001c4ad8(void *player, s32 kind, s32 amount, s32 a3);
extern void av1_fn_002db940(s32 voice);
extern void av1_fn_0013dd08(s32 screen, const char *name, s32 kind);
extern void av1_fn_002dc8b8(s32 item, f32 delay);

static __inline__ void take(s32 item) {
    ITEM(item)->is_taken = 1;
    av1_fn_0032ee80(item);
}
static __inline__ void stop(s32 address, s32 how) {
    const Methods *methods = (const Methods *)PS2_PTR(ITEM(address)->methods);
    PS2_CALLFN(void, (s32, s32), methods->stop)(address + methods->stop_delta, how);
}
static __inline__ u64 item_flags(const Hands *hands) { return ((const Slot *)PS2_PTR(hands->slots))[hands->current].flags; }

/* Uses up the item in the player's hands. */
void func_001C5210(Player *self) {
    av1_fn_0018fa18(BODY(self)->item);
    take(BODY(self)->item);
    av1_fn_001c4ad8(self, ((const Kind *)PS2_PTR(ITEM(BODY(self)->item)->kind))->id, ITEM(BODY(self)->item)->amount, 0);
    if (ITEM(BODY(self)->item)->type == TYPE_HEART) {
        BODY(self)->flash = 1.0f;
        av1_fn_002db940(BODY(self)->voice);
        av1_fn_0013dd08(av1_gp_00421f38, av1_g_003fc358, 2);
    }
    if (!((item_flags((const Hands *)PS2_PTR(BODY(self)->hands)) >> 3) & 1)) {
        av1_fn_002dc8b8(BODY(self)->item, 0.0f);
        BODY(self)->item = 0;
    } else {
        stop(BODY(self)->item, 1);
    }
}
