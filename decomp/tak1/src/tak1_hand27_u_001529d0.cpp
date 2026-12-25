#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

extern "C" {
extern u8 av1_g_0042cf10[]; /* the level file */
extern const u8 av1_g_00421b50[]; /* "phase" */
extern s32 av1_gp_00421628;       /* the program */
extern s32 av1_fn_001238f8(void *saved, const void *name); /* a number in the saved game */
extern s32 av1_fn_001525f8(s32 record);                    /* makes the actor a record describes */
extern void av1_fn_00152578(void *kinds, s32 record);
extern void av1_fn_001532d8(void *self, s32 actor);
extern s32 av1_fn_001536d8(void *self, s32 id); /* how many actors have this id */
extern s32 av1_fn_00153750(void *self, s32 id);
extern s32 av1_fn_00153ac8(s32 record, s32 a1, s32 a2);
extern void av1_fn_0021d2b8(void *memory); /* operator delete[] */
extern void av1_fn_002aceb0(void);
extern s32 av1_fn_0030b8d0(void *file, const void *name); /* opens it */
extern void av1_fn_0030b8f0(void *file);
extern void av1_fn_0030b8f8(void *file, const void *name);
extern s32 av1_fn_0030b9a0(void *file); /* its first record */
extern s32 av1_fn_0030b9d0(void *file); /* its next one */
extern void av1_fn_0030ba28(void *file, s32 actor);
extern s32 av1_fn_00326fe8(s32 actor, s32 a1);
extern void av1_fn_00327090(s32 actor);
extern void av1_fn_003270b0(s32 actor);
extern void av1_fn_00380c84(void *to, const void *from, s32 size); /* memcpy */
extern void av1_fn_00380d34(void *to, const void *from, s32 size); /* memmove */
extern void av1_fn_00380e38(void *to, s32 value, s32 size);        /* memset */
}

/* The file a level's actors are read from. */
struct LevelFile {
    s32 position;        /* 0x00: how far it has been read */
    u8 pad04[4];
    u8 is_quiet;         /* 0x08 */

    s32 now() const { return position; }
};
#define FILE_OF_LEVEL ((LevelFile *)av1_g_0042cf10)

/* An actor of the level, and how far the file moved on in each step of making it. */
struct Entry {
    s32 actor;           /* 0x00 */
    s32 record;          /* 0x04 */
    s32 before[3];       /* 0x08 */
    s32 passed[4];       /* 0x14 */
};

/* Lists copy what is in them byte by byte. */
struct OPENTAK_MAY_ALIAS EntryBytes { u8 bytes[sizeof(Entry)]; };

class EntryList {
public:
    EntryList(s32 size, s32 more) {
        items = PS2_ADDR(PS2_NEW u8[size * (s32)sizeof(Entry)]);
        count = 0;
        capacity = size;
        growth = more;
        is_cleared = 0;
        unk11 = 0;
    }
    s32 length() const { return count; }
    /* The entry at that place; -1 is the last one. */
    Entry *at(s32 i) const {
        if (i < 0) i = count - 1;
        else if (i >= count) return 0;
        return (Entry *)PS2_PTR(items) + i;
    }
    void insert(s32 i, const Entry &entry) {
        if (count == capacity) {
            s32 old_size = capacity * (s32)sizeof(Entry);
            s32 size = (capacity + growth) * (s32)sizeof(Entry);
            s32 memory = PS2_ADDR(PS2_NEW u8[size]);
            if (memory == 0) return;
            if (items) {
                av1_fn_00380c84(PS2_PTR(memory), PS2_PTR(items), old_size);
                if (items) av1_fn_0021d2b8(PS2_PTR(items));
            }
            capacity += growth;
            items = memory;
            if (is_cleared) av1_fn_00380e38((u8 *)PS2_PTR(memory) + old_size, 0, size - old_size);
        }
        Entry *place = (Entry *)PS2_PTR(items) + i;
        s32 after = count - i;
        if (after != 0) av1_fn_00380d34(place + 1, place, after * (s32)sizeof(Entry));
        *(EntryBytes *)place = *(const EntryBytes *)&entry;
        count++;
    }
    void add(const Entry &entry) { insert(count, entry); }
    void remove(s32 i) {
        if (i < 0) i = count - 1;
        else if (i >= count) return;
        Entry *place = (Entry *)PS2_PTR(items) + i;
        s32 next = i + 1;
        s32 after = count - next;
        if (after > 0) av1_fn_00380d34(place, place + 1, after * (s32)sizeof(Entry));
        count--;
        if (is_cleared) av1_fn_00380e38((Entry *)PS2_PTR(items) + count, 0, sizeof(Entry));
    }

private:
    s32 items;           /* 0x00 */
    s32 count;           /* 0x04 */
    s32 capacity;        /* 0x08 */
    s32 growth;          /* 0x0c */
    u8 is_cleared;       /* 0x10 */
    u8 unk11;
};

/* A set of object kinds, one bit for each kind. */
class Kinds {
public:
    Kinds() {}
    Kinds(const Kinds &other) : bits(other.bits) {}
    Kinds &operator|=(const Kinds &other) { bits |= other.bits; return *this; }

private:
    s32 bits;
};

