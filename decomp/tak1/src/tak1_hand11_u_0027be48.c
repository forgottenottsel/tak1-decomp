#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32 block);
extern void av1_fn_0021d348(s32 object);
extern void av1_fn_002812d0(s32 self, s32 flags);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);
extern u8 av1_g_00404108[]; /* virtual table */

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* A growing array of pointers. */
typedef struct {
    s32 items;      /* 0x00 */
    s32 count;      /* 0x04 */
    s32 capacity;   /* 0x08 */
    s32 grow;       /* 0x0c */
    u8 clear;       /* 0x10: zero the room freed by a removal */
    u8 flag11;      /* 0x11 */
} PtrList;

/* Address of an entry; a negative index means the last one. 0 when out of range. */
static __inline__ s32 list_at(const PtrList *list, s32 index) {
    if (index < 0) index = list->count - 1;
    else if (index >= list->count) return 0;
    return list->items + index * 4;
}

/* A list that may own the objects in it. */
typedef struct {
    s32 list; /* 0x00: PtrList * */
    s32 owns; /* 0x04 */
} ObjectList;

#define LIST(p) ((PtrList *)PS2_PTR(p))
#define OBJECTS(p) ((ObjectList *)PS2_PTR(p))

/* Destroys an object through the virtual table stored at offset vt of the object. */
#define DESTROY(object, vt) \
    PS2_CALLFN(void, (s32, s32), S32AT(S32AT(object, vt), 0xc))((object) + *(s16 *)PS2_PTR(S32AT(object, vt) + 8), 3)

static __inline__ void list_clear(PtrList *list) {
    if (list->clear && list->items != 0) av1_fn_00380e38(PS2_PTR(list->items), 0, (u32)(list->capacity * 4));
    list->count = 0;
}

static __inline__ void list_delete(s32 list) {
    if (list != 0) {
        if (LIST(list)->items != 0) av1_fn_0021d2b8(LIST(list)->items);
        av1_fn_0021d2b8(list);
    }
}

/* Destructor of an ObjectList template: deletes the objects when the list owns them, then the list. */
#define DEFINE_OBJECTS_DESTROY(name, delete_object) \
static __inline__ void name(ObjectList *objects) { \
    if (objects->owns) { \
        u32 count = (u32)LIST(objects->list)->count; \
        u32 i; \
        for (i = 0; i < count; i++) { \
            s32 object = S32AT(list_at(LIST(objects->list), (s32)i), 0); \
            if (object != 0) delete_object(object); \
        } \
    } \
    list_clear(LIST(objects->list)); \
    list_delete(objects->list); \
}

static __inline__ void delete_plain(s32 object) {
    S32AT(object, 0x14) = PS2_ADDR(av1_g_00404108);
    av1_fn_0021d2b8(object);
}
static __inline__ void delete_virtual28(s32 object) { DESTROY(object, 0x28); }
static __inline__ void delete_model(s32 object) { av1_fn_002812d0(object, 3); }
static __inline__ void delete_virtual00(s32 object) { DESTROY(object, 0); }

DEFINE_OBJECTS_DESTROY(plain_objects_destroy, delete_plain)
DEFINE_OBJECTS_DESTROY(virtual28_objects_destroy, delete_virtual28)
DEFINE_OBJECTS_DESTROY(model_objects_destroy, delete_model)
DEFINE_OBJECTS_DESTROY(virtual00_objects_destroy, delete_virtual00)

/* Destructor: deletes two single objects and four lists of objects, then the object itself when asked. */
void func_0027BE48(s32 self, s32 flags) {
    if (S32AT(self, 0x2ac) != 0) av1_fn_0021d348(S32AT(self, 0x2ac));
    if (S32AT(self, 0x2e4) != 0) av1_fn_0021d348(S32AT(self, 0x2e4));
    plain_objects_destroy(OBJECTS(self + 0x144));
    virtual28_objects_destroy(OBJECTS(self + 0xe0));
    model_objects_destroy(OBJECTS(self + 0x10));
    virtual00_objects_destroy(OBJECTS(self));
    if (flags & 1) av1_fn_0021d2b8(self);
}
