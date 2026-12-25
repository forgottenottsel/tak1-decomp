#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct VtblEntry {
    s16 delta;
    s16 index;
    s32 fn;
} VtblEntry;

typedef struct Target {
    u8 pad0[0x4];
    s32 next; /* struct Target * */
    u8 pad8[0xc];
    u32 mask;
    s32 vtbl; /* VtblEntry * */
} Target;

typedef struct Dispatcher {
    s32 head; /* Target * */
    s32 f04;
    u32 f08;
    u32 f0c;
    s32 f10;
    s32 f14;
    u32 f18;
    u32 f1c;
    s32 arr[1]; /* Target * */
} Dispatcher;

void func_002C3920(Dispatcher *d, u32 a1, s32 a2, s32 a3, Target *t0) {
    if (t0 != 0) {
        ((void (*)(u8 *, u32, s32, s32))PS2_CALLFN(void, (void), ((VtblEntry *)PS2_PTR(t0->vtbl))[2].fn))((u8 *)t0 + ((VtblEntry *)PS2_PTR(t0->vtbl))[2].delta, a1, a2, a3);
    } else {
        u32 m = a1 & d->f08;
        if ((m & d->f18) != 0) {
            if ((m & d->f1c) == m) {
                s32 i = d->f10;
                u32 bit = d->f0c;
                for (; i <= d->f14; i++, bit <<= 1) {
                    if ((m & bit) != 0) {
                        Target *t = (Target *)PS2_PTR(d->arr[i]);
                        ((void (*)(u8 *, u32, s32, s32))PS2_CALLFN(void, (void), ((VtblEntry *)PS2_PTR(t->vtbl))[2].fn))((u8 *)t + ((VtblEntry *)PS2_PTR(t->vtbl))[2].delta, a1, a2, a3);
                        m ^= bit;
                        if (m == 0) {
                            break;
                        }
                    }
                }
            } else {
                Target *t = (Target *)PS2_PTR(d->head);
                while (t != 0) {
                    if ((t->mask & m) != 0) {
                        ((void (*)(u8 *, u32, s32, s32))PS2_CALLFN(void, (void), ((VtblEntry *)PS2_PTR(t->vtbl))[2].fn))((u8 *)t + ((VtblEntry *)PS2_PTR(t->vtbl))[2].delta, a1, a2, a3);
                    }
                    t = (struct Target *)PS2_PTR(t->next);
                }
            }
        }
    }
}
