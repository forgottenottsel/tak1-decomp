#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Scratch memory that hands out blocks from one end; blocks know their neighbours by offset. */
typedef struct {
    s32 base;     /* 0x00 */
    s32 pad04;
    s32 capacity; /* 0x08 */
    s32 next;     /* 0x0c: where the next block goes */
    u32 last;     /* 0x10: the newest block */
    s32 limit;    /* 0x14 */
    u8 pad18[0x14];
    s32 parent;   /* 0x2c */
} Pool_195738;

/* The list of things found touching an object; starts with the header of its pool block. */
typedef struct {
    s32 pool;       /* 0x00: 0 when it came from the heap */
    u32 prevBlock;  /* 0x04 */
    s32 nextBlock;  /* 0x08 */
    s32 end;        /* 0x0c */
    s32 vtable;     /* 0x10 */
    u8 pad14[0xc];
    s32 first;      /* 0x20 */
    u8 pad24[0xc];
} Contacts_195738;

typedef struct {
    u8 pad00[0x24];
    s32 other;  /* 0x24 */
    u8 pad28[0xc];
    s32 next;   /* 0x34 */
} Contact_195738;

typedef struct { s16 adjust; s16 index; s32 call; } Method_195738;

typedef struct {
    u8 pad00[4];
    Pool_195738 pool; /* 0x04 */
} Collider_195738;

extern s32 av1_g_0042861c;
extern u8 av1_g_00408d90[];
extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_00233d58(s32 collider, s32 contacts, s32 pool, s32 object);

#define NO_BLOCK_195738 0xffffffffU
#define METHOD_195738(vtable, offset) ((const Method_195738 *)PS2_PTR((vtable) + (offset)))
#define VTABLE_195738(object) (*(const s32 *)PS2_PTR((object) + 0x30))
#define BLOCK_195738(pool, offset) ((Contacts_195738 *)PS2_PTR((pool)->base + (offset)))

static __inline__ void pool_open_195738(Pool_195738 *pool) {
    const Pool_195738 *parent = (const Pool_195738 *)PS2_PTR(pool->parent);
    s32 capacity = pool->capacity;
    pool->next = parent->next;
    pool->last = parent->last;
    pool->limit = capacity;
}

static __inline__ Contacts_195738 *pool_take_195738(Pool_195738 *pool, s32 size) {
    Contacts_195738 *block;
    if (!((u32)(pool->next + size) < (u32)pool->limit)) return 0;
    block = BLOCK_195738(pool, pool->next);
    block->prevBlock = pool->last;
    pool->last = pool->next;
    pool->next = pool->next + size;
    block->nextBlock = pool->next;
    block->end = pool->next;
    return block;
}

static __inline__ void contacts_init_195738(Contacts_195738 *c, s32 pool) {
    c->pool = pool;
    c->first = 0;
    c->vtable = PS2_ADDR(av1_g_00408d90);
}

static __inline__ Contacts_195738 *contacts_new_195738(Pool_195738 *pool) {
    if (pool != 0) {
        Contacts_195738 *c = pool_take_195738(pool, sizeof(Contacts_195738));
        if (c != 0) contacts_init_195738(c, PS2_ADDR(pool));
        return c;
    } else {
        Contacts_195738 *c = (Contacts_195738 *)PS2_PTR(av1_fn_0021d158(sizeof(Contacts_195738)));
        contacts_init_195738(c, 0);
        return c;
    }
}

static __inline__ void contacts_destroy_195738(Contacts_195738 *c, s32 how) {
    const Method_195738 *m = METHOD_195738(c->vtable, 8);
    PS2_CALLFN(void, (s32, s32), m->call)(PS2_ADDR(c) + m->adjust, how);
}

static __inline__ void contacts_delete_195738(Contacts_195738 *c) {
    if (c->pool != 0) {
        Pool_195738 *pool;
        contacts_destroy_195738(c, 2);
        pool = (Pool_195738 *)PS2_PTR(c->pool);
        if (c->end == pool->next) {
            pool->last = c->prevBlock;
            if (pool->last == NO_BLOCK_195738) {
                pool->next = 0;
            } else {
                Contacts_195738 *prev = BLOCK_195738(pool, pool->last);
                pool->next = prev->end;
                prev->nextBlock = pool->next;
            }
        } else {
            BLOCK_195738(pool, c->nextBlock)->prevBlock = c->prevBlock;
            if (c->prevBlock != NO_BLOCK_195738) BLOCK_195738(pool, c->prevBlock)->nextBlock = c->nextBlock;
        }
    } else {
        contacts_destroy_195738(c, 3);
    }
}

/* Everything the collider finds touching the object, or 0. */
static __inline__ Contacts_195738 *find_contacts_195738(Collider_195738 *collider, s32 object) {
    Pool_195738 *pool = &collider->pool;
    Contacts_195738 *found;
    pool_open_195738(pool);
    found = contacts_new_195738(pool);
    if (found == 0) return 0;
    av1_fn_00233d58(PS2_ADDR(collider), PS2_ADDR(found), PS2_ADDR(pool), object);
    if (found->first == 0) {
        contacts_delete_195738(found);
        found = 0;
    }
    return found;
}

/* Runs one step of an object: its own update, then a touch callback for each contact, then the end of step. */
void func_00195738(s32 object, f32 seconds) {
    const Method_195738 *m;
    const Contacts_195738 *found;

    m = METHOD_195738(VTABLE_195738(object), 0xc8);
    PS2_CALLFN(void, (s32), m->call)(object + m->adjust);
    m = METHOD_195738(VTABLE_195738(object), 0xd0);
    PS2_CALLFN(void, (s32, f32), m->call)(object + m->adjust, seconds);

    found = find_contacts_195738((Collider_195738 *)PS2_PTR(av1_g_0042861c), object);
    if (found != 0) {
        const Contact_195738 *c;
        for (c = (const Contact_195738 *)PS2_PTR(found->first); c != 0; c = (const Contact_195738 *)PS2_PTR(c->next)) {
            const Method_195738 *touch = METHOD_195738(VTABLE_195738(object), 0xf8);
            PS2_CALLFN(s32, (s32, s32, const Contact_195738 *, s32), touch->call)(object + touch->adjust, c->other, c, 0);
        }
    }

    m = METHOD_195738(VTABLE_195738(object), 0xd8);
    PS2_CALLFN(void, (s32, f32), m->call)(object + m->adjust, seconds);
}
