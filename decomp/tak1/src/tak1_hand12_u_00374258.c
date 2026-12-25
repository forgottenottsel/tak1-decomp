#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* What to do for each kind of extension, by the number in its header. */
typedef struct {
    void (*read[11])(void *decoder);
} Readers;

#define LAST_KIND 10
#define EXTENSION_START 0x1b5
#define USER_DATA_START 0x1b2

extern u8 av1_g_0041db50[];
extern void av1_fn_00373f98(void *decoder);            /* goes to the next start code */
extern void av1_fn_00373d58(void *decoder, s32 bits);  /* skips bits */
extern u32 av1_fn_00373e48(void *decoder, s32 bits);   /* takes bits */
extern u32 av1_fn_00373c50(void *decoder, s32 bits);   /* looks at bits */

static __inline__ u32 known(u32 kind, u32 last) {
    return kind > last ? 0 : kind;
}

/* Reads the extensions at this place in a video stream and skips user data. */
void func_00374258(void *decoder) {
    Readers readers = *(Readers *)(void *)av1_g_0041db50;
    u32 code;
    u32 kind;

    av1_fn_00373f98(decoder);
    while ((code = av1_fn_00373c50(decoder, 32)) == EXTENSION_START || code == USER_DATA_START) {
        if (code == EXTENSION_START) {
            av1_fn_00373d58(decoder, 32);
            kind = av1_fn_00373e48(decoder, 4);
            readers.read[known(kind, LAST_KIND)](decoder);
            av1_fn_00373f98(decoder);
        } else {
            av1_fn_00373d58(decoder, 32);
            av1_fn_00373f98(decoder);
        }
    }
}
