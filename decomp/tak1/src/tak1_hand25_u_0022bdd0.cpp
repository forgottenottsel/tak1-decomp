#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
/* operator delete[] */
extern void av1_fn_0021d348(s32 memory);
/* destroys a Group */
extern void av1_fn_0022ee80(s32 group, s32 how);
/* memmove */
extern void av1_fn_00380d34(void *to, const void *from, u32 size);
/* memset */
extern void av1_fn_00380e38(void *at, s32 value, u32 size);
void func_0022bdd0(void *group);
}

class List {
public:
    s32 items;          /* 0x00 */
    s32 count;          /* 0x04 */
    s32 capacity;       /* 0x08 */
    s32 step;           /* 0x0c */
    u8 clear_unused;    /* 0x10 */

    s32 *slots() const { return (s32 *)PS2_PTR(items); }
    s32 size() const { return count; }
    /* Item i, or the last one when i is negative; 0 past the end. */
    s32 *at(s32 i) const {
        if (i >= 0) {
            if (i >= count) return 0;
        } else {
            i = count - 1;
        }
        return &slots()[i];
    }

    /* Takes item i out and closes the gap. Returns whether it was there. */
    s32 remove(s32 i) {
        if (i >= 0) {
            if (i >= count) return 0;
        } else {
            i = count - 1;
        }
        s32 *item = &slots()[i];
        s32 next = i + 1;
        s32 after = count - next;
        if (after > 0) av1_fn_00380d34(item, item + 1, after * 4);
        count--;
        if (clear_unused) av1_fn_00380e38(&slots()[count], 0, 4);
        return 1;
    }
};

/* A list that destroys what is taken out of it when it owns its items. */
class OwningList {
public:
    s32 list;           /* 0x00: List */
    s32 owns_items;     /* 0x04 */

    List *get() const { return (List *)PS2_PTR(list); }
    s32 count() const { return get()->size(); }

    s32 destroy(s32 i) {
        if (owns_items != 0) {
            s32 *item = get()->at(i);
            if (item != 0 && *item != 0) av1_fn_0022ee80(*item, 3);
        }
        return get()->remove(i);
    }
};

class Group {
public:
    s32 unk_00;
    s32 unk_04;
    OwningList children; /* 0x08: Group */
    s32 unk_10;
    s32 buffer;         /* 0x14 */
    s32 buffer_size;    /* 0x18 */
    u8 pad_1c[4];
    u8 is_kept;         /* 0x20 */
};

/* Destroys every child that is not to be kept, and frees the buffer. */
extern "C" void func_0022bdd0(void *group) {
    Group *self = (Group *)group;
    s32 i = 0;
    while (i < self->children.count()) {
        if (((const Group *)PS2_PTR(*self->children.get()->at(i)))->is_kept) {
            i++;
        } else {
            self->children.destroy(i);
        }
    }
    if (self->buffer != 0) av1_fn_0021d348(self->buffer);
    self->buffer = 0;
    self->buffer_size = 0;
}
