#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00405098[];
extern void av1_fn_00342e58(void *self, s32 flags);
extern void av1_fn_00343ab0(void *self, s32 flags);
extern void av1_fn_00338b38(void *self, s32 flags);
extern void av1_fn_003350d0(void *self, s32 flags);
extern void av1_fn_003367d0(void *self, s32 flags);

/* Flags of a destructor call: 2 destroys a member, 0 an array element. */
#define DTOR_ELEMENT 0
#define DTOR_MEMBER 2

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} VEntry;

/* Object with a virtual destructor (vtable slot 1). */
typedef struct {
    u8 pad000[0x1a0];
    s32 vtable; /* 0x1a0 */
    u8 pad1a4[0x5c];
} Widget;

typedef struct {
    u8 base[0x1b0];
    u8 view[0x4040];   /* 0x01b0 */
    Widget icon_a;     /* 0x41f0 */
    Widget icon_b;     /* 0x43f0 */
    u8 text[0x4d0];    /* 0x45f0 */
    Widget icon_c;     /* 0x4ac0 */
    Widget icon_d;     /* 0x4cc0 */
    Widget slots[6];   /* 0x4ec0 */
    Widget items[8];   /* 0x5ac0 */
    u8 pad6ac0[0x10];
    u8 cursor[0x200];  /* 0x6ad0 */
} Screen;

#define VTABLE(o) ((VEntry *)PS2_PTR((o)->vtable))
#define DESTROY(o, flags) \
    PS2_CALLFN(void, (void *, s32), VTABLE(o)[1].fn)((u8 *)(o) + VTABLE(o)[1].delta, flags)

/* Destroys the elements of an array, last one first. */
#define DESTROY_ARRAY(array, n) \
    if ((array) != 0) { \
        Widget *w = (array) + (n); \
        while ((array) != w) { \
            w--; \
            DESTROY(w, DTOR_ELEMENT); \
        } \
    }

/* Screen destructor: destroys the members in reverse order, then the base class. */
void func_00126988(Screen *self, s32 flags) {
    *(s32 *)PS2_PTR(PS2_ADDR(self) + 0x1a0) = PS2_ADDR(av1_g_00405098);
    av1_fn_00342e58(self->cursor, DTOR_MEMBER);
    DESTROY_ARRAY(self->items, 8)
    DESTROY_ARRAY(self->slots, 6)
    av1_fn_00343ab0(&self->icon_d, DTOR_MEMBER);
    av1_fn_00343ab0(&self->icon_c, DTOR_MEMBER);
    av1_fn_00338b38(self->text, DTOR_MEMBER);
    av1_fn_00343ab0(&self->icon_b, DTOR_MEMBER);
    av1_fn_00343ab0(&self->icon_a, DTOR_MEMBER);
    av1_fn_003350d0(self->view, DTOR_MEMBER);
    av1_fn_003367d0(self, flags);
}
