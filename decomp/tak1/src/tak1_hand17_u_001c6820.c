#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00146f58(void *part, void *place);
extern void *av1_fn_00151690(void *parts, s32 index);
extern void *av1_fn_001b94d0(void *player);
extern void av1_fn_001be1d8(void *player, const void *name, s32 a2, s32 a3);
extern void av1_fn_001c4750(void *bag, s32 item, s32 flags, s32 count);
extern void av1_fn_0020c258(void *block, void *heap);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *block);
extern void av1_fn_002273c0(void *camera, ps2_u128 position, f32 amount, f32 time, f32 far_edge, f32 near_edge, f32 speed);
extern void av1_fn_002880b0(const void *name, void *position, s32 a2, s32 a3);
extern void av1_fn_002a2f48(const void *name, void *position, f32 a2, f32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 a8, f32 a9,
                            s32 a10, s32 a11, s32 a12);
extern void av1_fn_00380c84(void *to, const void *from, s32 size);
extern void av1_fn_00380d34(void *to, const void *from, s32 size);
extern void av1_fn_00380e38(void *to, s32 value, s32 size);
extern u8 av1_g_003fc580[];    /* "Tak_Thunderstrike" */
extern u8 av1_g_00426018[];    /* "meleeWeaponHit" */
extern u8 av1_g_00426028[];    /* "thunder_strike" */
extern s32 av1_g_0042820c[1];  /* the camera */
extern s32 av1_g_0042861c;     /* the world */

#define NO_BLOCK 0xffffffffU

typedef struct {
    s16 this_offset;
    s16 unk2;
    s32 call;
} Method;

typedef struct {
    u8 unk0[8];
    Method destroy;
} BlockMethods;

/* A block of a heap; the places of its neighbours and its end count from the start of the heap's memory. */
typedef struct {
    s32 heap;
    u32 previous;
    u32 next;
    u32 end;
    s32 vtable;
    u8 unk14[12];
} Block;

typedef struct {
    s32 memory;
    s32 unk4;
    s32 unk8;
    u32 used;
    u32 last;
    u32 size;
    u8 unk18[0x14];
    s32 newest;
} Heap;

/* Holds a block and gives it back when done; the holders of one heap form a list. */
typedef struct {
    s32 block;
    s32 older;
    s32 newer;
    u32 end;
    u32 start;
} Holder;

typedef struct {
    s32 unk0;
    Heap heap;
} World;

/* A growing array of addresses. */
typedef struct {
    s32 items;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clears_unused;
} Array;

typedef struct OPENTAK_MAY_ALIAS { u8 bytes[4]; } Item;

typedef struct {
    s32 array;
    s32 owns_items;
} OwnedArray;

/* What a swing has found: the object, the place and direction, and the part of the object. */
typedef struct {
    s32 unk0;
    s32 object;
    s32 unk8[2];
    ps2_u128 position;
    ps2_u128 direction;
    s32 unk30[3];
    s32 part;
} Hit;

typedef struct {
    Method unused_00[2];
    Method hits_many;  /* 0x10 */
} WeaponMethods;

typedef struct {
    u8 unk0[0x60];
    s32 methods;
} Weapon;

typedef struct {
    Method unused_00[4];
    Method find_hit;   /* 0x20 */
    Method damage;     /* 0x28 */
    Method force;      /* 0x30 */
} WeaponPartMethods;

typedef struct {
    s32 weapon;
    u8 unk4[0x50];
    s32 methods;       /* 0x54 */
} WeaponPart;

typedef struct {
    Method unused_00[7];
    Method destroy;    /* 0x38 */
    Method unused_40[27];
    Method take_hit;   /* 0x118 */
} ObjectMethods;

typedef struct {
    u8 unk0[0x30];
    s32 methods;
    u8 unk34[0x4c];
    ps2_u128 turn;     /* 0x80 */
} Object;

typedef struct {
    Method unused_00[7];
    Method rumble;     /* 0x38 */
} PadMethods;

