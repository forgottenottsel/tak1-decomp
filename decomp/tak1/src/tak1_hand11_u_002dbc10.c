#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const s32 av1_g_0042ac64; /* flag: has a sphere */
extern const s32 av1_g_0042ac68; /* flag: has a box */
extern const u8 av1_g_00413590[]; /* error messages */
extern const u8 av1_g_004135c0[];
extern const u8 av1_g_004135f0[];
extern const u8 av1_g_00413620[];
extern const u8 av1_g_00413650[];
extern const u8 av1_g_00413680[];
extern const u8 av1_g_004136b0[];
extern const u8 av1_g_0042ab38[]; /* "%s!%d" */
extern const u8 av1_g_0042ab40[]; /* "%s#%d" */
extern const u8 av1_g_0042ab48[]; /* "%s@%d" */
extern const u8 av1_g_0042ab50[]; /* "%s&%d" */
extern const u8 av1_g_0042ab58[]; /* "%s@0" */
extern const u8 av1_g_0042ab60[]; /* "%s&0" */
extern s32 av1_fn_002c0900(void *, void *, const void *);
extern void av1_fn_002d8620(const void *);
extern s32 av1_fn_002df6e8(void *, const void *);
extern s32 av1_fn_00381438(const void *);
extern s32 av1_fn_003821d0(void *, const void *, ...);
extern s32 av1_fn_00385390(const void *, const void *, u32);

typedef struct {
    s16 adjust;
    s16 pad;
    s32 code;
} Method;

typedef struct {
    u8 pad_00[0x10];
    Method fail;        /* 0x10 */
    Method allocate;    /* 0x18 */
    Method add_joint;   /* 0x20 */
    Method finish;      /* 0x28 */
} RigTable;

typedef struct {
    u8 pad_00[0xb0];
    s8 name[0x18];     /* 0xb0 */
    u8 group;           /* 0xc8 */
} NodeInfo;

typedef struct {
    u8 pad_00[0xd8];
    s32 info;           /* 0xd8: NodeInfo */
    u8 pad_dc[4];
} Node;

typedef struct {
    u16 count;
    u8 pad_02[0xa];
    s32 nodes;          /* 0x0c: Node[count] */
} NodeSet;

typedef struct {
    u8 pad_00[0xc];
    s32 set;            /* 0x0c: NodeSet */
    u8 tail[1];         /* 0x10 */
} Model;

typedef struct {
    s32 node;
    u8 pad_04[0x3c];
} Joint;

typedef struct {
    u8 pad_00[4];
    s32 flags;          /* 0x04 */
    s32 shape;          /* 0x08: Node */
    u8 pad_0c[0x84];
} Volume;

typedef struct {
    u8 pad_00[4];
    s32 name;           /* 0x04 */
    u8 pad_08[4];
    s32 joints;         /* 0x0c: Joint[count] */
    u8 pad_10[0x30];
    s32 vtable;         /* 0x40 */
    u8 pad_44[0x10];
    s32 volumes;        /* 0x54: Volume[count] */
    u8 pad_58[0x144];
    u8 dirty;           /* 0x19c */
} Rig;

#define TABLE(self) ((const RigTable *)PS2_PTR((self)->vtable))
#define VOLUMES(self) ((Volume *)PS2_PTR((self)->volumes))
#define JOINTS(self) ((const Joint *)PS2_PTR((self)->joints))
#define INFO(node) ((const NodeInfo *)PS2_PTR((node)->info))
#define THIS(self, method) ((u8 *)(self) + TABLE(self)->method.adjust)

static __inline__ s32 rig_fail(Rig *self) {
    return PS2_CALLFN(s32, (void *), TABLE(self)->fail.code)(THIS(self, fail));
}

static __inline__ s32 rig_allocate(Rig *self, s32 count) {
    return PS2_CALLFN(s32, (void *, s32), TABLE(self)->allocate.code)(THIS(self, allocate), count);
}

static __inline__ s32 rig_add_joint(Rig *self, s32 index, const Node *node) {
    return PS2_CALLFN(s32, (void *, s32, const void *), TABLE(self)->add_joint.code)(THIS(self, add_joint), index, node);
}

static __inline__ s32 rig_finish(Rig *self, const Model *model, const u8 *tail) {
    return PS2_CALLFN(s32, (void *, const void *, const void *), TABLE(self)->finish.code)(THIS(self, finish), model, tail);
}

/* Builds a rig from the parts of a model whose names start with `name`: joints ("name!1"), boxes ("name#1") and
 * spheres ("name@1", "name&1"). Reports the parts that do not fit together. */
