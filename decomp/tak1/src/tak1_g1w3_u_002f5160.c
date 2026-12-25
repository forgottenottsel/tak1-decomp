#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 func_002c6370(void *a0, void *a1, s32 a2);
extern void *func_00381908(void *dst, const void *src, s32 len);

typedef const void *(*getfn)(u8 *, s32);

struct Entry {
    u8 pad0[8];
    u8 active;
    u8 pad1[3];
};

struct Obj {
    s32 count;
    s32 vt; /* u8 * */
    s32 pad;
    s32 entries; /* struct Entry * */
};

s32 func_002f5160(struct Obj *o, u8 *out, s32 idx, s32 max_len) {
    s32 r = func_002c6370(o, out, max_len - 1);
    const void *str;
    if (r >= 0 && ((struct Entry *)PS2_PTR(o->entries))[r].active != 0) {
        return r;
    }
    if (idx >= 0 && idx < o->count) {
        str = (*(getfn *)(((u8 *)PS2_PTR(o->vt)) + 0xc))((u8 *)o + *(s16 *)(((u8 *)PS2_PTR(o->vt)) + 8), idx);
        if (str == 0 || ((struct Entry *)PS2_PTR(o->entries))[idx].active == 0) {
            idx = -1;
        }
    }
    if (idx < 0 || idx >= o->count) {
        for (idx = 0; idx < o->count; idx++) {
            if (((struct Entry *)PS2_PTR(o->entries))[idx].active != 0) {
                break;
            }
        }
        if (idx >= o->count) {
            idx = 0;
        }
        str = (*(getfn *)(((u8 *)PS2_PTR(o->vt)) + 0xc))((u8 *)o + *(s16 *)(((u8 *)PS2_PTR(o->vt)) + 8), idx);
    }
    if (str == 0) {
        out[0] = 0;
    } else {
        func_00381908(out, str, max_len - 1);
        out[max_len - 1] = 0;
    }
    return idx;
}
