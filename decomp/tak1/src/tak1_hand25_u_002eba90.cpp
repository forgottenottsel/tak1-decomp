#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* One link of a chain: the piece between point i - 1 and point i. */
typedef struct {
    f32 length_squared;
    u32 flags;          /* 0x04 */
    u8 unk_08[0x88];
} Link;

typedef struct {
    ps2_u128 row[3];
    ps2_u128 at;        /* 0x30 */
} Matrix;

typedef struct {
    u8 unk_00[8];
    s32 count;          /* 0x08 */
    s32 points;         /* 0x0c: Matrix[count] */
    u8 unk_10[4];
    f32 link_length;    /* 0x14 */
    u8 unk_18[0x3c];
    s32 links;          /* 0x54: Link[count] */
} Chain;

extern "C" {
extern u32 av1_gp_0042ac64; /* flags: the chain is cut here */
extern u32 av1_gp_0042ac68; /* flags: ... but mended again */
extern ps2_bool8 av1_fn_002ebf28(void *chain, ps2_u128 to, s32 index, s32 *first); /* pulls a point of a chain to a place; false when
                                                                                      it lies beyond the end of the chain */
s32 func_002EBA90(void *chain, ps2_u128 to, s32 start, s32 passes);
}

#define POINTS(chain) ((const Matrix *)PS2_PTR((chain)->points))
#define LINKS(chain) ((const Link *)PS2_PTR((chain)->links))

static __inline__ ps2_u128 subtract(const ps2_u128 &a, const ps2_u128 &b) {
    ps2_u128 v;
    PS2_VU0J_V3(sub, xyzw, v, a, b);
    return v;
}

static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one, d, sum;
    f32 f;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_MMI_W0_F(f, sum);
    return f;
}

static __inline__ bool link_is_cut(const Chain *self, s32 i) {
    u32 flags = LINKS(self)[i].flags;
    return !(flags & av1_gp_0042ac68) && (flags & av1_gp_0042ac64);
}

/* Pulls the point of a chain that is nearest to a place towards it, a number of times. A negative `start` looks at
 * the whole chain. Returns the point that was pulled last, or -1 when the place is out of reach. */
s32 func_002EBA90(void *chain, ps2_u128 to, s32 start, s32 passes) {
    const Chain *self = (const Chain *)chain;
    ps2_u128 apart;
    f32 best = self->count * self->link_length;
    best *= best;
    apart = subtract(to, POINTS(self)[0].at);
    f32 distance = length_squared(apart);
    s32 nearest, first, i;

    if (distance > best) return -1;
    nearest = start;
    first = nearest;
    if (nearest < 0) {
        if (!link_is_cut(self, 0)) {
            best = distance;
            nearest = 0;
        }
        for (i = 1; i < self->count; i++) {
            if (!link_is_cut(self, i)) {
                apart = subtract(to, POINTS(self)[i].at);
                distance = length_squared(apart);
                if (distance < best) {
                    best = distance;
                    nearest = i;
                }
            }
        }
        if (nearest < 0) return -1;
        first = nearest;
        bool out_of_reach = !av1_fn_002ebf28(chain, to, nearest, &first);
        if (out_of_reach) return -1;
    } else if (link_is_cut(self, nearest)) {
        s32 before = nearest - 1;
        while (before >= 0 && link_is_cut(self, before)) before--;
        s32 after = nearest + 1;
        while (after < self->count && link_is_cut(self, after)) after++;
        if (before < 0) {
            if (after >= self->count) return -1;
            nearest = after;
        } else if (after >= self->count) {
            nearest = before;
        } else {
            nearest = start - before <= after - start ? before : after;
        }
    }
    for (i = 0; i < passes; i++) {
        s32 from = nearest;
        s32 next;
        apart = subtract(to, POINTS(self)[nearest].at);
        best = length_squared(apart);

        for (next = nearest - 1; next >= 0 && !link_is_cut(self, next); next = nearest - 1) {
            apart = subtract(to, POINTS(self)[next].at);
            distance = length_squared(apart);
            if (distance > best) break;
            nearest = next;
            best = distance;
        }
        for (next = from + 1; next < self->count && !link_is_cut(self, next); next = nearest + 1) {
            apart = subtract(to, POINTS(self)[next].at);
            distance = length_squared(apart);
            if (distance > best) break;
            nearest = next;
            best = distance;
        }
        bool out_of_reach = !av1_fn_002ebf28(chain, to, nearest, &first);
        if (out_of_reach) return -1;
    }
    return nearest;
}
