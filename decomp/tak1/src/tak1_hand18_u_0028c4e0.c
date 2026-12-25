#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Header in front of each chunk of a stream. */
typedef struct {
    u16 type;               /* 0x00 */
    u16 flags;              /* 0x02: bit 0 = the chunk's memory can be freed */
    s32 size;               /* 0x04 */
} ChunkHeader;

/* Extra chunk reader registered by the game. */
typedef struct {
    s32 read;               /* 0x00: function */
    u16 type;               /* 0x04 */
    u16 pad_06;
    s32 pad_08;
} ChunkReader;

/* The stream being loaded. */
typedef struct {
    s32 flags;              /* 0x00 */
    u8 pad_04[0x10];
    s32 start;              /* 0x14 */
    s32 position;           /* 0x18 */
    u8 pad_1c[0x24];
    s32 state;              /* 0x40 */
    s32 chunk_count;        /* 0x44 */
    s32 pad_48;
    ChunkHeader header;     /* 0x4c: header of the current chunk */
    u8 pad_54[0x38];
    s32 readers;            /* 0x8c */
    s32 reader_count;       /* 0x90 */
    s32 pad_94;
    s32 table;              /* 0x98 */
    s32 current;            /* 0x9c */
} Stream;

/* What a stream's chunks turned into. */
typedef struct {
    s32 pad_00;
    s32 start;              /* 0x04 */
    s32 size;               /* 0x08 */
} StreamTable;

