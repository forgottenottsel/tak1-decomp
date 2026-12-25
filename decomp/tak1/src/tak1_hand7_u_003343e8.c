#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

/* A key in the track's doubly linked list, ordered by time. */
typedef struct {
    s32 prev;
    s32 next;
    f32 time;
} Key;

typedef struct {
    s32 pad0;
    f32 time;
    f32 start;
    s32 padc[2];
    s32 key_before;
    s32 key_after;
    s32 pad1c[4];
    s32 vtable;
} Track;

#define KEY(p) ((Key *)PS2_PTR(p))
#define VT(t, off) PS2_PTR((t)->vtable + (off))
#define VCALL(ret, t, off) PS2_CALLFN(ret, (s32), *(s32 *)VT(t, (off) + 4))(PS2_ADDR(t) + *(s16 *)VT(t, off))

#define IS_ACTIVE(t) VCALL(s32, t, 0xf0)
#define IS_LOOPING(t) VCALL(s32, t, 0x100)
#define APPLY_KEYS(t) VCALL(void, t, 0x110)
#define STOP(t) VCALL(void, t, 0xd8)

/* Advances a key track by `dt`: wraps or stops at the last key, then finds the two keys around the new time. */
void func_003343E8(Track *self, f32 dt) {
    if (!IS_ACTIVE(self))
        return;
    self->time += dt;
    if (self->key_after != 0 && KEY(self->key_after)->next == 0 && KEY(self->key_after)->time <= self->time) {
        if (!IS_LOOPING(self)) {
            self->time = KEY(self->key_after)->time;
        } else {
            while (KEY(self->key_after)->time <= self->time)
                self->time -= KEY(self->key_after)->time;
            self->time += self->start;
        }
    }
    if (!IS_ACTIVE(self))
        return;
    if (self->key_before != 0) {
        while (KEY(self->key_before)->prev != 0 && KEY(self->key_before)->time > self->time)
            self->key_before = KEY(self->key_before)->prev;
        self->key_after = self->key_before;
        while (KEY(self->key_after)->next != 0 && KEY(self->key_after)->time <= self->time)
            self->key_after = KEY(self->key_after)->next;
        self->key_before = KEY(self->key_after)->prev;
        if (self->key_before == 0)
            self->key_before = self->key_after;
        APPLY_KEYS(self);
    }
    if (KEY(self->key_after)->time == self->time && !IS_LOOPING(self))
        STOP(self);
}