typedef struct {
    u8 unk0[0x70];
    s32 methods;
} Pad;

typedef struct { s32 unk0[2]; s32 count; } BagItem;

typedef struct {
    u8 unk0[0x310];
    s32 items;         /* 0x310 */
    u8 unk314[0x1c];
    s32 selected;      /* 0x330 */
} Bag;

typedef struct {
    u8 unk0[0x1b0];
    u8 strikes;
} Move;

typedef struct {
    u8 unk0[0x40];
    ps2_u128 position; /* 0x0040 */
    u8 unk50[0x2dc];
    s32 state_index;   /* 0x032c */
    u8 unk330[0x1ca4];
    s32 move;          /* 0x1fd4 */
    s32 unk1fd8[2];
    u8 thunder[0x1e68]; /* 0x1fe0 */
    s32 bag;           /* 0x3e48 */
} Player;

typedef struct {
    u8 unk0[0x40];
    u8 parts[0x214];   /* 0x040 */
    u8 swinging;       /* 0x254 */
    u8 armed;          /* 0x255 */
    u8 unk256[0x1a];
    u8 keeps_hits;     /* 0x270 */
    u8 unk271[3];
    OwnedArray hits;   /* 0x274: everything this swing has already hit */
    s32 player;        /* 0x27c */
} Melee;

enum { STATE_STRIKE = 9, ITEM_THUNDER = 6 };

#define HEAP(address) ((Heap *)PS2_PTR(address))
#define HOLDER(address) ((Holder *)PS2_PTR(address))
#define ARRAY(address) ((Array *)PS2_PTR(address))
#define PLAYER(address) ((Player *)PS2_PTR(address))
#define OBJECT(address) ((Object *)PS2_PTR(address))
#define BLOCK_AT(heap, place) ((Block *)PS2_PTR((heap)->memory + (place)))
#define WORLD ((World *)PS2_PTR(av1_g_0042861c))

/* Calls a method of an object; the arguments follow the object. */
#define CALL(ret, types, kind, object, name) PS2_CALLFN(ret, types, ((const kind *)PS2_PTR((object)->methods))->name.call)
#define THIS(kind, object, name) ((u8 *)(object) + ((const kind *)PS2_PTR((object)->methods))->name.this_offset)

static __inline__ void holder_clear(Holder *holder) {
    holder->block = 0;
    holder->older = 0;
    holder->newer = 0;
    holder->end = 0;
    holder->start = NO_BLOCK;
}

static __inline__ Block *heap_extend(Heap *heap, u32 size) {
    u32 start = heap->used;
    Block *block;
    if (start + size >= heap->size) return NULL;
    block = BLOCK_AT(heap, start);
    block->previous = heap->last;
    heap->last = heap->used;
    heap->used += size;
    block->next = heap->used;
    block->end = heap->used;
    return block;
}

static __inline__ void holder_take(Holder *holder, Heap *heap) {
    u32 start = heap->used;
    Block *block = heap_extend(heap, sizeof(Block));
    if (block) {
        av1_fn_0020c258(block, heap);
        holder->block = PS2_ADDR(block);
        holder->older = heap->newest;
        holder->newer = 0;
        holder->end = heap->used;
        holder->start = start;
        HOLDER(heap->newest)->newer = PS2_ADDR(holder);
        heap->newest = PS2_ADDR(holder);
    }
}

static __inline__ void block_destroy(Block *block) {
    const Method *destroy = &((const BlockMethods *)PS2_PTR(block->vtable))->destroy;
    PS2_CALLFN(void, (s32, s32), destroy->call)(PS2_ADDR(block) + destroy->this_offset, 2);
}

static __inline__ void heap_remove(Heap *heap, const Block *block) {
    if (block->end == heap->used) {
        heap->last = block->previous;
        if (heap->last == NO_BLOCK) {
            heap->used = 0;
        } else {
            Block *last = BLOCK_AT(heap, heap->last);
            heap->used = last->end;
            last->next = heap->used;
        }
    } else {
        BLOCK_AT(heap, block->next)->previous = block->previous;
        if (block->previous != NO_BLOCK) BLOCK_AT(heap, block->previous)->next = block->next;
    }
}

