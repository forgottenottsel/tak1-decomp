#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_00380c84(s32 to, s32 from, s32 size);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

/* A growing array of pointers. */
typedef struct {
    s32 items;      /* 0x00 */
    s32 count;      /* 0x04 */
    s32 capacity;   /* 0x08 */
    s32 grow;       /* 0x0c */
    u8 clear;       /* 0x10: zero the new room when growing */
    u8 flag11;      /* 0x11 */
} PtrList;

typedef struct {
    s32 free;       /* 0x00: first free node */
    s32 step;       /* 0x04 */
    s32 blocks;     /* 0x08: PtrList * */
    u8 flag0c;      /* 0x0c */
} Pool;

/* A list linked through its nodes. */
typedef struct {
    s32 head;  /* 0x00 */
    s32 tail;  /* 0x04 */
    u8 owns;   /* 0x08 */
    s32 count; /* 0x0c */
} NodeList;

/* Two words that describe a loaded file: where it is and its size. */
typedef struct { s32 data; s32 size; } FileInfo;

/* The blobs that the replace weapons throw. */
typedef struct {
    u8 base[0x18];
    s32 vtable;      /* 0x18 */
    NodeList nodes;  /* 0x1c */
    Pool pool;       /* 0x2c */
    s32 effect;      /* 0x3c */
    u8 loaded;       /* 0x40 */
} BlobManager;

typedef struct { s32 pad00[2]; f32 f08; } Effect;

extern void *av1_fn_002c3630(void *self);
extern void av1_fn_002c3768(void *a0, void *a1, u32 a2);
extern void *av1_fn_002c4608(void *files, const char *name, s32 a2, s32 a3);
extern void av1_fn_0034a130(s32 a0, const char *name, s32 a2, s32 a3);
extern s32 av1_fn_0034b000(s32 a0, const char *name, const char *group);
extern void *av1_fn_00350020(s32 a0);
extern u8 av1_g_003ff5b0[];          /* virtual functions */
extern const char av1_g_003f3910[];  /* "replace\napalmblob.dbl" */
extern const char av1_g_003f3928[];  /* "replace\waterblob.dbl" */
extern const char av1_g_00422ef8[];  /* "Napalm" */
extern const char av1_g_00422f00[];  /* "napalm" */
extern u8 av1_g_004442a8[];
extern u8 av1_g_00444350[];          /* file system */
extern s32 av1_gp_00422dc8[2];       /* the napalm blob */
extern s32 av1_gp_00422dd0[2];       /* the water blob */
extern s32 av1_gp_00422dd8;
extern s32 av1_gp_00422ddc;
extern s32 av1_g_0042b988;

typedef struct { u8 bytes[4]; } Item;

/* Inserts an item, growing the array first when it is full. Returns 0 when there is no memory. */
static __inline__ u8 list_insert(PtrList *list, s32 index, const Item *item) {
    s32 slot;
    s32 after;
    if (list->count == list->capacity) {
        s32 old_size = list->count * 4;
        s32 new_size = (list->count + list->grow) * 4;
        s32 items = av1_fn_0021d208(new_size);
        if (items == 0) return 0;
        if (list->items != 0) {
            av1_fn_00380c84(items, list->items, old_size);
            if (list->items != 0) av1_fn_0021d2b8(PS2_PTR(list->items));
        }
        list->items = items;
        list->capacity += list->grow;
        if (list->clear) av1_fn_00380e38(PS2_PTR(items + old_size), 0, (u32)(new_size - old_size));
    }
    slot = list->items + index * 4;
    after = list->count - index;
    if (after != 0) av1_fn_00380d34(slot + 4, slot, after * 4);
    *(Item *)PS2_PTR(slot) = *item;
    list->count++;
    return 1;
}

static __inline__ u8 list_push(PtrList *list, const Item *item) { return list_insert(list, list->count, item); }

/* Gives the pool an empty block list with room for `capacity` entries. */
static __inline__ void pool_create_blocks(Pool *pool, s32 capacity, s32 grow) {
    PtrList *list = (PtrList *)PS2_PTR(av1_fn_0021d158(sizeof(PtrList)));
    list->items = av1_fn_0021d208(capacity * 4);
    list->capacity = capacity;
    list->count = 0;
    list->grow = grow;
    list->clear = 0;
    list->flag11 = 0;
    pool->blocks = PS2_ADDR(list);
}

/* Memory for 16 nodes of 0x200 bytes. */
static __inline__ s32 pool_alloc_block(void) { return av1_fn_0021d208(0x2000); }

/* Adds one block of 16 nodes to the pool and links them into its free list. */
static __inline__ void pool_add_block(Pool *pool) {
    s32 block = pool_alloc_block();
    if (block != 0 && list_push((PtrList *)PS2_PTR(pool->blocks), (const Item *)(const void *)&block)) {
        s32 node = block;
        s32 first, last;
        u32 i;
        for (i = 0; i < 0x10; i++) {
            if (i == 0) first = node;
            if (i == 0xf) last = node;
            *(s32 *)PS2_PTR(node) = node + 0x200;
            node += 0x200;
        }
        *(s32 *)PS2_PTR(last) = pool->free;
        pool->free = first;
    }
}

static __inline__ void nodes_construct(NodeList *nodes) {
    nodes->tail = 0;
    nodes->head = 0;
    nodes->owns = 0;
    nodes->count = 0;
}

static __inline__ void pool_construct(Pool *pool, s32 step) {
    pool->step = step;
    pool->free = 0;
    pool->flag0c = 0;
    if (pool->step == 0) pool_create_blocks(pool, 1, 0);
    else pool_create_blocks(pool, 8, 4);
    pool_add_block(pool);
}

/* First word of a loaded file; when it is 0 the file's own pointer has it. */
static __inline__ s32 file_start(const s32 *file) {
    s32 start = file[0];
    if (start == 0) start = *(s32 *)PS2_PTR(file[1]);
    return start;
}

/* Constructor. */
s32 func_0014D9A8(BlobManager *self) {
    void *file;

    av1_fn_002c3630(self);
    self->vtable = PS2_ADDR(av1_g_003ff5b0);
    nodes_construct(&self->nodes);
    pool_construct(&self->pool, 0x10);
    av1_fn_002c3768(av1_g_004442a8, self, 0xa0000);
    self->loaded = 0;

    file = av1_fn_002c4608(av1_g_00444350, av1_g_003f3910, 0, 0);
    if (file != 0) {
        s32 start;
        *(FileInfo *)av1_gp_00422dc8 = *(FileInfo *)file;
        start = file_start(av1_gp_00422dc8);
        av1_gp_00422dd8 = start + 0x14;
        av1_gp_00422ddc = start + 4;
        self->loaded = 1;
    }

    file = av1_fn_002c4608(av1_g_00444350, av1_g_003f3928, 0, 0);
    if (file != 0) *(FileInfo *)av1_gp_00422dd0 = *(FileInfo *)file;

    av1_fn_0034a130(av1_g_0042b988, av1_g_00422ef8, 8, 3);
    self->effect = av1_fn_0034b000(av1_g_0042b988, av1_g_00422f00, av1_g_00422ef8);
    ((Effect *)av1_fn_00350020(self->effect))->f08 = 20.0f;
    return PS2_ADDR(self);
}
