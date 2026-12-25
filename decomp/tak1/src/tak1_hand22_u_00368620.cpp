#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042a8fc; /* the registry object */
}

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define U8_AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define SLOTS 1

/* Calls a virtual function: each table entry holds a this-adjustment and an address. */
#define VCALL0(ret, obj, slot) \
    PS2_CALLFN(ret, (s32), S32_AT(S32_AT(obj, 0), (slot) + 4))((obj) + *(s16 *)PS2_PTR(S32_AT(obj, 0) + (slot)))
#define VCALL1(ret, obj, slot, arg) \
    PS2_CALLFN(ret, (s32, s32), S32_AT(S32_AT(obj, 0), (slot) + 4))((obj) + *(s16 *)PS2_PTR(S32_AT(obj, 0) + (slot)), arg)

static __inline__ bool has_started(s32 slot, s32 job) { return U8_AT(slot, job) != 0; }
static __inline__ bool was_asked(s32 slot, s32 job) { return U8_AT(slot, job + 1) == 1; }
/* A job is pending when it has been requested and has not started. */
static __inline__ bool is_pending(s32 slot, s32 job) { return !has_started(slot, job) && was_asked(slot, job); }

/* Locks the registry, and tells whether any slot has a pending job. */
extern "C" s32 func_00368620(void) {
    s32 i;
    bool busy = false;

    VCALL0(void, av1_g_0042a8fc, 0x10);
    for (i = 0; i < SLOTS; i++) {
        s32 slot = VCALL1(s32, av1_g_0042a8fc, 0x28, i);
        if (slot != 0) {
            busy = (is_pending(slot, 0xc) || is_pending(slot, 0x1a)) ? true : busy;
        }
    }
    VCALL0(void, av1_g_0042a8fc, 0x18);
    return busy;
}
