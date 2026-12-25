#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00143df0(s32 card, s32 slot);
extern void av1_fn_0033bc00(void *dialog, const void *label, s32 key);
extern void av1_fn_0033bd40(void *dialog);
extern void av1_fn_0033bfb8(void *dialog, const void *text);
extern void av1_fn_0033c328(void *dialog, s32 key);
extern void av1_fn_0033c630(void *dialog, s32 on);
extern void *av1_fn_00343040(const void *fmt, ...);
extern void av1_fn_003463b8(void *sound);
extern s32 av1_g_00421628;
extern u8 av1_g_00420c74;
extern u8 av1_g_00420f20[]; /* "Yes" */
extern u8 av1_g_00420f28[]; /* "No" */
extern u8 av1_g_00420fe8[]; /* "Try Again" */
extern u8 av1_g_003f0490[];
extern u8 av1_g_003f0560[];
extern u8 av1_g_003f05d8[];
extern u8 av1_g_003f0a90[];
extern u8 av1_g_003f0af0[]; /* "Format Memory Card" */

#define GAME av1_g_00421628
#define CARD (*(s32 *)PS2_PTR(GAME + 0x51e0))
#define CARD_SLOT(card) (*(s32 *)PS2_PTR((card) + 0x44))
#define U8AT(p, off) (*(u8 *)PS2_PTR((p) + (off)))

/* Texts without a quoted string above, and the result codes below, are named after their use here. */
#define TXT_YES av1_g_00420f20
#define TXT_NO av1_g_00420f28
#define TXT_TRY_AGAIN av1_g_00420fe8
#define TXT_SPACE_NEEDED av1_g_003f0490
#define TXT_CONTINUE av1_g_003f0560
#define TXT_OVERWRITE av1_g_003f05d8
#define TXT_UNFORMATTED av1_g_003f0a90
#define TXT_FORMAT av1_g_003f0af0

enum { KEY_ACCEPT = 0x100, KEY_CANCEL = 0x201, KEY_FORMAT = 0x202 };

/* Result codes of a memory card operation. */
enum { CARD_NO_SPACE = 1, CARD_EXISTS = 4, CARD_NO_SPACE_SLOT = 8, CARD_UNFORMATTED = 9 };

typedef struct {
    u8 pad00000[0xd2b0];
    u8 dialog[0x1c0];  /* 0xd2b0 */
    u8 sound[0x3c7f4]; /* 0xd470 */
    u8 formatting;     /* 0x49c64 */
} Menu;

/* Opens the dialog that belongs to the result of a memory card operation. */
void func_00119BE0(Menu *self, s32 result) {
    s32 free_blocks = av1_fn_00143df0(CARD, CARD_SLOT(CARD));
    s32 needed = av1_fn_00143df0(CARD, 0) + av1_fn_00143df0(CARD, 1) + av1_fn_00143df0(CARD, 2);

    U8AT(GAME, 0xfc) = 0;
    av1_g_00420c74 = 0;
    switch (result) {
    case CARD_NO_SPACE: {
        void *dialog = self->dialog;
        s32 slot_blocks;
        av1_fn_0033bd40(dialog);
        av1_fn_0033bc00(dialog, TXT_YES, KEY_ACCEPT);
        av1_fn_0033bc00(dialog, TXT_NO, KEY_CANCEL);
        av1_fn_0033c328(dialog, KEY_CANCEL);
        av1_fn_0033c630(dialog, 1);
        slot_blocks = av1_fn_00143df0(CARD, 0);
        av1_fn_0033bfb8(dialog, av1_fn_00343040(TXT_SPACE_NEEDED, slot_blocks, needed));
        av1_fn_003463b8(self->sound);
        U8AT(GAME, 0xb0) = 0;
        break;
    }
    case CARD_EXISTS: {
        void *dialog = self->dialog;
        av1_fn_0033bd40(dialog);
        av1_fn_0033bc00(dialog, TXT_YES, KEY_ACCEPT);
        av1_fn_0033bc00(dialog, TXT_NO, KEY_CANCEL);
        av1_fn_0033bfb8(dialog, av1_fn_00343040(TXT_OVERWRITE, free_blocks, needed));
        av1_fn_0033c630(dialog, 1);
        av1_fn_0033c328(dialog, KEY_CANCEL);
        av1_fn_003463b8(self->sound);
        break;
    }
    case CARD_NO_SPACE_SLOT: {
        void *dialog = self->dialog;
        av1_fn_0033bd40(dialog);
        av1_fn_0033bfb8(dialog, av1_fn_00343040(TXT_SPACE_NEEDED, free_blocks, needed));
        av1_fn_003463b8(self->sound);
        av1_fn_0033bc00(dialog, TXT_YES, KEY_ACCEPT);
        av1_fn_0033bc00(dialog, TXT_NO, KEY_CANCEL);
        av1_fn_0033c630(dialog, 1);
        av1_fn_0033c328(dialog, KEY_CANCEL);
        break;
    }
    case CARD_UNFORMATTED: {
        void *dialog = self->dialog;
        av1_fn_0033bd40(dialog);
        av1_fn_0033bfb8(dialog, TXT_UNFORMATTED);
        self->formatting = 0;
        av1_fn_0033bc00(dialog, TXT_FORMAT, KEY_FORMAT);
        break;
    }
    default: {
        void *dialog = self->dialog;
        av1_fn_0033bc00(dialog, TXT_CONTINUE, KEY_ACCEPT);
        av1_fn_0033bc00(dialog, TXT_TRY_AGAIN, KEY_CANCEL);
        av1_fn_0033c630(dialog, 1);
        av1_fn_003463b8(self->sound);
        av1_fn_0033bfb8(dialog, av1_fn_00343040(TXT_SPACE_NEEDED, free_blocks, needed));
        break;
    }
    }
}
