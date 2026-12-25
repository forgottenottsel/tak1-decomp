#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028e020(s32 list, s32 index);
extern s32 av1_fn_00298d60(s32 owner, s32 wanted);
extern s32 av1_fn_002ae118(s32 handle);

typedef struct { u16 count; } __attribute__((packed)) PartList; /* not aligned */

typedef struct {
    u8 pad_000[0x8d0];
    s32 owner;              /* 0x8d0 */
    s32 parts;              /* 0x8d4 */
} Recorder;

typedef struct {
    u8 pad_00[0x88];
    s32 owner;              /* 0x88 */
} Part;

/* Finds what is attached under the key `wanted`: on the recorder's object or on one of its parts. */
s32 func_002AE318(s32 wanted, s32 handle) {
    Recorder *r = (Recorder *)PS2_PTR(av1_fn_002ae118(handle));
    if (r != 0 && r->owner != 0) {
        s32 found = av1_fn_00298d60(r->owner, wanted);
        if (found != 0) return found;
        if (r->parts != 0) {
            s32 i;
            for (i = 0; i < ((PartList *)PS2_PTR(r->parts))->count; i++) {
                s32 part = av1_fn_0028e020(r->parts, i);
                found = av1_fn_00298d60(((Part *)PS2_PTR(part))->owner, wanted);
                if (found != 0) return found;
            }
        }
    }
    return 0;
}
