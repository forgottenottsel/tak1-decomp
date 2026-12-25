#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00412788[];
extern s32 av1_fn_002d5688(s32, s32, s32, s32, s32);
extern s32 av1_fn_002d5128(s32, ps2_u128);

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))

typedef struct {
    u8 pad0[0x20];
    f32 length;
    f32 start; /* distance along the path at which the segment begins */
    u8 pad28[8];
} Segment;

typedef struct {
    u8 pad0[8];
    f32 length;
    u8 padC[8];
    s32 vtable;
    s32 point_count;
    s32 points;
    s32 seg_count;
    s32 segs;
    u8 pad28[0x68];
    s32 track;
    s32 first;
    s32 last;
} SubPath;

#define SEG(owner, i) ((Segment *)PS2_PTR((owner)->segs + (i) * (s32)sizeof(Segment)))
#define TRACK_SEG(track, i) ((Segment *)PS2_PTR((i) * (s32)sizeof(Segment) + S32AT(track, 0x24)))

/* Constructor: a path that follows part of `track`. Finds the track points nearest to its two ends and rescales the
   segment lengths so that distances along both agree. */
s32 func_002D5500(s32 self, s32 a1, s32 a2, s32 a3, s32 track) {
    SubPath *p = (SubPath *)PS2_PTR(self);
    f32 begin, end, length, at;
    Segment *last;
    s32 i;
    av1_fn_002d5688(self, a1, a2, a3, 0);
    p->vtable = PS2_ADDR(av1_g_00412788);
    p->track = track;
    p->first = av1_fn_002d5128(track, ((ps2_u128 *)PS2_PTR(p->points))[0]);
    p->last = av1_fn_002d5128(p->track, ((ps2_u128 *)PS2_PTR(p->points))[p->point_count - 1]);
    begin = TRACK_SEG(p->track, p->first)->start;
    end = TRACK_SEG(p->track, p->last)->start;
    length = end - begin;
    for (i = 0; i < p->seg_count; i++) {
        Segment *seg = SEG(p, i);
        seg->length = seg->length / p->length * length;
    }
    at = begin;
    for (i = 0; i < p->seg_count; i++) {
        Segment *seg = SEG(p, i);
        seg->start = at;
        at += seg->length;
    }
    last = (Segment *)PS2_PTR(p->seg_count * (s32)sizeof(Segment) + p->segs) - 1;
    last->length = end - last->start;
    p->length = length;
    return self;
}