struct Method { s16 delta; s16 index; s32 fn; };
struct ActorTable {
    u8 pad000[0x38];
    Method destroy;      /* 0x038 */
    u8 pad040[0x128];
    Method load;         /* 0x168 */
    Method start;        /* 0x170 */
};
struct Scene { u8 pad00[4]; u8 flags; };
struct Body { u8 pad00[0xfc]; s32 scene; };
struct Actor {
    u8 pad000[0x10];
    Kinds kinds;         /* 0x010 */
    u8 pad014[0x1c];
    s32 table;           /* 0x030 */
    u8 pad034[0x70];
    s32 body;            /* 0x0a4 */
    u8 pad0a8[0x3e8];
    u8 in_phase[8];      /* 0x490: whether it takes part in each phase of the game */

    const ActorTable *methods() const { return (const ActorTable *)PS2_PTR(table); }
    Scene *scene() const { return (Scene *)PS2_PTR(((const Body *)PS2_PTR(body))->scene); }
    s32 load() { return PS2_CALLFN(s32, (void *), methods()->load.fn)((u8 *)this + methods()->load.delta); }
    void start() { PS2_CALLFN(s32, (void *), methods()->start.fn)((u8 *)this + methods()->start.delta); }
    void destroy() { PS2_CALLFN(void, (void *, s32), methods()->destroy.fn)((u8 *)this + methods()->destroy.delta, 3); }
};
#define ACTOR(address) ((Actor *)PS2_PTR(address))

enum { FIRST_KIND = 0xad, SECOND_KIND = 0xb2, IS_MOVING = 2 };

class Level {
public:
    s32 load(const void *name);

private:
    EntryList *all() const { return (EntryList *)PS2_PTR(entries); }
    s32 count_of(s32 id) { return av1_fn_001536d8(this, id) + av1_fn_00153750(this, id); }

    s32 entries;         /* 0x00: EntryList */
    u8 has_begun;        /* 0x04 */
    s32 wanted;          /* 0x08: how many there are of two ids */
};

/* Makes all actors of a level: loads each of them, then starts them, then drops those that are not in this phase. */
inline s32 Level::load(const void *name) {
    s32 record, phase, i;
    s32 actor;
    Entry entry;
    entries = PS2_ADDR(PS2_NEW EntryList(0x80, 0x80));
    if (!av1_fn_0030b8d0(FILE_OF_LEVEL, name)) return 0;
    has_begun = FILE_OF_LEVEL->now() != 0;
    phase = av1_fn_001238f8(PS2_PTR(av1_gp_00421628 + 0x104), av1_g_00421b50);
    FILE_OF_LEVEL->is_quiet = 0;
    for (record = av1_fn_0030b9a0(FILE_OF_LEVEL); record != 0; record = av1_fn_0030b9d0(FILE_OF_LEVEL)) {
        Kinds kinds;
        s32 is_loaded;
        av1_fn_002aceb0();
        if (av1_fn_00153ac8(record, 0, 0)) continue;
        entry.record = record;
        actor = av1_fn_001525f8(record);
        if (!actor) continue;
        av1_fn_0030ba28(FILE_OF_LEVEL, actor);
        is_loaded = ACTOR(actor)->load();
        av1_fn_00152578(&kinds, record);
        ACTOR(actor)->kinds |= kinds;
        if (is_loaded) {
            entry.actor = actor;
            entry.passed[0] = FILE_OF_LEVEL->now() - entry.record;
            all()->add(entry);
        } else {
            ACTOR(actor)->destroy();
        }
    }
    FILE_OF_LEVEL->is_quiet = 1;
    av1_fn_0030b8f0(FILE_OF_LEVEL);
    for (i = 0; i < all()->length(); i++) av1_fn_001532d8(this, all()->at(i)->actor);
    FILE_OF_LEVEL->is_quiet = 0;
    for (i = 0; i < all()->length(); i++) {
        av1_fn_002aceb0();
        actor = all()->at(i)->actor;
        all()->at(i)->before[0] = FILE_OF_LEVEL->now();
        av1_fn_00326fe8(actor, 0);
        if (ACTOR(actor)->scene()) {
            ACTOR(actor)->scene()->flags |= IS_MOVING;
            av1_fn_003270b0(actor);
            ACTOR(actor)->scene()->flags &= (u8)~IS_MOVING;
        }
        all()->at(i)->passed[1] = FILE_OF_LEVEL->now() - all()->at(i)->before[0];
    }
    FILE_OF_LEVEL->is_quiet = 0;
    for (i = 0; i < all()->length(); i++) {
        av1_fn_002aceb0();
        actor = all()->at(i)->actor;
        all()->at(i)->before[1] = FILE_OF_LEVEL->now();
        if (ACTOR(actor)->scene()) av1_fn_00327090(actor);
        all()->at(i)->passed[2] = FILE_OF_LEVEL->now() - all()->at(i)->before[1];
    }
    FILE_OF_LEVEL->is_quiet = 0;
    for (i = 0; i < all()->length(); i++) {
        av1_fn_002aceb0();
        actor = all()->at(i)->actor;
        all()->at(i)->before[2] = FILE_OF_LEVEL->now();
        ACTOR(actor)->start();
        all()->at(i)->passed[3] = FILE_OF_LEVEL->now() - all()->at(i)->before[2];
    }
    FILE_OF_LEVEL->is_quiet = 1;
    av1_fn_0030b8f8(FILE_OF_LEVEL, name);
    wanted = count_of(FIRST_KIND);
    wanted += count_of(SECOND_KIND);
    for (i = 0; i < all()->length(); i++) {
        av1_fn_002aceb0();
        actor = all()->at(i)->actor;
        if (!ACTOR(actor)->in_phase[phase]) {
            if (actor) ACTOR(actor)->destroy();
            all()->remove(i);
            i--;
        }
    }
    return 1;
}

extern "C" s32 func_001529D0(Level *self, const void *name) { return self->load(name); }
