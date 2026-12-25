#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[8];
    s16 adjust;
    s16 index;
    s32 call;
} Methods;

typedef struct {
    u8 pad00[0x30];
    u32 flags;
    f32 values[3];
    s32 owner;
    u8 owned;
} Control;

/* Memory handed out from the top of a block; each piece knows its neighbours. */
typedef struct {
    s32 memory;
    s32 unused;
    s32 size;
    s32 used;
    u32 last; /* offset of the last piece */
} Heap;

typedef struct {
    s32 heap; /* Heap, 0 if the piece was allocated on its own */
    u32 previous;
    s32 next;
    s32 end;
    s32 methods;
} Piece;

typedef struct {
    u8 pad00[0x10];
    s32 methods;
    u8 pad14[0x1c];
    s32 control; /* Control */
    u8 pad34[0x3c];
    s32 active;
    u8 pad74[0x2c];
    s32 piece; /* Piece */
    u8 padA4[0xbbc];
    s32 saved_owner;
    f32 saved_value;
} State;

extern s32 av1_gp_00428668;    /* which flags pick the value */
extern u8 av1_g_00408e68[];    /* method table of the base class */
extern u8 av1_g_0040f070[];
extern void av1_fn_0021d2b8(void *memory);

#define NO_PIECE 0xffffffffU
#define DESTROY 2
#define DESTROY_AND_FREE 3
#define PIECE_AT(heap, offset) ((Piece *)PS2_PTR((heap)->memory + (offset)))

static __inline__ void call_destructor(Piece *piece, s32 how) {
    const Methods *m = (const Methods *)PS2_PTR(piece->methods);
    PS2_CALLFN(void, (s32, s32), m->call)(PS2_ADDR(piece) + m->adjust, how);
}

/* Takes a piece out of its heap. */
static __inline__ void heap_free(Heap *heap, Piece *piece) {
    if (piece->end == heap->used) {
        u32 last = piece->previous;
        heap->last = last;
        if (last == NO_PIECE) {
            heap->used = 0;
        } else {
            Piece *previous = PIECE_AT(heap, last);
            heap->used = previous->end;
            previous->next = heap->used;
        }
    } else {
        PIECE_AT(heap, piece->next)->previous = piece->previous;
        if (piece->previous != NO_PIECE) PIECE_AT(heap, piece->previous)->next = piece->next;
    }
}

static __inline__ void piece_delete(Piece *piece) {
    if (piece->heap) {
        call_destructor(piece, DESTROY);
        heap_free((Heap *)PS2_PTR(piece->heap), piece);
    } else {
        call_destructor(piece, DESTROY_AND_FREE);
    }
}

/* Gives the control back to its owner before this state, with the value it had. */
static __inline__ void control_restore(Control *control, const State *self, s32 owner, f32 value) {
    if (control->owned && PS2_ADDR(self) == control->owner) {
        control->owner = owner;
        switch (control->flags & (u32)av1_gp_00428668) {
        case 0x20: control->values[0] = value; break;
        case 0x10: control->values[1] = value; break;
        case 0x30: control->values[2] = value; break;
        }
    }
}

/* Destroys the state: gives the control back and frees its list. */
void func_002498D8(State *self, s32 flags) {
    self->methods = PS2_ADDR(av1_g_0040f070);
    if (self->active) control_restore((Control *)PS2_PTR(self->control), self, self->saved_owner, self->saved_value);
    if (self->piece) piece_delete((Piece *)PS2_PTR(self->piece));
    self->methods = PS2_ADDR(av1_g_00408e68);
    if (flags & 1) av1_fn_0021d2b8(self);
}
