#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c800;
extern s32 av1_g_0042c804;
extern s32 av1_g_0042ad48;

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct Link { u8 pad00[0x20]; s32 to; s32 from; u8 pad28[0xc]; s32 next; } Link;
typedef struct { u8 pad00[0x20]; s32 from; s32 to; s32 links; } Path;
typedef struct { s32 pad00; s32 count; s32 capacity; s32 items; } List;
typedef struct { u8 pad000[0x630]; List path; u8 pad640[0x78]; s32 state; } Actor;

/* Starts the actor on a path from the given object, listing the path's points in walking order. */
void func_003246A0(Actor *self, s32 *other, Path *path) {
    List *list;
    if ((other[0] & av1_g_0042c804) != av1_g_0042c800) {
        if (self->state == 2) return;
        self->state = 0;
    } else {
        s32 vt = other[12];
        s32 flags = PS2_CALLFN(s32, (s32, s32), S32_AT(vt, 0xec))(PS2_ADDR(other) + *(s16 *)PS2_PTR(vt + 0xe8), PS2_ADDR(self));
        if (flags & av1_g_0042ad48) return;
        self->state = 0;
    }
    list = &self->path;
    if (path != 0) {
        Link *link;
        if (PS2_ADDR(self) == path->from) {
            for (link = (Link *)PS2_PTR(path->links); link != 0; link = (Link *)PS2_PTR(link->next)) {
                s32 n = list->count;
                if (n >= list->capacity) return;
                ((s32 *)PS2_PTR(list->items))[n] = link->from;
                list->count = n + 1;
            }
        } else if (PS2_ADDR(self) == path->to) {
            for (link = (Link *)PS2_PTR(path->links); link != 0; link = (Link *)PS2_PTR(link->next)) {
                s32 n = list->count;
                if (n >= list->capacity) return;
                ((s32 *)PS2_PTR(list->items))[n] = link->to;
                list->count = n + 1;
            }
        }
    }
}
