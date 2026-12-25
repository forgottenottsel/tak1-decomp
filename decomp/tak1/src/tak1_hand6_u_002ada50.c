#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Node_2ada50 { s32 next; s32 mark; } Node_2ada50;
typedef struct B16_2ada50 { s32 w[4]; } B16_2ada50;
typedef struct Mgr_2ada50 {
    s32 f0;          /* 0x00 */
    s32 head;        /* 0x04: list object, first word is the head node */
    u8 pad08[8];
    u8 pool[16];     /* 0x10 */
    s32 f20;         /* 0x20 */
    s32 items;       /* 0x24: 24-byte entries */
    s32 count;       /* 0x28 */
    u8 f2c;          /* 0x2c */
    u8 f2d;          /* 0x2d */
    u8 pad2e[10];
    s32 cur;         /* 0x38 */
    s32 f3c;         /* 0x3c */
    u8 a40[16];      /* 0x40 */
    B16_2ada50 b50;  /* 0x50 */
    s32 next;        /* 0x60 */
    B16_2ada50 b64;  /* 0x64 */
    u8 f74;          /* 0x74 */
} Mgr_2ada50;

extern void av1_fn_0021d098(s32 p);
extern void av1_fn_0021f030(void *list, s32 a1);
extern void av1_fn_0021f078(void *list, s32 a1, s32 a2, s32 a3);
extern void av1_fn_00298cc0(s32 item);
extern void av1_fn_002adc60(void *p);
extern void av1_fn_00380e38(void *dst, s32 c, s32 n);
extern u8 av1_g_00440f30[];

#define MGR_ ((Mgr_2ada50 *)av1_g_00440f30)

void func_002ADA50(void) {
    s32 n;
    s32 i;
    av1_fn_0021f030(&MGR_->head, 0);
    av1_fn_0021f078(&MGR_->head, MGR_->f0, MGR_->f20, 2416);
    av1_fn_0021f030(MGR_->pool, 0);
    for (n = MGR_->head; n != 0; n = ((Node_2ada50 *)PS2_PTR(n))->next) {
        ((Node_2ada50 *)PS2_PTR(n))->mark = 0;
    }
    for (i = 0; i < MGR_->count; i++) {
        av1_fn_00298cc0(MGR_->items + i * 24);
    }
    if (MGR_->cur != 0 && MGR_->cur != MGR_->next) {
        void *a;
        av1_fn_0021d098(MGR_->cur);
        a = MGR_->a40;
        if (MGR_->next != 0) {
            MGR_->cur = MGR_->next;
            MGR_->b50 = MGR_->b64;
            av1_fn_002adc60(a);
        } else {
            MGR_->cur = 0;
            MGR_->f3c = 0;
            av1_fn_00380e38(a, 0, 16);
            av1_fn_00380e38(&MGR_->b50, 0, 16);
        }
    }
    MGR_->f2c = 1;
    MGR_->f2d = 1;
    MGR_->f74 = 0;
}
