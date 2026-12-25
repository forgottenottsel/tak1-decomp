#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

extern const s32 av1_g_00429c00;  /* id of nothing */
extern u8 av1_g_00429f70[]; /* "1000" */
extern s32 av1_fn_0021aa70(const void *name, s32 a1, s32 a2);
extern s32 av1_fn_0021aee0(s32 file);
extern void av1_fn_0021b238(s32 file, s32 a1);
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern const void *av1_fn_0028d5c0(s32 type, const void *version, s32 name, s32 a3);
extern const void *av1_fn_0028e020(const void *table, s32 index);
extern void av1_fn_002c5088(void *self, void *name, s32 id);

typedef struct {
    s32 track;       /* Track */
    s32 pad;
} Link;

typedef struct {
    u8 pad_00[0x8c];
    s32 id;          /* 0x8c */
    u32 count;       /* 0x90 */
    Link links[1];   /* 0x94 */
} Track;

struct Buffer {
    s32 previous;    /* 0x00: Buffer */
    s32 next;        /* 0x04: Buffer */
    s32 data;        /* 0x08 */

    Buffer() { data = 0; }
};

typedef struct {
    s32 first;       /* 0x00: Buffer */
    s32 last;        /* 0x04: Buffer */
    s32 pad_08;
    s32 count;       /* 0x0c */
} BufferList;

typedef struct {
    u8 pad_000[0x10];
    s32 name;        /* 0x010 */
    u8 pad_014[0x170];
    BufferList buffers; /* 0x184 */
} Player;

typedef struct {
    u16 value;
} __attribute__((packed)) PackedU16;

static __inline__ u16 read_u16(const u8 *p) {
    return ((const PackedU16 *)(const void *)p)->value;
}

static __inline__ u32 max_u32(u32 a, u32 b) {
    if (a < b) {
        return b;
    }
    return a;
}

static __inline__ u64 max_u64(u64 a, u64 b) {
    return a > b ? a : b;
}

static __inline__ void list_append(BufferList *list, Buffer *buffer) {
    if (list->first == 0) {
        list->last = PS2_ADDR(buffer);
        list->first = PS2_ADDR(buffer);
        buffer->next = 0;
        buffer->previous = 0;
    } else {
        buffer->next = 0;
        buffer->previous = list->last;
        ((Buffer *)PS2_PTR(list->last))->next = PS2_ADDR(buffer);
        list->last = PS2_ADDR(buffer);
    }
    list->count++;
}

/* One for the track itself and one for every track linked to it. */
static __inline__ u32 links_count(const Track *track) {
    return track->count;
}

static __inline__ u32 buffers_needed(const Track *track) {
    u32 needed = 1;
    u32 i;
    for (i = 0; i < links_count(track); i++) {
        if (((const Track *)PS2_PTR(track->links[i].track))->id != av1_g_00429c00) {
            needed++;
        }
    }
    return needed;
}

/* Allocates enough buffers of the right size to play any of the tracks together with those linked to it. */
void func_002C5288(Player *self) {
    char name[256];
    u32 size = 0;
    u32 count = 0;
    u32 n;
    u16 i;
    const u8 *table = (const u8 *)av1_fn_0028d5c0(0x69, av1_g_00429f70, self->name, 0);
    for (i = 0; i < read_u16(table); i++) {
        const Track *track = (const Track *)av1_fn_0028e020(table, i);
        if (track->id != av1_g_00429c00) {
            s32 file;
            av1_fn_002c5088(self, name, track->id);
            file = av1_fn_0021aa70(name, 0, 0);
            if (file != 0) {
                size = (u32)max_u64(size, (u64)av1_fn_0021aee0(file));
                av1_fn_0021b238(file, 0);
            }
            count = max_u32(buffers_needed(track), count);
        }
    }
    if (size != 0) {
        for (n = 0; n < count; n++) {
            Buffer *buffer = PS2_NEW Buffer;
            buffer->data = av1_fn_0021ca78((s32)size, 16, 0);
            list_append(&self->buffers, buffer);
        }
    }
}

}