s32 func_002DBC10(Rig *self, const Model *model, const u8 *name) {
    u8 part[0x20];
    u8 message[0x100];
    s32 node;
    const NodeSet *set;
    s32 count;
    s32 length;
    s32 i;
    u8 group;

    if (!av1_fn_002df6e8(self, name)) {
        return rig_fail(self);
    }
    set = (const NodeSet *)PS2_PTR(model->set);
    node = set->nodes;
    count = 1;
    length = av1_fn_00381438(name);
    for (i = 0; i < set->count; i++) {
        if (av1_fn_00385390(INFO((const Node *)PS2_PTR(node))->name, name, (u32)length) == 0) {
            if (INFO((const Node *)PS2_PTR(node))->name[length] == '!') {
                count++;
            }
        }
        node += (s32)sizeof(Node);
    }
    if (!rig_allocate(self, count)) {
        return rig_fail(self);
    }

    for (i = 1; i < count; i++) {
        av1_fn_003821d0(part, av1_g_0042ab38, self->name, i);
        av1_fn_002c0900(PS2_PTR(PS2_ADDR(set)), &node, part);
        if (!rig_add_joint(self, i, (const Node *)PS2_PTR(node))) {
            return rig_fail(self);
        }
        av1_fn_003821d0(part, av1_g_0042ab40, self->name, i);
        if (av1_fn_002c0900(PS2_PTR(PS2_ADDR(set)), &VOLUMES(self)[i].shape, part)) {
            VOLUMES(self)[i].flags = av1_g_0042ac68;
        }
        av1_fn_003821d0(part, av1_g_0042ab48, self->name, i);
        if (av1_fn_002c0900(PS2_PTR(PS2_ADDR(set)), &node, part)) {
            if (VOLUMES(self)[i].shape != 0) {
                av1_fn_003821d0(message, av1_g_00413590, self->name, i);
                av1_fn_002d8620(message);
                av1_fn_003821d0(message, av1_g_004135c0, self->name, i, self->name, i);
                av1_fn_002d8620(message);
                return rig_fail(self);
            }
            VOLUMES(self)[i].shape = node;
            VOLUMES(self)[i].flags = av1_g_0042ac64;
        }
        av1_fn_003821d0(part, av1_g_0042ab50, self->name, i);
        if (av1_fn_002c0900(PS2_PTR(PS2_ADDR(set)), &node, part)) {
            if (VOLUMES(self)[i].shape != 0) {
                av1_fn_003821d0(message, av1_g_00413590, self->name, i);
                av1_fn_002d8620(message);
                if (VOLUMES(self)[i].flags == av1_g_0042ac68) {
                    av1_fn_003821d0(message, av1_g_004135f0, self->name, i, self->name, i);
                } else {
                    av1_fn_003821d0(message, av1_g_00413620, self->name, i, self->name, i);
                }
                av1_fn_002d8620(message);
                return rig_fail(self);
            }
            VOLUMES(self)[i].shape = node;
            VOLUMES(self)[i].flags = av1_g_0042ac64 | av1_g_0042ac68;
        }
    }

    av1_fn_003821d0(part, av1_g_0042ab58, self->name);
    if (av1_fn_002c0900(PS2_PTR(PS2_ADDR(set)), &VOLUMES(self)[0].shape, part)) {
        VOLUMES(self)[0].flags = av1_g_0042ac64;
    }
    av1_fn_003821d0(part, av1_g_0042ab60, self->name);
    if (av1_fn_002c0900(PS2_PTR(PS2_ADDR(set)), &node, part)) {
        if (VOLUMES(self)[0].shape != 0) {
            av1_fn_003821d0(message, av1_g_00413650, self->name);
            av1_fn_002d8620(message);
            av1_fn_003821d0(message, av1_g_00413680, self->name, self->name);
            av1_fn_002d8620(message);
            return rig_fail(self);
        }
        VOLUMES(self)[0].shape = node;
        VOLUMES(self)[0].flags = av1_g_0042ac64 | av1_g_0042ac68;
    }

    group = INFO((const Node *)PS2_PTR(JOINTS(self)[1].node))->group;
    for (i = 2; i < count; i++) {
        const NodeInfo *info = INFO((const Node *)PS2_PTR(JOINTS(self)[i].node));
        if (info->group != group) {
            av1_fn_003821d0(message, av1_g_004136b0, self->name, i, info->group, group);
            av1_fn_002d8620(message);
            return rig_fail(self);
        }
    }
    if (!rig_finish(self, model, model->tail)) {
        return rig_fail(self);
    }
    self->dirty = 0;
    return 1;
}
