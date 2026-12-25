#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_g_00421628; /* application */
extern s32 av1_g_00421f38; /* game */
extern s32 av1_g_0042a8f8; /* memory card */
extern const char av1_g_00420ed0[]; /* "New Game" */
extern const char av1_g_00420ca0[]; /* "Load Game" */
extern u8 av1_g_001169e0[]; /* menu callback */
extern void av1_fn_0021f8a0(f32);
extern void av1_fn_0021f948(void);
extern s32 av1_fn_00143950(s32);
extern s32 av1_fn_00143c50(s32, s32);
extern void av1_fn_0033b0f8(s32, s32, f32);
extern void av1_fn_00138808(s32, s32, s32);
extern void av1_fn_001139b8(s32, s32, s32);
extern void av1_fn_0033b310(s32, const char *);
extern void av1_fn_0033c310(s32, void *, s32);

typedef struct {
    u8 pad00[0x44];
    s32 current; /* slot in use */
    u8 pad48[5];
    u8 used[3]; /* one flag per slot */
} SaveSlots;

typedef struct {
    u8 pad00[0xec];
    s32 start_mode;
    u8 pad_f0[0xc];
    u8 checking_card;
    u8 pad_fd[0x51e0 - 0xfd];
    s32 saves; /* SaveSlots */
} App;

typedef struct {
    u8 pad00[0x38d5];
    u8 card_optional;
} Game;

#define APP ((App *)PS2_PTR(av1_g_00421628))
#define GAME ((Game *)PS2_PTR(av1_g_00421f38))
#define VTBL(o, n) (*(s32 *)PS2_PTR((o) + (n)))
/* Virtual call: each slot holds a this-adjustment and a function address. */
#define VTHIS(o, vt, n) ((o) + *(s16 *)PS2_PTR((vt) + (n)))
#define VFN(ret, args, vt, n) PS2_CALLFN(ret, args, *(s32 *)PS2_PTR((vt) + (n) + 4))

enum { CARD_OK = 0, CARD_ABSENT = 3, CARD_ERROR = 4, SAVE_SLOTS = 3 };

/* Fill the start page (title and callback), then show it. */
#define open_page(self, title) do { \
    s32 page = (self) + 0x185f0; \
    av1_fn_001139b8(page, 0, 1); \
    av1_fn_0033b310(page, title); \
    av1_fn_0033c310((self) + 0x23b30, av1_g_001169e0, self); \
    VFN(void, (s32), VTBL(self, 0x1a0), 0x458)(VTHIS(self, VTBL(self, 0x1a0), 0x458)); \
} while (0)

/* Report a memory card error to the screen's handler. */
static __inline__ void card_error(s32 self, s32 status) {
    VFN(void, (s32, s32), VTBL(self, 0x1a0), 0x368)(VTHIS(self, VTBL(self, 0x1a0), 0x368), status);
}

static __inline__ s32 slot_used(s32 saves, s32 slot) {
    const u8 *used = ((SaveSlots *)PS2_PTR(saves))->used;
    return used[slot];
}

/* Start menu: check the memory card and its three save slots, then load the first save, or open the "New Game" or
   "Load Game" page. */
void func_00117160(s32 self) {
    s32 status;
    APP->checking_card = 1;
    VFN(void, (s32), VTBL(self, 0x1a0), 0x388)(VTHIS(self, VTBL(self, 0x1a0), 0x388));
    av1_fn_0021f8a0(2.0f);
    {
        s32 card = av1_g_0042a8f8;
        status = VFN(s32, (s32, s32), VTBL(card, 8), 0x10)(VTHIS(card, VTBL(card, 8), 0x10), 0);
    }
    APP->checking_card = 0;
    if ((status != CARD_OK && status != CARD_ABSENT) || (status == CARD_ABSENT && !GAME->card_optional)) {
        card_error(self, status);
    } else {
        status = av1_fn_00143950(APP->saves);
        if (status != CARD_OK && status != CARD_ABSENT && !GAME->card_optional) {
            card_error(self, status);
        } else {
            s32 used;
            s32 first;
            s32 i;
            av1_fn_0033b0f8(self + 0x6a30, 0, 0.2f);
            used = 0;
            first = -1;
            for (i = 0; i < SAVE_SLOTS; i++) {
                if (slot_used(APP->saves, i)) {
                    used++;
                    if (first == -1) first = i;
                }
            }
            if (GAME->card_optional) {
                if (used > 0) {
                    ((SaveSlots *)PS2_PTR(APP->saves))->current = first;
                    status = av1_fn_00143c50(APP->saves, first);
                    if (used == SAVE_SLOTS && status != CARD_OK && status != CARD_ABSENT) {
                        card_error(self, CARD_ERROR);
                        goto done;
                    }
                    if (status == CARD_OK || status == CARD_ABSENT) {
                        APP->start_mode = 2;
                        av1_fn_00138808(av1_g_00421f38, -1, 0);
                        goto done;
                    }
                }
                open_page(self, av1_g_00420ed0);
            } else {
                open_page(self, av1_g_00420ca0);
            }
        }
    }
done:
    av1_fn_0021f948();
}
