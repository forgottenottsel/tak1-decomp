#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct { u8 pad00[0x10]; Method receive; } NodeVtable;
typedef struct { u8 pad00[0x18]; s32 vtable; } Node;
typedef struct { f32 m[3][3]; } Matrix3;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0xc8]; s32 owner; } Script;
typedef struct { s32 position; } Marker;
typedef struct {
    s32 type;            /* 0x000 */
    u8 pad004[0x3c];
    ps2_u128 position;   /* 0x040 */
    Matrix3 rotation;    /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity;   /* 0x080 */
    u8 pad090[0x170];
    Node node;           /* 0x200 */
    u8 pad21c[0x4c];
    s32 kind;            /* 0x268 */
    u8 pad26c[0x3e4];
    s32 holder;          /* 0x650 */
    u8 pad654[0x34];
    u8 is_free;          /* 0x688 */
} Object;
typedef struct { s32 id; s32 mask; } TypeRecord;

extern u8 av1_g_0042c980[8];         /* type record of the carried things */
extern const char av1_g_00424090[];
extern void av1_fn_00177ea8(const void *script, s32 index, const ps2_u128 *from, s32 *column, s32 *row, ps2_u128 *slot, s32);
extern void av1_fn_0018ee88(s32 item, s32 on);
extern s32 av1_fn_002be098(const void *script, s32 index);
extern void av1_fn_002be390(const void *script, s32 index, const char *name, s32 value);
extern void av1_fn_002eff90(s32 item);
extern s32 av1_fn_003821d0(char *out, const char *format, ...);

#define ITEM ((const TypeRecord *)(const void *)av1_g_0042c980)
#define KIND_EGG 0xa3
#define MESSAGE_HELD 0x2000d

static __inline__ s32 is_type(const Object *object, const TypeRecord *type) { return (object->type & type->mask) == type->id; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vector_at(const Vec3 *at) { return vector(at->x, at->y, at->z); }
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0],
                  x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1],
                  x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2]);
}
static __inline__ void item_send(Object *item, s32 message, s32 data, s32 from) {
    s32 node = PS2_ADDR(&item->node);
    const NodeVtable *v = (const NodeVtable *)PS2_PTR(item->node.vtable);
    PS2_CALLFN(void, (s32, s32, s32, s32), v->receive.call)(node + v->receive.adjust, message, data, from);
}

/* Script command: puts an item into the free slot of the owner that is nearest to a marker, and names the slot after it. */
void func_001782B8(const Script *script, s32 index) {
    char name[16];
    ps2_u128 from;
    s32 column, row;
    ps2_u128 slot;
    s32 holder = script->owner;
    const Object *owner = (const Object *)PS2_PTR(holder);
    const Marker *marker = (const Marker *)PS2_PTR(av1_fn_002be098(script, index));
    s32 address = av1_fn_002be098(script, index);
    Object *item = (Object *)PS2_PTR(address);

    if (item == 0 || !is_type(item, ITEM) || item->kind != KIND_EGG) return;
    from = vector_at((const Vec3 *)PS2_PTR(marker->position));
    av1_fn_00177ea8(script, index, &from, &column, &row, &slot, 0);
    item->position = add(owner->position, rotate(&owner->rotation, slot));
    item->velocity = vector(0.0f, 0.0f, 0.0f);
    av1_fn_0018ee88(address, 1);
    item->is_free = 0;
    item_send(item, MESSAGE_HELD, 0, holder);
    av1_fn_002eff90(address);
    item->holder = holder;
    av1_fn_003821d0(name, av1_g_00424090, column, row);
    av1_fn_002be390(script, index, name, address);
}
