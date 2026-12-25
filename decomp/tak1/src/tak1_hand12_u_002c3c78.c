#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 prev; s32 next; s32 item; } Link;
typedef struct { s32 head; s32 tail; u8 owns_links; u8 pad0009[3]; s32 count; } List;

#define LINK(address) ((Link *)PS2_PTR(address))

typedef struct {
    u8 pad0000[0x114];
    List lists_114[5];  /* 0x114-0x163 */
    u8 pad0164[0x10];
    List active;        /* 0x174 */
    List items;         /* 0x184: also owns what its links point to */
} Manager;

extern void av1_fn_002c40f0(void *self);
extern void av1_fn_0021d098(void *memory);
extern void av1_fn_0021d2b8(void *memory);

static __inline__ Link *list_pop(List *list) {
    Link *link = LINK(list->head);
    list->head = link->next;
    if (list->tail == PS2_ADDR(link)) list->tail = link->prev;
    else LINK(link->next)->prev = link->prev;
    return link;
}

static __inline__ void list_clear(List *list) {
    while (list->head) {
        Link *link = list_pop(list);
        if (list->owns_links) {
            av1_fn_0021d2b8(link);
        } else {
            link->prev = 0;
            link->next = 0;
        }
        list->count--;
    }
}

static __inline__ void item_list_clear(List *list) {
    while (list->head) {
        Link *link = list_pop(list);
        if (list->owns_links) {
            if (link) {
                if (link->item) av1_fn_0021d098(PS2_PTR(link->item));
                av1_fn_0021d2b8(link);
            }
        } else {
            link->prev = 0;
            link->next = 0;
        }
        list->count--;
    }
}

static __inline__ void list_destroy(List *list) { if (list->owns_links) list_clear(list); }
static __inline__ void item_list_destroy(List *list) { if (list->owns_links) item_list_clear(list); }

/* Destructor: resets the manager, empties its lists in reverse order of declaration, and frees it if flag 1 is set. */
void func_002C3C78(Manager *self, s32 flags) {
    av1_fn_002c40f0(self);
    list_clear(&self->active);
    item_list_destroy(&self->items);
    list_destroy(&self->active);
    list_destroy(&self->lists_114[4]);
    list_destroy(&self->lists_114[3]);
    list_destroy(&self->lists_114[2]);
    list_destroy(&self->lists_114[1]);
    list_destroy(&self->lists_114[0]);
    if (flags & 1) av1_fn_0021d2b8(self);
}