extern u8 av1_g_00441200[];
extern s32 av1_g_0042b988;
extern u8 av1_gp_00429a39;
extern s32 av1_fn_0028cea8(s32 data, s32 size);
extern u32 av1_fn_0028b608(s32 table, s32 size);
extern s32 av1_fn_0028db28(void);
extern s32 av1_fn_0028de80(s32 done, s32 keep);
extern void av1_fn_002aceb0(void);
extern void av1_fn_0028dc78(s32 *data);
extern s32 av1_fn_002990d0(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_00299220(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_00299e48(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0028ef10(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a010(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a2a0(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a320(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a3a0(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a400(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a460(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a4c0(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a500(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a690(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029ab50(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a770(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029a850(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_002534f8(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_00253ba0(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_002989a8(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_00299408(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0028b078(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_00254090(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029abd0(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029ac50(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029acd0(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029ad50(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0028df08(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029af18(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029af98(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029b208(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029b2b8(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0029b3d8(s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0028f0b0(s32 data, void *header, s32 *object, s32 *extra);
extern void av1_fn_0028df88(s32 data);
extern s32 av1_fn_00330de8(s32 data, s32 size, s32 mode);
extern s32 av1_fn_00349b40(s32 owner, s32 data, void *header, s32 *object, s32 *extra);
extern s32 av1_fn_0028c0d0(void *header);
extern s32 av1_fn_0028b628(s32 table, s32 size, s32 object, s32 type, s32 flags, s32 id, s32 extra);
extern void av1_fn_0028dd50(s32 object);
extern void av1_fn_0021f800(s32 mode);

#define STREAM ((Stream *)(void *)av1_g_00441200)

/* Loads every chunk of a stream: reads each header, gives the data to the reader for its type, records the
   object it made in the stream's table and frees the data if allowed. Returns the table (0 on failure). */
s32 func_0028C4E0(s32 source, s32 keep, s32 (*filter)(void *header), s32 *first_out) {
    s32 data;
    s32 object;
    s32 extra;
    s32 table;
    s32 first;
    s32 done;
    u32 left;

    table = av1_fn_0028cea8(source, STREAM->start);
    STREAM->table = table;
    STREAM->current = table;
    av1_fn_0028b608(table, 12);
    if (av1_fn_0028db28() == 0) {
        av1_fn_0028de80(1, keep);
        return 0;
    }
    left = STREAM->chunk_count;
    av1_gp_00429a39 = 1;
    first = 0;
    while (left-- != 0) {
        av1_fn_002aceb0();
        av1_fn_0028dc78(&data);
        object = 0;
        extra = 0;
        if (filter != 0 && filter(&STREAM->header) == 0) {
            STREAM->header.type = 0x999; /* skip this chunk */
            STREAM->header.flags |= 1;
        }
        switch (STREAM->header.type) {
        case 0x20:
        case 0x21:
        case 0x27:
            av1_fn_002990d0(data, &STREAM->header, &object, &extra);
            break;
        case 0x22:
        case 0x23:
        case 0x28:
            av1_fn_00299220(data, &STREAM->header, &object, &extra);
            break;
        case 0x62:
            av1_fn_00299e48(data, &STREAM->header, &object, &extra);
            break;
        case 0x60:
            av1_fn_0028ef10(data, &STREAM->header, &object, &extra);
            break;
        case 0x61:
            av1_fn_0029a010(data, &STREAM->header, &object, &extra);
            break;
        case 0x203:
            av1_fn_0029a2a0(data, &STREAM->header, &object, &extra);
            break;
        case 0x201:
            av1_fn_0029a320(data, &STREAM->header, &object, &extra);
            break;
        case 0x600:
            av1_fn_0029a3a0(data, &STREAM->header, &object, &extra);
            break;
        case 0x601:
            av1_fn_0029a400(data, &STREAM->header, &object, &extra);
            break;
        case 0x610:
            av1_fn_0029a460(data, &STREAM->header, &object, &extra);
            break;
        case 0x63:
            av1_fn_0029a4c0(data, &STREAM->header, &object, &extra);
            break;
        case 0x66:
            av1_fn_0029a500(data, &STREAM->header, &object, &extra);
            break;
        case 0x65:
            av1_fn_0029a690(data, &STREAM->header, &object, &extra);
            break;
        case 0x64:
            av1_fn_0029ab50(data, &STREAM->header, &object, &extra);
            break;
        case 0x6a:
            av1_fn_0029a770(data, &STREAM->header, &object, &extra);
            break;
        case 0x6c:
            av1_fn_0029a850(data, &STREAM->header, &object, &extra);
            break;
        case 0x82:
        case 0x86:
            av1_fn_002534f8(data, &STREAM->header, &object, &extra);
            break;
        case 0x87:
            av1_fn_00253ba0(data, &STREAM->header, &object, &extra);
            break;
        case 0x100:
            av1_fn_002989a8(data, &STREAM->header, &object, &extra);
            break;
        case 0x101:
            av1_fn_00299408(data, &STREAM->header, &object, &extra);
            break;
        case 0x25:
        case 0x26:
            av1_fn_0028b078(data, &STREAM->header, &object, &extra);
            break;
        case 0x67:
            av1_fn_00254090(data, &STREAM->header, &object, &extra);
            break;
        case 0x206:
            av1_fn_0029abd0(data, &STREAM->header, &object, &extra);
            break;
        case 0x207:
            av1_fn_0029ac50(data, &STREAM->header, &object, &extra);
            break;
        case 0x208:
            av1_fn_0029acd0(data, &STREAM->header, &object, &extra);
            break;
        case 0x205:
            av1_fn_0029ad50(data, &STREAM->header, &object, &extra);
            break;
        case 0x83:
        case 0x84:
        case 0x85:
        case 0x88:
        case 0x89:
        case 0x8a:
        case 0x8b:
            av1_fn_0028df08(data, &STREAM->header, &object, &extra);
            break;
        case 0x90:
            av1_fn_0029af18(data, &STREAM->header, &object, &extra);
            break;
        case 0x91:
            av1_fn_0029af98(data, &STREAM->header, &object, &extra);
            break;
        case 0x68:
            av1_fn_0029b208(data, &STREAM->header, &object, &extra);
            break;
        case 0x69:
            av1_fn_0029b2b8(data, &STREAM->header, &object, &extra);
            break;
        case 0x200:
            av1_fn_0029b3d8(data, &STREAM->header, &object, &extra);
            break;
        case 0x202:
            STREAM->header.flags |= 1;
            break;
        case 0x209:
            av1_fn_0028f0b0(data, &STREAM->header, &object, &extra);
            STREAM->header.flags |= 1;
            break;
        case 0x280:
        case 0x281:
        case 0x282:
        case 0x283:
            object = data;
            extra = STREAM->header.size;
            STREAM->header.flags &= ~1;
            break;
        case 0x403:
            object = data;
            extra = STREAM->header.size;
            STREAM->header.flags &= ~1;
            break;
        case 0x402:
        case 0x404:
        case 0x500:
            object = data;
            extra = STREAM->header.size;
            STREAM->header.flags &= ~1;
            break;
        case 0x92:
            av1_fn_0028df88(data);
            object = data;
            extra = STREAM->header.size;
            STREAM->header.flags &= ~1;
            break;
        case 0x400:
            object = av1_fn_00330de8(data, STREAM->header.size, 1);
            STREAM->header.flags |= 1;
            break;
        case 0x998:
            table = av1_fn_0028cea8(data, 0);
            STREAM->current = table;
            av1_fn_0028b608(table, 12);
            if (STREAM->flags & 4) {
                STREAM->header.flags &= ~1;
            }
            break;
        case 0x302:
            av1_fn_00349b40(av1_g_0042b988, data, &STREAM->header, &object, &extra);
            break;
        case 0x6b:
        case 0x300:
        case 0x301:
        case 0x999:
            break;
        default: {
            s32 i;
            for (i = 0; i < STREAM->reader_count; i++) {
                if (((ChunkReader *)PS2_PTR(STREAM->readers))[i].type == STREAM->header.type) {
                    PS2_CALLFN(s32, (s32, void *, s32 *, s32 *), ((ChunkReader *)PS2_PTR(STREAM->readers))[i].read)(data, &STREAM->header, &object, &extra);
                    break;
                }
            }
            break;
        }
        }
        if (object != 0) {
            av1_fn_0028b628(table, 12, object, STREAM->header.type, 0, av1_fn_0028c0d0(&STREAM->header), extra);
            if (first == 0) {
                first = object;
            }
        }
        av1_fn_0028dd50(object);
        if (STREAM->flags & 0x10) {
            av1_fn_0021f800(1);
        }
    }
    av1_gp_00429a39 = 0;
    STREAM->current = 0;
    done = 0;
    if ((STREAM->state & 1) || STREAM->position == STREAM->start) {
        done = 1;
    }
    table = STREAM->table;
    ((StreamTable *)PS2_PTR(table))->size = STREAM->position - ((StreamTable *)PS2_PTR(table))->start;
    if (done || keep != 0) {
        ((StreamTable *)PS2_PTR(table))->start = 0;
        ((StreamTable *)PS2_PTR(table))->size = 0;
    }
    if (av1_fn_0028de80(done, keep) == 0) {
        return 0;
    }
    if (first_out != 0) {
        *first_out = first;
    }
    return table;
}
