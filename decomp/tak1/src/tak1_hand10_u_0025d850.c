#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define DELETE_WHOLE 3
#define DELETE_SELF 1

extern void av1_fn_0021d2b8(void *memory);

/* A linked list whose items hold their own links; it can own its items. */
typedef struct {
    s32 head;
    s32 tail;
    u8 owns_items;
    s32 count;
} List;

typedef struct {
    s16 this_offset;
    s16 pad;
    s32 function;
} VirtualSlot;

typedef struct {
    s32 vtable;
    u8 pad_004[0x3cc];
    s32 prev;
    s32 next;
} Cloth;

typedef struct {
    s32 walker;
    f32 full_speed;
    f32 strength;
    s32 prev;
    s32 next;
} WalkerPush;

typedef struct {
    s32 position;
    s32 velocity;
    f32 full_speed;
    f32 strength;
    s32 prev;
    s32 next;
} PointPush;

typedef struct {
    s32 unknown_00;
    List cloths;
    List walkers;
    List points;
} ClothWorld;

static __inline__ void cloth_delete(Cloth *cloth) {
    if (cloth) {
        const VirtualSlot *slot = (const VirtualSlot *)PS2_PTR(cloth->vtable + 8);
        PS2_CALLFN(void, (s32, s32), slot->function)(PS2_ADDR(cloth) + slot->this_offset, DELETE_WHOLE);
    }
}

#define DEFINE_LIST(Item, prefix, delete_item)                                            \
    static __inline__ void prefix##_unlink(List *list, Item *item) {                      \
        if (list->head == PS2_ADDR(item)) list->head = item->next;                        \
        else ((Item *)PS2_PTR(item->prev))->next = item->next;                            \
        if (list->tail == PS2_ADDR(item)) list->tail = item->prev;                        \
        else ((Item *)PS2_PTR(item->next))->prev = item->prev;                            \
        item->prev = 0;                                                                   \
        item->next = 0;                                                                   \
        list->count--;                                                                    \
    }                                                                                     \
    static __inline__ void prefix##_remove_head(List *list) {                             \
        Item *item = (Item *)PS2_PTR(list->head);                                         \
        list->head = item->next;                                                          \
        if (list->tail == PS2_ADDR(item)) list->tail = item->prev;                        \
        else ((Item *)PS2_PTR(item->next))->prev = item->prev;                            \
        if (list->owns_items) {                                                           \
            delete_item(item);                                                            \
        } else {                                                                          \
            item->prev = 0;                                                               \
            item->next = 0;                                                               \
        }                                                                                 \
        list->count--;                                                                    \
    }                                                                                     \
    static __inline__ void prefix##_destroy(List *list) {                                 \
        if (list->owns_items) {                                                           \
            while (list->head) prefix##_remove_head(list);                                \
        }                                                                                 \
    }

DEFINE_LIST(Cloth, cloths, cloth_delete)
DEFINE_LIST(WalkerPush, walkers, av1_fn_0021d2b8)
DEFINE_LIST(PointPush, points, av1_fn_0021d2b8)

/* Destroys the cloth world: frees everything that pushes cloth, then the cloths, then the lists. */
void func_0025D850(ClothWorld *world, s32 flags) {
    WalkerPush *walker;
    PointPush *point;
    Cloth *cloth;
    s32 next;

    for (walker = (WalkerPush *)PS2_PTR(world->walkers.head); walker;) {
        WalkerPush *after = (WalkerPush *)PS2_PTR(walker->next);
        walkers_unlink(&world->walkers, walker);
        av1_fn_0021d2b8(walker);
        walker = after;
    }
    for (point = (PointPush *)PS2_PTR(world->points.head); point;) {
        PointPush *after = (PointPush *)PS2_PTR(point->next);
        points_unlink(&world->points, point);
        av1_fn_0021d2b8(point);
        point = after;
    }
    for (next = world->cloths.head; next;) {
        cloth = (Cloth *)PS2_PTR(next);
        next = cloth->next;
        cloths_unlink(&world->cloths, cloth);
        cloth_delete(cloth);
    }
    points_destroy(&world->points);
    walkers_destroy(&world->walkers);
    cloths_destroy(&world->cloths);
    if (flags & DELETE_SELF) av1_fn_0021d2b8(world);
}
