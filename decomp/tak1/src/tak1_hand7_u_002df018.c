#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} VEntry;

typedef struct {
    u8 pad00[0x30];
    s32 vtable;   /* 0x30 */
    u8 pad34[0x74];
    s32 refs;     /* 0xa8 */
    u8 counted;   /* 0xac */
} Resource;

typedef struct {
    s32 head;     /* first node; its first word is the Resource * */
    s32 list;     /* container that owns the nodes; vtable in its first word */
} ResourceList;

#define S32AT(p) (*(s32 *)PS2_PTR(p))
#define VT(p) ((VEntry *)PS2_PTR(p))

static __inline__ s32 is_unused(Resource *r) {
    s32 unused = 0;
    if (r->counted) {
        unused = r->refs == 0;
    }
    return unused;
}

/* Empties the list and deletes the resources that nothing else refers to. */
void func_002DF018(ResourceList *self) {
    while (self->head != 0) {
        s32 list = self->list;
        s32 node = self->head;
        Resource *r = (Resource *)PS2_PTR(S32AT(node));
        PS2_CALLFN(void, (s32, s32), VT(S32AT(list))[2].fn)(list + VT(S32AT(list))[2].delta, node);
        if ((u8)is_unused(r) && r != 0) {
            PS2_CALLFN(void, (s32, s32), VT(r->vtable)[7].fn)(PS2_ADDR(r) + VT(r->vtable)[7].delta, 3);
        }
    }
}
