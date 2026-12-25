#include "ps2_vu0_mmi.h"

/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"

/* Reads a stream bit by bit. */
typedef struct {
    u8 pad00[0x18];
    s64 position;        /* 0x18: in bits */
} BitReader;

/* The header of one packet of an MPEG program stream. */
typedef struct {
    s64 stream;          /* 0x00: its number in the high word; the low one tells private streams apart */
    s32 length;          /* 0x08: bytes after the length itself */
    s32 scrambled;       /* 0x0c */
    s64 show_time;       /* 0x10: -1 when not given */
    s64 decode_time;     /* 0x18 */
    s32 data;            /* 0x20: position of the contents */
    s32 data_size;       /* 0x24 */
    s32 start;           /* 0x28: position of the packet */
} Packet;

typedef struct { u8 bits[16]; } FlagBits;

#define STREAM(number) ((s64)(number) << 32)
enum {
    STREAM_MAP = 0xbc, STREAM_PRIVATE_1 = 0xbd, STREAM_PADDING = 0xbe, STREAM_PRIVATE_2 = 0xbf, STREAM_ECM = 0xf0, STREAM_EMM = 0xf1,
    STREAM_DSMCC = 0xf2, STREAM_H222_E = 0xf8, STREAM_DIRECTORY = 0xff
};
enum { HAS_SHOW_TIME = 2, HAS_BOTH_TIMES = 3 };

extern u8 av1_g_0041d748[];         /* FlagBits: how many bits follow for each set of four flags */
extern const char av1_g_0041d758[]; /* error: a packet with a pack header in it */
extern u32 av1_fn_00375f40(void *reader, s32 count); /* reads bits */
extern void av1_fn_00375f90(void *reader);           /* checks a marker bit */
extern void av1_fn_00375fd8(void *reader, s32 count); /* skips bytes */
extern void av1_fn_00370208(void *decoder, const char *message);

static __inline__ s64 read_time(BitReader *reader) {
    u32 high, middle, low;
    av1_fn_00375f40(reader, 4);
    high = av1_fn_00375f40(reader, 3);
    av1_fn_00375f90(reader);
    middle = av1_fn_00375f40(reader, 15);
    av1_fn_00375f90(reader);
    low = av1_fn_00375f40(reader, 15);
    av1_fn_00375f90(reader);
    return ((s64)((high >> 2) & 1) << 32) | (u32)((high << 30) | (middle << 15) | low);
}

/* Reads the header of a packet and skips its contents; returns 0 when it cannot be read. */
s32 func_0036F080(void *decoder, BitReader *reader, Packet *packet) {
    FlagBits flag_bits;
    s32 size;

    packet->start = (s32)reader->position;
    flag_bits = *(const FlagBits *)(const void *)av1_g_0041d748;
    av1_fn_00375f40(reader, 24);
    packet->stream = (s64)av1_fn_00375f40(reader, 8) << 32;
    packet->length = (s32)av1_fn_00375f40(reader, 16);
    packet->show_time = packet->decode_time = -1;

    if (packet->stream != STREAM(STREAM_MAP) && packet->stream != STREAM(STREAM_PADDING) && packet->stream != STREAM(STREAM_PRIVATE_2) &&
        packet->stream != STREAM(STREAM_ECM) && packet->stream != STREAM(STREAM_EMM) && packet->stream != STREAM(STREAM_DIRECTORY) &&
        packet->stream != STREAM(STREAM_DSMCC) && packet->stream != STREAM(STREAM_H222_E)) {
        u32 times, has_clock, flags, has_extension, header_size;
        s32 start, rest, left;

        av1_fn_00375f40(reader, 2);
        packet->scrambled = (s32)av1_fn_00375f40(reader, 2);
        av1_fn_00375f40(reader, 4);
        times = av1_fn_00375f40(reader, 2);
        has_clock = av1_fn_00375f40(reader, 1);
        flags = av1_fn_00375f40(reader, 4);
        has_extension = av1_fn_00375f40(reader, 1);
        header_size = av1_fn_00375f40(reader, 8);
        start = (s32)reader->position;
        if (times & HAS_SHOW_TIME) packet->show_time = read_time(reader);
        if (times == HAS_BOTH_TIMES) packet->decode_time = read_time(reader);
        if (has_clock == 1) av1_fn_00375f40(reader, 48);
        if (flags) av1_fn_00375f40(reader, flag_bits.bits[flags]);
        if (has_extension == 1) {
            u32 has_private = av1_fn_00375f40(reader, 1);
            u32 has_pack = av1_fn_00375f40(reader, 1);
            u32 has_counter = av1_fn_00375f40(reader, 1);
            u32 has_buffer = av1_fn_00375f40(reader, 1);
            u32 has_more;
            av1_fn_00375f40(reader, 3);
            has_more = av1_fn_00375f40(reader, 1);
            if (has_private == 1) {
                av1_fn_00375f40(reader, 48);
                av1_fn_00375f40(reader, 48);
                av1_fn_00375f40(reader, 32);
            }
            if (has_pack == 1) {
                av1_fn_00370208(decoder, av1_g_0041d758);
                return 0;
            }
            if (has_counter == 1) av1_fn_00375f40(reader, 16);
            if (has_buffer == 1) av1_fn_00375f40(reader, 16);
            if (has_more == 1) {
                u32 count, i;
                av1_fn_00375f90(reader);
                count = av1_fn_00375f40(reader, 7);
                for (i = 0; i < count; i++) av1_fn_00375f40(reader, 8);
            }
        }
        rest = (s32)header_size - (s32)((reader->position - start) >> 3);
        if (rest) av1_fn_00375fd8(reader, rest);
        left = packet->length - (s32)header_size - 3;
        packet->data_size = left;
        packet->data = (s32)reader->position;
        if (packet->stream == STREAM(STREAM_PRIVATE_1)) {
            packet->stream |= av1_fn_00375f40(reader, 32);
            left -= 4;
        }
        if (left) av1_fn_00375fd8(reader, left);
    } else if (packet->stream == STREAM(STREAM_MAP) || packet->stream == STREAM(STREAM_PRIVATE_2) || packet->stream == STREAM(STREAM_ECM) ||
               packet->stream == STREAM(STREAM_EMM) || packet->stream == STREAM(STREAM_DIRECTORY) || packet->stream == STREAM(STREAM_DSMCC) ||
               packet->stream == STREAM(STREAM_H222_E)) {
        size = packet->length;
        if (packet->stream == STREAM(STREAM_PRIVATE_2)) {
            packet->stream |= av1_fn_00375f40(reader, 32);
            size -= 4;
        }
        if (size) av1_fn_00375fd8(reader, size);
    } else if (packet->stream == STREAM(STREAM_PADDING)) {
        if (packet->length) av1_fn_00375fd8(reader, packet->length);
    }
    return 1;
}
