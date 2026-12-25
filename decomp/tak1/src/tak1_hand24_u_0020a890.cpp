#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

/* A set of flags. */
struct Mask {
    s32 bits;
    Mask() {}
    Mask(s32 b) { bits = b; }
    Mask(const Mask &other) : bits(other.bits) {}
    Mask operator|(const Mask &other) const {
        Mask result;
        result.bits = bits | other.bits;
        return result;
    }
    Mask operator~() const {
        Mask result;
        result.bits = ~bits;
        return result;
    }
};

/* A node in a tree of kinds. Its value holds its number in every group above it, the outermost group in the top bits, so
 * `(value & mask) == kind.value` tells whether something is of a kind or of any kind below it. */
struct Kind {
    u32 value;
    u32 mask;        /* the bits that tell this kind from the others */
    u32 child_mask;  /* the bits that number the kinds below it */
    s32 shift;       /* where those bits start */

    static u32 bits_for(s32 count) {
        u32 bits = 0;
        for (s32 rest = count; rest > 0; rest >>= 1) bits++;
        return bits;
    }
    static u32 ones(u32 count) {
        u32 result = 0;
        for (u32 i = 0; i < count; i++) result = (result << 1) | 1;
        return result;
    }

    /* The root: it has no group above it. */
    void set_root(s32 children) {
        u32 bits = bits_for(children);
        value = 0;
        mask = 0;
        shift = 32 - bits;
        child_mask = ones(bits) << shift;
    }
    /* A kind in the group at the given address, with a number that is unique in that group. */
    void set(s32 group, s32 number, s32 children) {
        const Kind *parent = (const Kind *)PS2_PTR(group);
        u32 bits = bits_for(children);
        value = parent->value | (number << parent->shift);
        mask = parent->mask | parent->child_mask;
        shift = parent->shift - bits;
        child_mask = ones(bits) << shift;
    }
};

struct Vector {
    ps2_u128 xyz;
    Vector() {}
};

static inline ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* A list of words that grows. */
struct List {
    s32 items;
    s32 count;
    s32 capacity;
    s32 step;
    u8 flag10;
    u8 flag11;
    enum { FIRST_SIZE = 8 };
    List() {
        items = PS2_ADDR(PS2_NEW s32[FIRST_SIZE]);
        count = 0;
        capacity = FIRST_SIZE;
        step = FIRST_SIZE;
        flag10 = 0;
        flag11 = 0;
    }
};

struct Range { f32 low, high; };
/* Something worn on a joint, and how it may swing. */
struct Attachment {
    s32 joint;        /* 0x00: its name */
    s32 model;        /* 0x04: its name */
    f32 offset[3];    /* 0x08 */
    f32 turn[3];      /* 0x14 */
    f32 scale[3];     /* 0x20 */
    f32 unknown2c[2];
    f32 unknown34[2];
    f32 unknown3c[2];
    Range swing[3];   /* 0x44 */
};
struct Limits {
    f32 low, high;
    s32 unknown8;
    void set(f32 a, f32 b, s32 c) { low = a; high = b; unknown8 = c; }
};
/* Two element types of which only the size is known; their constructors do nothing. */
struct Record30 { u8 data[0x30]; Record30() {} };
struct Record74 { u8 data[0x74]; Record74() {} };

extern "C" {
void av1_fn_00122808(void *self);
}
struct Actor {
    u8 data[0xe8];
    Actor() { av1_fn_00122808(this); }
    ~Actor() {}
};

/* Constructs the elements of an array in place. */
template <class T> static inline void construct_all(T *item, s32 count) {
    for (s32 left = count - 1; left != -1; left--) {
        new (item) T;
        item++;
    }
}
/* Destroys the elements of an array, last one first. */
template <class T> static inline void destroy_all(T *items, s32 count) {
    if (items != 0) {
        T *item = items + count;
        while (item != items) {
            item--;
            item->~T();
        }
    }
}

