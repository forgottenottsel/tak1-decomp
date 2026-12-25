#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct {
    s16 adj;
    s16 pad;
    s32 fn;
} VtEntry_33;

static inline void call_vt(u8 *obj, s32 off) {
    VtEntry_33 *e = (VtEntry_33 *)(*(u8 **)(obj + 0x1a0) + off);
    PS2_CALLFN(void, (void *), e->fn)(obj + e->adj);
}

void func_0033FCD8(u8 *a0) {
    call_vt(a0, 0x310);
    if (*(u8 **)(a0 + 0x4) == 0 && (*(s32 *)(a0 + 0x50) == 0 || a0[0x114] == 0)) {
        call_vt(a0, 0x50);
    } else if (*(s32 *)(a0 + 0x60) == 0) {
        call_vt(a0, 0x48);
    } else {
        call_vt(a0, 0x298);
        for (a0 = *(u8 **)(a0 + 0x4); a0 != 0; a0 = *(u8 **)(a0 + 0x8)) {
            call_vt(a0, 0x38);
        }
    }
}
