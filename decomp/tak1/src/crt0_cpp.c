#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) First Avalanche C++ Translation Unit (0x00100108..0x00100340).
 * Compiled with SN Systems ProDG ee-gcc 2.95.3-136 (-O0 -G0 -mno-split-addresses -fno-common).
 */

typedef struct Av1Crt0VtableChild {
    u8 pad0[0x1a0];
    const u8 *vptr;
} Av1Crt0VtableChild;

typedef struct Av1Crt0Obj {
    u8 pad0[0x08];
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u8 pad14[0x0c];
    u32 field_20;
    f32 field_24;
    Av1Crt0VtableChild *child_28;
    Av1Crt0VtableChild *child_2c;
    u8 pad30[0x34];
    u32 field_64;
    u8 pad68[0x104];
    u32 field_16c;
    u8 pad170[0x0c];
    u32 field_17c;
    u32 field_180;
    u32 field_184;
} Av1Crt0Obj;

typedef void (*Av1DeletingDtorFn)(void *self, s32 flags);

extern void av1_sub_00105068(void *self);
extern void av1_sub_001050a0(void *self, s32 flags);
extern void av1_sub_00100340(void *self, s32 mode);
extern void av1_sub_00100bc8(void *self);
extern void av1_operator_delete_0021d2b8(void *ptr);

/* 0x00100108 (144 bytes): First Avalanche C++ object constructor (-O0). */
void *av1_crt0_obj_ctor_00100108(register Av1Crt0Obj *self) {
    av1_sub_00105068(self);
    self->field_20 = 0U;
    self->child_28 = NULL;
    self->child_2c = NULL;
    self->field_16c = 0U;
    self->field_64 = 0U;
    self->field_16c = 0U;
    self->field_24 = 1.0f;
    self->field_08 = 0U;
    self->field_0c = 0U;
    self->field_10 = 0U;
    av1_sub_00100340(self, 0);
    return self;
}

/* 0x00100240 (256 bytes): Releases owned child objects at +0x28 and +0x2c (-O0). */
void av1_crt0_obj_cleanup_00100240(register Av1Crt0Obj *self) {
#if defined(__mips__)
    register const u8 *vt1 __asm__("$16");
    register const u8 *vt2 __asm__("$18");
#else
    register const u8 *vt1;
    register const u8 *vt2;
#endif

    av1_sub_00100340(self, 0);
    av1_sub_00100bc8(self);
    if (self->child_28 != NULL) {
        if (self->child_28 != NULL) {
            vt1 = self->child_28->vptr + 8;
#if defined(__mips__)
            (*(const Av1DeletingDtorFn *)(vt1 + 4))((u8 *)self->child_28 + *(const s16 *)(vt1 + 0), 3);
#else
            {
                s16 off;
                Av1DeletingDtorFn fn;
                memcpy(&off, vt1 + 0, sizeof(off));
                memcpy(&fn, vt1 + 4, sizeof(fn));
                fn((u8 *)self->child_28 + off, 3);
            }
#endif
        } else {
        }
        self->child_28 = NULL;
    }
    if (self->child_2c != NULL) {
        if (self->child_2c != NULL) {
            vt2 = self->child_2c->vptr + 8;
#if defined(__mips__)
            (*(const Av1DeletingDtorFn *)(vt2 + 4))((u8 *)self->child_2c + *(const s16 *)(vt2 + 0), 3);
#else
            {
                s16 off;
                Av1DeletingDtorFn fn;
                memcpy(&off, vt2 + 0, sizeof(off));
                memcpy(&fn, vt2 + 4, sizeof(fn));
                fn((u8 *)self->child_2c + off, 3);
            }
#endif
        } else {
        }
        self->child_2c = NULL;
    }
}

/* 0x00100198 (120 bytes): Deleting destructor for Av1Crt0Obj (-O0). */
void av1_crt0_obj_dtor_00100198(register Av1Crt0Obj *self, u32 delete_flags) {
    av1_crt0_obj_cleanup_00100240(self);
    av1_sub_001050a0(self, 2);
    if ((delete_flags & 1U) != 0U) {
        av1_operator_delete_0021d2b8(self);
        return;
    }
}

/* 0x00100210 (48 bytes): Clears 3-word vector/state block at +0x17c (-O0). */
void av1_crt0_obj_clear_17c_00100210(register Av1Crt0Obj *self) {
    self->field_17c = 0U;
    self->field_180 = 0U;
    self->field_184 = 0U;
}
