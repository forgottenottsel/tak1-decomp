#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441550[];
extern void av1_fn_002b7c70(u32 handle, s32 on);

#define STARTED 0x10
#define PART_ACTIVE 4

typedef struct {
    u32 handle;
    s32 pad_04;
    u16 flags;
    u8 pad_0a[0x82];
} Part;

typedef struct {
    u8 pad_00[0x18];
    s32 parts;
    u8 pad_1c[0x88];
    s32 next_order;
} System;

typedef struct {
    u16 part;
    u16 pad_02;
} Link;

typedef struct {
    s32 pad_00[2];
    s32 flags;
    s32 pad_0c[2];
    s32 order;
    s32 pad_18[10];
    s32 link_count;
    s32 links;
} Group;

#define SYSTEM ((System *)(void *)av1_g_00441550)

/* Starts a group once: gives it the next order number, and switches off its active parts. */
void func_002B63E8(Group *self) {
    s32 i;

    if (self->flags & STARTED) return;
    self->flags |= STARTED;
    self->order = SYSTEM->next_order++;
    for (i = 0; i < self->link_count; i++) {
        Part *part = &((Part *)PS2_PTR(SYSTEM->parts))[((Link *)PS2_PTR(self->links))[i].part];
        if (part->flags & PART_ACTIVE) {
            av1_fn_002b7c70(part->handle, 0);
        }
    }
}