extern "C" {
void av1_fn_00121420(void *self);
void av1_fn_00121558(void *self, s32 mode);
void av1_fn_001c3438(void *self);
void av1_fn_001c34a0(void *self, s32 mode);
void av1_fn_0021d2b8(void *memory); /* operator delete[] */
void *av1_fn_00380e38(void *to, s32 value, u32 size); /* memset */
extern u8 av1_g_00408f18[];
extern u8 av1_g_00408f78[];
extern u8 av1_g_00408fd8[];
extern u8 av1_g_00409038[];
extern u8 av1_g_00409098[];
/* "grem_plate2" */
extern u8 av1_g_00422600[];
/* "handArmrR" */
extern u8 av1_g_00424328[];
/* pi */
extern const f32 av1_g_0042b840;
extern s32 av1_gp_0042c670;
extern s32 av1_gp_0042c678;
extern s32 av1_gp_0042c680;
extern s32 av1_gp_0042c688;
extern s32 av1_gp_0042c690;
extern s32 av1_gp_0042c698;
extern s32 av1_gp_0042c6a0;
extern s32 av1_gp_0042c6a8;
extern s32 av1_gp_0042c6b0;
extern s32 av1_gp_0042c6b8;
extern s32 av1_gp_0042c6c0;
extern s32 av1_gp_0042c6c8;
extern s32 av1_gp_0042c6d0;
extern s32 av1_gp_0042c6d8;
extern s32 av1_gp_0042c6e0;
extern s32 av1_gp_0042c6e8;
extern s32 av1_gp_0042c6f0;
extern s32 av1_gp_0042c6f8;
extern s32 av1_gp_0042c700;
extern s32 av1_gp_0042c708;
extern s32 av1_gp_0042c710;
extern s32 av1_gp_0042c718;
extern s32 av1_gp_0042c720;
extern s32 av1_gp_0042c728;
extern s32 av1_gp_0042c730;
extern s32 av1_gp_0042c738;
extern s32 av1_gp_0042c740;
extern s32 av1_gp_0042c748;
extern s32 av1_gp_0042c750;
extern s32 av1_gp_0042c760;
extern s32 av1_gp_0042c770;
extern s32 av1_gp_0042c780;
extern s32 av1_gp_0042c790;
extern s32 av1_gp_0042c7a0;
extern s32 av1_gp_0042c7b0;
extern s32 av1_gp_0042c7c0;
extern s32 av1_gp_0042c7d0;
extern s32 av1_gp_0042c7e0;
extern s32 av1_gp_0042c7f0;
extern s32 av1_gp_0042c800;
extern s32 av1_gp_0042c810;
extern s32 av1_gp_0042c820;
extern s32 av1_gp_0042c830;
extern s32 av1_gp_0042c840;
extern s32 av1_gp_0042c850;
extern s32 av1_gp_0042c860;
extern s32 av1_gp_0042c870;
extern s32 av1_gp_0042c880;
extern s32 av1_gp_0042c890;
extern s32 av1_gp_0042c8a0;
extern s32 av1_gp_0042c8b0;
extern s32 av1_gp_0042c8c0;
extern s32 av1_gp_0042c8d0;
extern s32 av1_gp_0042c8e0;
extern s32 av1_gp_0042c8f0;
extern s32 av1_gp_0042c900;
extern s32 av1_gp_0042c910;
extern s32 av1_gp_0042c920;
extern s32 av1_gp_0042c930;
extern s32 av1_gp_0042c940;
extern s32 av1_gp_0042c950;
extern s32 av1_gp_0042c960;
extern s32 av1_gp_0042c970;
extern s32 av1_gp_0042c980;
extern s32 av1_gp_0042c990;
extern s32 av1_gp_0042c9a0;
extern f32 av1_gp_0042c9b0;
extern s32 av1_gp_0042ca50;
extern u8 av1_g_0042e500[];
extern u8 av1_g_004336e8[];
extern u8 av1_g_004338c0[];
extern u8 av1_g_00433b30[];
extern u8 av1_g_00433b60[];
extern s32 av1_g_00433b90[];
extern u8 av1_g_00433bb0[];
extern u8 av1_g_00433bf0[];
extern u8 av1_g_00433e20[];
extern u8 av1_g_004345a0[];
}

