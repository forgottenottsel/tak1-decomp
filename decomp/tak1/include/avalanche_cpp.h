#ifndef OPENTAK_AVALANCHE_CPP_H
#define OPENTAK_AVALANCHE_CPP_H

/* Clean-room Avalanche Engine C++ base/vtable helpers for PS2 ee-gcc 2.95.3 cc1plus
 * (-x c++ -fno-exceptions -fno-rtti) and host C++ (-Wall -Wextra -Werror).
 *
 * PS2 ee-gcc 2.95.3 (non-thunk MIPS ABI) object & vtable layout notes:
 *   - If a class defines a 4-byte field before its first virtual method (with no
 *     polymorphic base), cc1plus places the vptr at +0x04 (`AvVObj4` pattern).
 *   - Vtable entries are 8 bytes wide: { s16 delta; s16 index; void *pfn; }
 *     starting at vtable offset +0x08 for virtual slot 0:
 *       slot 0 -> lh +0x08, lw +0x0c
 *       slot 1 -> lh +0x10, lw +0x14
 *       slot 2 -> lh +0x18, lw +0x1c
 */

#include "ps2_types.h"

/* Pointer-to-member / delegate struct passed by value (64-bit EE ABI). */
typedef struct AvDelegate {
    s16 delta;
    u16 active;
    void (*fn)(void *self, void *arg);
} AvDelegate;

#ifdef __cplusplus

struct AvVObj0 {
    virtual void AvSlot0(void);
    virtual void AvSlot1(void);
    virtual void AvSlot2(void);
};

struct AvVObj4 {
    u32 av_field_00;
    virtual void AvSlot0(void);
    virtual void AvSlot1(void);
    virtual void AvSlot2(void);
};

struct AvVObj4ArgPtr {
    u32 av_field_00;
    virtual void AvSlot0(void *arg);
    virtual void AvSlot1(void *arg);
    virtual void AvSlot2(void *arg);
};

#define AV_VPTR_OFFSET_4(type_name) \
    struct type_name {              \
        u32 av_field_00;

#define AV_VSLOT_PAD4(pfx)              \
    virtual void _av_vp_##pfx##_0(void); \
    virtual void _av_vp_##pfx##_1(void); \
    virtual void _av_vp_##pfx##_2(void); \
    virtual void _av_vp_##pfx##_3(void)

#define AV_VSLOT_PAD8(pfx) \
    AV_VSLOT_PAD4(pfx##a); \
    AV_VSLOT_PAD4(pfx##b)

#define AV_VSLOT_PAD32(pfx) \
    AV_VSLOT_PAD8(pfx##0);  \
    AV_VSLOT_PAD8(pfx##1);  \
    AV_VSLOT_PAD8(pfx##2);  \
    AV_VSLOT_PAD8(pfx##3)

#endif /* __cplusplus */

#endif /* OPENTAK_AVALANCHE_CPP_H */
