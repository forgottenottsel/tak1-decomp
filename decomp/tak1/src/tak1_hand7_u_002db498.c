#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381908(s32 dst, s32 src, s32 n);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_002dbb60(s32 mem);
extern s32 av1_fn_002dbc10(s32 layer, s32 owner, s32 name);
extern void av1_fn_002db418(s32 list, s32 flags);
extern s32 av1_fn_002e8430(s32 layer, s32 other);
extern s32 av1_fn_002db400(s32 mem);
extern u8 av1_fn_002dc148(s32 layer);
extern void av1_fn_002db798(s32 list, s32 owner, s32 mask);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define NEXT(layer) S32_AT(layer, 0x190)
#define VTABLE(o) S32_AT(o, 0x40)
#define VCALL(o, off, arg)                                                                            \
    PS2_CALLFN(s32, (s32, s32), S32_AT(VTABLE(o), (off) + 4))((o) + *(s16 *)PS2_PTR(VTABLE(o) + (off)), arg)
#define DELETE(o)                                                                                     \
    PS2_CALLFN(void, (s32, s32), S32_AT(VTABLE(o), 12))((o) + *(s16 *)PS2_PTR(VTABLE(o) + 8), 3)

/* Builds the list of animation layers for an object. Entry names have the form "layer!clip"; each new layer name gets one
 * layer object, sorted by priority. Returns the list, or 0 when there is nothing to build or an allocation fails. */
s32 func_002DB498(s32 self) {
    char name[16];
    s32 set = S32_AT(self, 0xc);
    s32 list = 0;
    s32 entry;
    s32 i;
    s32 n;
    s32 layer;
    s32 it;
    s32 mask;
    s32 text;

    if (set == 0) {
        return 0;
    }
    entry = S32_AT(set, 4);
    if (entry == 0) {
        return 0;
    }
    for (i = 0; i < *(u16 *)PS2_PTR(set); i++, entry += 0xf0) {
        n = 0;
        text = entry + 0xb0;
        do {
            if (*(s8 *)PS2_PTR(text + n) == '!') {
                av1_fn_00381908(PS2_ADDR(name), text, n);
                name[n] = 0;
                if (list != 0 && VCALL(S32_AT(list, 0), 0x30, PS2_ADDR(name)) != 0) {
                    break;
                }
                layer = av1_fn_002dbb60(av1_fn_0021d158(0x1a0));
                if (layer == 0 || av1_fn_002dbc10(layer, self, PS2_ADDR(name)) == 0) {
                    if (layer != 0) {
                        DELETE(layer);
                    }
                    if (list != 0) {
                        av1_fn_002db418(list, 3);
                    }
                    return 0;
                }
                it = 0;
                if (list != 0) {
                    for (it = S32_AT(list, 0); it != 0; it = NEXT(it)) {
                        if (av1_fn_002e8430(it, layer) != 0) {
                            break;
                        }
                    }
                }
                if (it != 0) {
                    break;
                }
                if (list == 0) {
                    list = av1_fn_002db400(av1_fn_0021d158(12));
                    if (list == 0) {
                        if (layer != 0) {
                            DELETE(layer);
                        }
                        return 0;
                    }
                    S32_AT(list, 0) = layer;
                    NEXT(layer) = 0;
                } else {
                    u8 priority = av1_fn_002dc148(layer);
                    if (priority < av1_fn_002dc148(S32_AT(list, 0))) {
                        NEXT(layer) = S32_AT(list, 0);
                        S32_AT(list, 0) = layer;
                    } else {
                        s32 prev = S32_AT(list, 0);
                        while ((it = NEXT(prev)) != 0) {
                            if (priority < av1_fn_002dc148(it)) {
                                break;
                            }
                            prev = it;
                        }
                        NEXT(layer) = it;
                        NEXT(prev) = layer;
                    }
                }
                break;
            }
            n++;
        } while (n < 16);
    }
    if (list != 0) {
        mask = 0;
        for (it = S32_AT(list, 0); it != 0; it = NEXT(it)) {
            s32 child;
            for (child = S32_AT(it, 0); child != 0; child = S32_AT(child, 0)) {
                NEXT(child) = NEXT(it);
            }
            mask |= 1 << av1_fn_002dc148(it);
        }
        av1_fn_002db798(list, self, mask);
    }
    return list;
}