#define MASK(global) (*(Mask *)PS2_PTR(PS2_ADDR(&(global))))
#define KIND(global) (*(Kind *)PS2_PTR(PS2_ADDR(&(global))))
#define ACTORS ((Actor *)av1_g_004336e8)
enum { ACTOR_COUNT = 2 };

/* File constructor and destructor: the flags, the tree of kinds, and the tables of attachments and directions. */
extern "C" void func_0020A890(s32 construct, s32 priority) {
    if (priority != 0xffff) return;
    if (construct) {
        av1_fn_00121420(av1_g_0042e500);
        construct_all(ACTORS, ACTOR_COUNT);
        construct_all((Record74 *)av1_g_004338c0, 4);

        new (&MASK(av1_gp_0042c670)) Mask(0);
        new (&MASK(av1_gp_0042c678)) Mask((s32)0x80000000U);
        new (&MASK(av1_gp_0042c680)) Mask(0x40000000U);
        new (&MASK(av1_gp_0042c688)) Mask(0x20000000U);
        new (&MASK(av1_gp_0042c690)) Mask(0x10000000U);
        new (&MASK(av1_gp_0042c698)) Mask(0x08000000U);
        new (&MASK(av1_gp_0042c6a0)) Mask(0x04000000U);
        new (&MASK(av1_gp_0042c6a8)) Mask(0x02000000U);
        new (&MASK(av1_gp_0042c6b0)) Mask(0x01000000U);
        new (&MASK(av1_gp_0042c6b8)) Mask(0x00800000U);
        new (&MASK(av1_gp_0042c6c0)) Mask(0x00400000U);
        new (&MASK(av1_gp_0042c6c8)) Mask(-1);
        new (&MASK(av1_gp_0042c6d0)) Mask(~(MASK(av1_gp_0042c678) | MASK(av1_gp_0042c680) | MASK(av1_gp_0042c688) | MASK(av1_gp_0042c6c0)));
        new (&MASK(av1_gp_0042c6d8)) Mask(MASK(av1_gp_0042c678) | MASK(av1_gp_0042c680));
        new (&MASK(av1_gp_0042c6e0)) Mask(1U);
        new (&MASK(av1_gp_0042c6e8)) Mask(2U);
        new (&MASK(av1_gp_0042c6f0)) Mask(4U);
        new (&MASK(av1_gp_0042c6f8)) Mask(8U);
        new (&MASK(av1_gp_0042c700)) Mask(0x10U);
        new (&MASK(av1_gp_0042c708)) Mask(0x20U);
        new (&MASK(av1_gp_0042c710)) Mask(0x40U);
        new (&MASK(av1_gp_0042c718)) Mask(0x80U);
        new (&MASK(av1_gp_0042c720)) Mask(0x100U);
        new (&MASK(av1_gp_0042c728)) Mask(0x200U);
        new (&MASK(av1_gp_0042c730)) Mask(0x400U);
        new (&MASK(av1_gp_0042c738)) Mask(0x800U);
        new (&MASK(av1_gp_0042c740)) Mask(0x1000U);
        new (&MASK(av1_gp_0042c748)) Mask(MASK(av1_gp_0042c698) | MASK(av1_gp_0042c6a8));

        KIND(av1_gp_0042c750).set_root(4);
        KIND(av1_gp_0042c760).set(PS2_ADDR(&av1_gp_0042c750), 1, 0); /* 1 */
        KIND(av1_gp_0042c770).set(PS2_ADDR(&av1_gp_0042c750), 2, 0); /* 2 */
        KIND(av1_gp_0042c780).set(PS2_ADDR(&av1_gp_0042c750), 3, 6); /* 3 */
        KIND(av1_gp_0042c790).set(PS2_ADDR(&av1_gp_0042c750), 4, 1); /* 4 */
        KIND(av1_gp_0042c7a0).set(PS2_ADDR(&av1_gp_0042c780), 1, 0); /* 3.1 */
        KIND(av1_gp_0042c7b0).set(PS2_ADDR(&av1_gp_0042c780), 2, 0); /* 3.2 */
        KIND(av1_gp_0042c7c0).set(PS2_ADDR(&av1_gp_0042c780), 3, 0); /* 3.3 */
        KIND(av1_gp_0042c7d0).set(PS2_ADDR(&av1_gp_0042c780), 4, 0); /* 3.4 */
        KIND(av1_gp_0042c7e0).set(PS2_ADDR(&av1_gp_0042c780), 5, 0); /* 3.5 */
        KIND(av1_gp_0042c7f0).set(PS2_ADDR(&av1_gp_0042c780), 6, 0); /* 3.6 */
        KIND(av1_gp_0042c800).set(PS2_ADDR(&av1_gp_0042c790), 1, 3); /* 4.1 */
        KIND(av1_gp_0042c810).set(PS2_ADDR(&av1_gp_0042c800), 1, 2); /* 4.1.1 */
        KIND(av1_gp_0042c820).set(PS2_ADDR(&av1_gp_0042c800), 2, 9); /* 4.1.2 */
        KIND(av1_gp_0042c830).set(PS2_ADDR(&av1_gp_0042c820), 1, 6); /* 4.1.2.1 */
        KIND(av1_gp_0042c840).set(PS2_ADDR(&av1_gp_0042c820), 2, 0); /* 4.1.2.2 */
        KIND(av1_gp_0042c850).set(PS2_ADDR(&av1_gp_0042c830), 1, 2); /* 4.1.2.1.1 */
        KIND(av1_gp_0042c860).set(PS2_ADDR(&av1_gp_0042c800), 3, 0); /* 4.1.3 */
        KIND(av1_gp_0042c870).set(PS2_ADDR(&av1_gp_0042c810), 1, 0); /* 4.1.1.1 */
        KIND(av1_gp_0042c880).set(PS2_ADDR(&av1_gp_0042c810), 2, 1); /* 4.1.1.2 */
        KIND(av1_gp_0042c890).set(PS2_ADDR(&av1_gp_0042c880), 1, 0); /* 4.1.1.2.1 */
        KIND(av1_gp_0042c8a0).set(PS2_ADDR(&av1_gp_0042c820), 3, 0); /* 4.1.2.3 */
        KIND(av1_gp_0042c8b0).set(PS2_ADDR(&av1_gp_0042c820), 4, 0); /* 4.1.2.4 */
        KIND(av1_gp_0042c8c0).set(PS2_ADDR(&av1_gp_0042c820), 5, 0); /* 4.1.2.5 */
        KIND(av1_gp_0042c8d0).set(PS2_ADDR(&av1_gp_0042c820), 6, 0); /* 4.1.2.6 */
        KIND(av1_gp_0042c8e0).set(PS2_ADDR(&av1_gp_0042c820), 7, 0); /* 4.1.2.7 */
        KIND(av1_gp_0042c8f0).set(PS2_ADDR(&av1_gp_0042c820), 8, 0); /* 4.1.2.8 */
        KIND(av1_gp_0042c900).set(PS2_ADDR(&av1_gp_0042c820), 9, 0); /* 4.1.2.9 */
        KIND(av1_gp_0042c910).set(PS2_ADDR(&av1_gp_0042c830), 2, 0); /* 4.1.2.1.2 */
        KIND(av1_gp_0042c920).set(PS2_ADDR(&av1_gp_0042c830), 3, 0); /* 4.1.2.1.3 */
        KIND(av1_gp_0042c930).set(PS2_ADDR(&av1_gp_0042c830), 4, 1); /* 4.1.2.1.4 */
        KIND(av1_gp_0042c940).set(PS2_ADDR(&av1_gp_0042c830), 5, 0); /* 4.1.2.1.5 */
        KIND(av1_gp_0042c950).set(PS2_ADDR(&av1_gp_0042c830), 6, 0); /* 4.1.2.1.6 */
        KIND(av1_gp_0042c960).set(PS2_ADDR(&av1_gp_0042c930), 1, 0); /* 4.1.2.1.4.1 */
        KIND(av1_gp_0042c970).set(PS2_ADDR(&av1_gp_0042c850), 1, 1); /* 4.1.2.1.1.1 */
        KIND(av1_gp_0042c980).set(PS2_ADDR(&av1_gp_0042c850), 2, 0); /* 4.1.2.1.1.2 */
        KIND(av1_gp_0042c990).set(PS2_ADDR(&av1_gp_0042c970), 1, 0); /* 4.1.2.1.1.1.1 */

        Vector *sizes = (Vector *)av1_g_00433b30;
        (sizes++)->xyz = vec3(2.0f, 3.0f, 2.0f);
        (sizes++)->xyz = vec3(1.7f, 2.2f, 1.7f);
        (sizes++)->xyz = vec3(1.0f, 1.0f, 1.0f);
        ((Vector *)PS2_PTR(PS2_ADDR(&av1_gp_0042c9a0)))->xyz = vec3(-0.34f, 6.06f, 0.0f);
        construct_all((Vector *)av1_g_00433b60, 3);
        new (av1_g_00433b90) List();
        ((Limits *)PS2_PTR(PS2_ADDR(&av1_gp_0042c9b0)))->set(-3.6f, 0.6f, 0);
        Vector *directions = (Vector *)av1_g_00433bb0;
        (directions++)->xyz = vec3(1.0f, 0.0f, 0.0f);
        (directions++)->xyz = vec3(0.0f, 0.0f, 1.0f);
        (directions++)->xyz = vec3(-1.0f, 0.0f, 0.0f);
        (directions++)->xyz = vec3(0.0f, 0.0f, -1.0f);

        Attachment *worn = (Attachment *)av1_g_00433bf0;
        *worn++ = *(const Attachment *)av1_g_00408f18;
        *worn++ = *(const Attachment *)av1_g_00408f78;
        *worn++ = *(const Attachment *)av1_g_00408fd8;
        av1_fn_00380e38(worn, 0, sizeof *worn);
        worn->joint = PS2_ADDR(av1_g_00424328);
        worn->model = PS2_ADDR(av1_g_00422600);
        worn->offset[0] = -0.055f;
        worn->offset[1] = -0.286f;
        worn->offset[2] = -0.033f;
        worn->turn[1] = av1_g_0042b840;
        worn->scale[0] = 1.0f;
        worn->scale[1] = 1.0f;
        worn->scale[2] = 1.0f;
        worn->unknown34[0] = 7.0f;
        worn->unknown34[1] = 7.0f;
        worn->swing[0].low = -5.0f;
        worn->swing[0].high = 5.0f;
        worn->swing[1].low = -5.0f;
        worn->swing[1].high = 5.0f;
        worn->swing[2].low = -5.0f;
        worn->swing[2].high = 5.0f;
        worn++;
        *worn++ = *(const Attachment *)av1_g_00409038;
        *worn++ = *(const Attachment *)av1_g_00409098;
        construct_all((Record30 *)av1_g_00433e20, 40);
        av1_fn_001c3438(av1_g_004345a0);
        ((Vector *)PS2_PTR(PS2_ADDR(&av1_gp_0042ca50)))->xyz = vec3(0.0f, 0.75f, 0.0f);
    } else {
        av1_fn_001c34a0(av1_g_004345a0, 2);
        if (av1_g_00433b90[0] != 0) av1_fn_0021d2b8(PS2_PTR(av1_g_00433b90[0]));
        destroy_all(ACTORS, ACTOR_COUNT);
        av1_fn_00121558(av1_g_0042e500, 2);
    }
}
