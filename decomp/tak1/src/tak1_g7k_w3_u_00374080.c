#include "ps2_types.h"

extern s32 av1_fn_0036fa20(u8 *a0, s32 *a1);
extern u32 av1_fn_00373e48(u8 *d, s32 n);
extern void av1_fn_00370280(u8 *a0);
extern void av1_fn_00373f98(u8 *ctx);
extern void av1_fn_00374190(u8 *self);
extern void av1_fn_00374630(u8 *self);

typedef struct {
    s32 tag;
    s64 pts;
    s64 dts;
} MpegTag;

s32 func_00374080(u8 *a0) {
    for (;;) {
        u32 code;
        av1_fn_00373f98(a0);
        code = av1_fn_00373e48(a0, 0x20);
        switch (code) {
        case 0x1b3:
            av1_fn_00370280(a0);
            break;
        case 0x1b8:
            av1_fn_00374630(a0);
            break;
        case 0x100: {
            MpegTag t;
            av1_fn_00374190(a0);
            t.tag = 5;
            t.pts = -1;
            t.dts = -1;
            av1_fn_0036fa20(*(u8 **)(a0 + 0x858), (s32 *)&t);
            *(s64 *)(a0 + 0x828) = t.pts;
            *(s64 *)(a0 + 0x830) = t.dts;
            return *(s32 *)(a0 + 0x150);
        }
        case 0x1b7:
            return 0;
        }
    }
}