static __inline__ void holder_release(Holder *holder) {
    if (holder->block) {
        Heap *heap = HEAP(((Block *)PS2_PTR(holder->block))->heap);
        if (PS2_ADDR(holder) == heap->newest) heap->newest = holder->older;
        HOLDER(holder->older)->newer = holder->newer;
        if (holder->newer) HOLDER(holder->newer)->older = holder->older;
        block_destroy((Block *)PS2_PTR(holder->block));
        heap_remove(heap, (const Block *)PS2_PTR(holder->block));
        holder_clear(holder);
    }
}

/* Address of one item; a negative index means the last one. */
static __inline__ s32 *array_at(const Array *array, s32 index) {
    if (index >= 0) {
        if (index >= array->count) return NULL;
    } else {
        index = array->count - 1;
    }
    return (s32 *)PS2_PTR(array->items) + index;
}

/* Index of an item, -1 when it is not there. */
static __inline__ s32 owned_array_find(const OwnedArray *owned, s32 item) {
    u32 count;
    u32 i;
    if (!owned->array) return -1;
    count = ARRAY(owned->array)->count;
    for (i = 0; i < count; i++) {
        if (*array_at(ARRAY(owned->array), i) == item) return i;
    }
    return -1;
}

/* Inserts an item, growing the array first when it is full. Returns 0 when there is no memory. */
static __inline__ u8 array_insert(Array *array, s32 index, const Item *item) {
    Item *slot;
    s32 after;
    if (array->count == array->capacity) {
        s32 old_size = array->count * 4;
        s32 new_size = (array->count + array->grow) * 4;
        s32 items = av1_fn_0021d208(new_size);
        if (items == 0) return 0;
        if (array->items != 0) {
            av1_fn_00380c84(PS2_PTR(items), PS2_PTR(array->items), old_size);
            if (array->items != 0) av1_fn_0021d2b8(PS2_PTR(array->items));
        }
        array->items = items;
        array->capacity += array->grow;
        if (array->clears_unused) av1_fn_00380e38((u8 *)PS2_PTR(items) + old_size, 0, new_size - old_size);
    }
    slot = (Item *)PS2_PTR(array->items) + index;
    after = array->count - index;
    if (after != 0) av1_fn_00380d34(slot + 1, slot, after * 4);
    *slot = *item;
    array->count++;
    return 1;
}

static __inline__ u8 array_push(Array *array, const Item *item) { return array_insert(array, array->count, item); }

static __inline__ void array_clear(Array *array) {
    if (array->clears_unused && array->items) av1_fn_00380e38(PS2_PTR(array->items), 0, array->capacity * 4);
    array->count = 0;
}

static __inline__ void array_free(Array *array) {
    if (array->items) av1_fn_0021d2b8(PS2_PTR(array->items));
    array->count = 0;
    array->capacity = 0;
    array->items = 0;
}

static __inline__ void owned_array_empty(OwnedArray *owned) {
    if (owned->owns_items) {
        u32 count = ARRAY(owned->array)->count;
        u32 i;
        for (i = 0; i < count; i++) {
            Object *object = OBJECT(*array_at(ARRAY(owned->array), i));
            if (object) CALL(void, (void *, s32), ObjectMethods, object, destroy)(THIS(ObjectMethods, object, destroy), 3);
        }
    }
    array_clear(ARRAY(owned->array));
    array_free(ARRAY(owned->array));
}

static __inline__ void hit_clear(Hit *hit) { hit->object = 0; }

static __inline__ s32 weapon_hits_many(const WeaponPart *part) {
    Weapon *weapon = (Weapon *)PS2_PTR(part->weapon);
    return CALL(s32, (void *), WeaponMethods, weapon, hits_many)(THIS(WeaponMethods, weapon, hits_many));
}

static __inline__ f32 weapon_damage(WeaponPart *part) {
    return CALL(f32, (void *), WeaponPartMethods, part, damage)(THIS(WeaponPartMethods, part, damage));
}

static __inline__ f32 weapon_force(WeaponPart *part) {
    return CALL(f32, (void *), WeaponPartMethods, part, force)(THIS(WeaponPartMethods, part, force));
}

static __inline__ u8 is_thunder_strike(const Player *player) {
    if (player->move != PS2_ADDR(player->thunder)) return 0;
    return ((const Move *)PS2_PTR(player->move))->strikes;
}

/* Swings the weapon: finds what it touches and hits that once, with sparks, rumble and thunder where they belong. */
void func_001C6820(Melee *self) {
    WeaponPart *part = (WeaponPart *)av1_fn_00151690(self->parts, 1);
    if (part) {
        Hit hit;
        hit_clear(&hit);
        self->swinging = CALL(s32, (void *, void *, Hit *), WeaponPartMethods, part, find_hit)(
            THIS(WeaponPartMethods, part, find_hit), PS2_PTR(self->player), &hit);
        if (self->swinging) {
            if (self->armed == 1) {
                s32 answer = 0;
                if (hit.object && (weapon_hits_many(part) || owned_array_find(&self->hits, hit.object) == -1)) {
                    Holder holder;
                    s32 item;
                    f32 scale;
                    const Method *method;
                    Object *object;
                    holder_clear(&holder);
                    holder_take(&holder, &WORLD->heap);
                    item = hit.object;
                    array_push(ARRAY(self->hits.array), (const Item *)(const void *)&item);
                    if (!weapon_hits_many(part)) {
                        Pad *pad;
                        av1_fn_00146f58(part, &hit.position);
                        av1_fn_001be1d8(PS2_PTR(self->player), av1_g_00426018, 1, 0);
                        av1_fn_001be1d8(PS2_PTR(self->player), av1_g_00426018, 1, 1);
                        pad = (Pad *)PS2_PTR(*(s32 *)av1_fn_001b94d0(PS2_PTR(self->player)));
                        CALL(s32, (void *, s32, s32, s32), PadMethods, pad, rumble)(THIS(PadMethods, pad, rumble), 250, 456, 0);
                    }
                    scale = 1.0f;
                    if (PLAYER(self->player)->state_index == STATE_STRIKE && is_thunder_strike(PLAYER(self->player))) {
                        Bag *bag = (Bag *)PS2_PTR(PLAYER(self->player)->bag);
                        scale = 3.0f;
                        av1_fn_001c4750(bag, ITEM_THUNDER, 0, ((const BagItem *)PS2_PTR(bag->items))[bag->selected].count);
                        av1_fn_002a2f48(av1_g_003fc580, &hit.position, 0.0f, 1.0f, 0, 0, 0, 0, 1.0f, 1.0f, 0, -1, 0);
                        av1_fn_002880b0(av1_g_00426028, &PLAYER(self->player)->position, 0, 0);
                        av1_fn_002273c0(PS2_PTR(av1_g_0042820c[0]), hit.position, 0.5f, 0.25f, 20.0f, 5.0f, 15.0f);
                    }
                    object = OBJECT(hit.object);
                    method = &((const ObjectMethods *)PS2_PTR(object->methods))->take_hit;
                    if (PS2_CALLFN(s32, (void *, void *, void *, ps2_u128, ps2_u128, f32, f32, ps2_u128, s32 *, s32), method->call)(
                            (u8 *)object + method->this_offset, PS2_PTR(self->player), part, hit.position, hit.direction,
                            weapon_damage(part) * scale, weapon_force(part) * scale, OBJECT(hit.object)->turn, &answer, hit.part)) {
                        if (weapon_hits_many(part)) self->keeps_hits = 0;
                    }
                    holder_release(&holder);
                    holder_release(&holder);
                }
            } else {
                self->swinging = 0;
            }
        }
        if (!self->keeps_hits) owned_array_empty(&self->hits);
    } else {
        owned_array_empty(&self->hits);
    }
}
