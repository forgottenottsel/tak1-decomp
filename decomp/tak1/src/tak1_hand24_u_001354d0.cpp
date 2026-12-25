#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0010cd80(s32 a0, s32 a1);
extern void av1_fn_0013dbc8(void *session);
extern void av1_fn_001404a0(s32 a0);
extern void av1_fn_00151910(void *self, s32 flags);
extern void av1_fn_00152960(void *self, s32 flags);
extern void av1_fn_001537e0(void *self, s32 flags);
extern void av1_fn_0020c6b8(void *self, s32 flags);
extern void av1_fn_0021d068(s32 a0);
extern void av1_fn_0021d2b8(void *memory); /* frees memory */
extern void av1_fn_0021fd58(s32 a0, s32 a1);
extern void av1_fn_0022bdd0(s32 a0);
extern void av1_fn_002327a0(void *self, s32 flags);
extern void av1_fn_00233558(s32 a0);
extern void av1_fn_0025d850(void *self, s32 flags);
extern void av1_fn_002676c0(void *a0);
extern void av1_fn_002678e8(void *self, s32 flags);
extern void av1_fn_00267a30(s32 a0);
extern void av1_fn_0026a7c8(void *self, s32 flags);
extern void av1_fn_0026a8b0(s32 a0);
extern void av1_fn_0026acf8(void *self, s32 flags);
extern void av1_fn_0026c9f8(void *self, s32 flags);
extern void av1_fn_0026cbc0(s32 a0);
extern void av1_fn_0026fde0(void *self, s32 flags);
extern void av1_fn_00272a70(void *self, s32 flags);
extern void av1_fn_00272b98(void *list, void *item);
extern void av1_fn_00273e10(void *self, s32 flags);
extern void av1_fn_00274308(s32 a0);
extern void av1_fn_002757c8(void);
extern void av1_fn_00287050(s32 a0);
extern void av1_fn_0028d930(s32 a0);
extern void av1_fn_0028f870(void *a0);
extern void av1_fn_00297d98(void *a0);
extern void av1_fn_002a1538(void *a0);
extern void av1_fn_002c3688(void *self, s32 flags);
extern void av1_fn_002c40f0(void *a0);
extern void av1_fn_002c4888(void *a0, s32 a1);
extern void av1_fn_002c5950(void *self, s32 flags);
extern void av1_fn_002d2be8(void);
extern void av1_fn_002f1628(void *self, s32 flags);
extern void av1_fn_002f18d8(s32 a0);
extern void av1_fn_002f4510(void *self, s32 flags);
extern void av1_fn_002f4a50(void *self, s32 flags);
extern void av1_fn_002f4aa8(s32 a0);
extern void av1_fn_002fdb80(void *a0);
extern void av1_fn_00335148(void);
extern void av1_fn_00349b00(s32 a0);
extern u8 av1_g_00404130[];
extern u8 av1_g_00404150[];
extern u8 av1_g_00408da8[];
extern u8 av1_g_00408eb0[];
extern u8 av1_g_00408ee8[];
extern u8 av1_g_0040e020[];
extern u8 av1_g_00413f88[];
extern s32 av1_g_00421f38;
extern s32 av1_gp_00421628;
extern s32 av1_g_0042820c;
extern s32 av1_g_004283ac;
extern s32 av1_g_0042861c;
extern s32 av1_g_00428724;
extern s32 av1_g_00428c14;
extern s32 av1_g_00429030;
extern s32 av1_g_00429034;
extern s32 av1_g_00429040;
extern s32 av1_g_004290bc;
extern u8 av1_g_0042966c;
extern s32 av1_g_00429fc4;
extern s32 av1_g_0042a028;
extern s32 av1_g_0042ac60;
extern s32 av1_g_0042ad84;
extern s32 av1_g_0042ae88;
extern s32 av1_g_0042ae8c;
extern s32 av1_g_0042b988;
extern s32 av1_g_0042cca4;
extern u8 av1_g_00437708[];
extern u8 av1_g_00440c20[];
extern u8 av1_g_00440c58[];
extern u8 av1_g_00444290[];
extern u8 av1_g_00444350[];
extern u8 av1_g_00446140[];
}

enum { PLAYERS = 2, DESTROY_ONLY = 0, DESTROY_MEMBER = 2, DESTROY_AND_FREE = 3 };

/* An entry of a class table. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    Method type_info; /* 0x00 */
    Method destroy;   /* 0x08 */
    Method close;     /* 0x10 */
} ObjectTable;

/* Destroys an object through its class table. */
static __inline__ void destroy(void *object, s32 table, s32 flags) {
    const Method *method = &((const ObjectTable *)PS2_PTR(table))->destroy;
    PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)object + method->delta, flags);
}

/* Calls the second method of an object's class table. */
static __inline__ void close_object(void *object, s32 table) {
    const Method *method = &((const ObjectTable *)PS2_PTR(table))->close;
    PS2_CALLFN(void, (void *), method->fn)((u8 *)object + method->delta);
}

/* Destroys and frees an object with its own destructor, if there is one. */
template <void (*DESTRUCTOR)(void *self, s32 flags)> static __inline__ void delete_with(s32 address) {
    if (address != 0) DESTRUCTOR(PS2_PTR(address), DESTROY_AND_FREE);
}

/* An object known only by where it keeps its class table. */
template <s32 TABLE_AT> class Owned {
    u8 pad_00[TABLE_AT];
public:
    s32 table;
};

/* Destroys and frees an object, if there is one. */
template <s32 TABLE_AT> static __inline__ void delete_object(s32 address) {
    Owned<TABLE_AT> *object = (Owned<TABLE_AT> *)PS2_PTR(address);
    if (object != 0) destroy(object, object->table, DESTROY_AND_FREE);
}

/* One player's part of the session; its class table destroys it. */
template <s32 SIZE> class PlayerPart {
    u8 pad_00[0xc];
    s32 table;      /* 0x0c */
    u8 pad_10[SIZE - 0x10];
public:
    ~PlayerPart() { destroy(this, table, DESTROY_ONLY); }
};

/* Built on two classes with their own tables; the last destructor to run leaves its table behind. */
class Part1af0Base {
    u8 pad_00[0x80];
protected:
    s32 table;
public:
    ~Part1af0Base() { table = PS2_ADDR(av1_g_00408eb0); }
};
class Part1af0Head : public Part1af0Base {
    u8 pad_84[4];
public:
    ~Part1af0Head() { table = PS2_ADDR(av1_g_0040e020); }
};
class Part1af0 : public Part1af0Head {
    u8 pad_88[0x68];
};

class PoolItem {
    u8 pad_00[0x270];
public:
    ~PoolItem() {}
};

class Part1ab4 { u8 pad_00[0x3c]; public: ~Part1ab4() { av1_fn_00272a70(this, DESTROY_MEMBER); } };
class Part1a60 { u8 pad_00[0x54]; public: ~Part1a60() { av1_fn_0026acf8(this, DESTROY_MEMBER); } };
class Part19e0 { u8 pad_00[0x80]; public: ~Part19e0() { av1_fn_0026fde0(this, DESTROY_MEMBER); } };
class Part14b8 { u8 pad_00[0x28]; public: ~Part14b8() { av1_fn_002f4510(this, DESTROY_MEMBER); } };
class Part14a4 { u8 pad_00[0x14]; public: ~Part14a4() { av1_fn_002f4a50(this, DESTROY_MEMBER); } };
class Part3a4 { u8 pad_00[0x1100]; public: ~Part3a4() { av1_fn_002327a0(this, DESTROY_MEMBER); } };
class Timer { u8 pad_00[8]; public: ~Timer() { av1_fn_00151910(this, DESTROY_MEMBER); } };

/* The same: two classes, each with a table. */
class Part280Base {
protected:
    s32 table;
public:
    ~Part280Base() { table = PS2_ADDR(av1_g_00408da8); }
};
class Part280 : public Part280Base {
    u8 pad_04[0x120];
public:
    ~Part280() { table = PS2_ADDR(av1_g_00413f88); }
};

/* An entry of a doubly linked list. */
class ListItem {
public:
    s32 previous; /* 0x00 */
    s32 next;     /* 0x04 */
    s32 table;    /* 0x08 */
};

/* A doubly linked list that deletes its items when it owns them. */
class List {
    s32 first;    /* 0x00 */
    s32 last;     /* 0x04 */
    u8 owned;     /* 0x08 */
    s32 count;    /* 0x0c */
public:
    bool is_empty() const { return first == 0; }
    bool owns_items() const { return owned != 0; }
    bool is_last(const ListItem *item) const { return last == PS2_ADDR(item); }
    void clear() {
        while (!is_empty()) {
            ListItem *item = (ListItem *)PS2_PTR(first);
            first = item->next;
            if (is_last(item)) {
                last = item->previous;
            } else {
                ((ListItem *)PS2_PTR(item->next))->previous = item->previous;
            }
            if (owns_items()) {
                if (item != 0) destroy(item, item->table, DESTROY_AND_FREE);
            } else {
                item->previous = 0;
                item->next = 0;
            }
            count--;
        }
    }
    ~List() {
        if (owns_items()) clear();
    }
};

/* The class every screen is built on. */
class Screen {
protected:
    s32 table;
public:
    ~Screen() { table = PS2_ADDR(av1_g_00408ee8); }
};

/* Receives events; its table is the last word. */
class EventSource {
    u8 pad_00[0x18];
protected:
    s32 events_table; /* 0x18 */
public:
    ~EventSource() { av1_fn_002c3688(this, DESTROY_ONLY); }
};

class Fonts {
    u8 pad_00[0x77ada];
public:
    u8 busy; /* 0x77ada */
};

class Game {
public:
    u8 pad_00[0x51dc];
    s32 unk_51dc; /* 0x51dc */
    s32 unk_51e0; /* 0x51e0 */
};

/* A running game: the level, its players and everything that is drawn for them. */
class Session : public Screen, public EventSource {
    Timer timer;            /* 0x0020 */
    u8 pad_0028[4];
    s32 object_2c;          /* 0x002c */
    u8 pad_0030[0x230];
    s32 loaded[2];          /* 0x0260 */
    u32 loaded_count;       /* 0x0268 */
    u8 pad_026c[0x14];
    Part280 part_0280;
    Part3a4 part_03a4;
    Part14a4 part_14a4;
    Part14b8 part_14b8;
    List items;             /* 0x14e0 */
    PoolItem pool_items[PLAYERS];
    u8 pad_19d0[0x10];
    Part19e0 part_19e0;
    Part1a60 part_1a60;
    Part1ab4 part_1ab4;
    Part1af0 parts_1af0[PLAYERS];
    PlayerPart<0x460> parts_1cd0[PLAYERS]; /* 0x1cd0 */
    PlayerPart<0x70> parts_2590[PLAYERS]; /* 0x2590 */
    PlayerPart<0x40> parts_2670[PLAYERS]; /* 0x2670 */
    PlayerPart<0x200> parts_26f0[PLAYERS]; /* 0x26f0 */
    PlayerPart<0x50> parts_2af0[PLAYERS]; /* 0x2af0 */
    PlayerPart<0x30> parts_2b90[PLAYERS]; /* 0x2b90 */
    PlayerPart<0x60> parts_2bf0[PLAYERS]; /* 0x2bf0 */
    PlayerPart<0x80> parts_2cb0[PLAYERS]; /* 0x2cb0 */
    PlayerPart<0x60> parts_2db0[PLAYERS]; /* 0x2db0 */
    PlayerPart<0x30> parts_2e70[PLAYERS]; /* 0x2e70 */
    PlayerPart<0x2a0> parts_2ed0[PLAYERS]; /* 0x2ed0 */
    PlayerPart<0x80> parts_3410[PLAYERS]; /* 0x3410 */
    PlayerPart<0x50> parts_3510[PLAYERS]; /* 0x3510 */
    PlayerPart<0x160> parts_35b0[PLAYERS]; /* 0x35b0 */
    u8 pad_3870[0x58];
    s32 pause_menu;        /* 0x38c8 */
    s32 save_menu;        /* 0x38cc */
    s32 load_menu;        /* 0x38d0 */
    s32 pad_38d4;
    s32 fonts;              /* 0x38d8 */
    u8 pad_38dc[0x40];
    s32 object_391c;        /* 0x391c */
    s32 object_3920;        /* 0x3920 */
    s32 object_3924;        /* 0x3924 */
    s32 object_3928;        /* 0x3928 */
public:
    ~Session();
};

inline Session::~Session() {
    events_table = PS2_ADDR(av1_g_00404130);
    table = PS2_ADDR(av1_g_00404150);
    av1_fn_0021d068(1);
    ((Fonts *)PS2_PTR(fonts))->busy = 0;
    av1_fn_0021fd58(0, 0);
    av1_fn_002757c8();
    av1_fn_002a1538(av1_g_00444290);
    av1_fn_0026cbc0(av1_g_00429040);
    delete_with<av1_fn_0026c9f8>(av1_g_00429040);
    av1_g_00429040 = 0;
    av1_fn_00272b98(&part_1ab4, &part_1a60);
    av1_fn_00272b98(&part_1ab4, &part_19e0);
    av1_fn_002d2be8();
    av1_fn_002fdb80(av1_g_00446140);
    av1_fn_002676c0(av1_g_00437708);
    av1_fn_0010cd80(((const Game *)PS2_PTR(av1_gp_00421628))->unk_51dc, 0);
    delete_with<av1_fn_0025d850>(av1_g_00428c14);
    av1_g_00428c14 = 0;
    delete_with<av1_fn_0020c6b8>(av1_g_0042cca4);
    av1_g_0042cca4 = 0;
    if (av1_g_004290bc != 0) {
        av1_fn_00274308(av1_g_004290bc);
        delete_with<av1_fn_00273e10>(av1_g_004290bc);
    }
    av1_g_004290bc = 0;
    delete_object<0x18>(object_391c);
    av1_fn_0022bdd0(av1_g_004283ac);
    av1_fn_002f18d8(av1_g_0042ad84);
    delete_with<av1_fn_002f1628>(av1_g_0042ad84);
    av1_g_0042ad84 = 0;
    if (object_3920 != 0) {
        av1_fn_00152960(PS2_PTR(object_3920), DESTROY_AND_FREE);
        object_3920 = 0;
    }
    if (object_3924 != 0) {
        av1_fn_001537e0(PS2_PTR(object_3924), DESTROY_AND_FREE);
        object_3924 = 0;
    }
    object_3928 = 0;
    if (object_2c != 0) {
        delete_object<0x18>(object_2c);
        object_2c = 0;
    }
    delete_with<av1_fn_002c5950>(av1_g_0042a028);
    av1_g_0042a028 = 0;
    av1_fn_00267a30(av1_g_00429030);
    delete_with<av1_fn_002678e8>(av1_g_00429030);
    av1_g_00429030 = 0;
    av1_fn_0026a8b0(av1_g_00429034);
    delete_with<av1_fn_0026a7c8>(av1_g_00429034);
    av1_g_00429034 = 0;
    av1_g_0042820c = 0;
    av1_g_00429fc4 = 0;
    av1_fn_00349b00(av1_g_0042b988);
    av1_fn_00297d98(av1_g_00440c58);
    av1_fn_0013dbc8(this);
    av1_g_0042ac60 = 0;
    av1_fn_00233558(av1_g_0042861c);
    av1_fn_002f4aa8(av1_g_0042ae8c);
    close_object(PS2_PTR(av1_g_0042ae88), ((const Owned<0x10> *)PS2_PTR(av1_g_0042ae88))->table);
    av1_g_0042861c = 0;
    av1_g_00428724 = 0;
    av1_g_0042ae8c = 0;
    av1_g_0042ae88 = 0;
    for (u32 i = 0; i < loaded_count; i++) {
        if (loaded[i] != 0) {
            s32 &entry = loaded[i];
            av1_fn_002c4888(av1_g_00444350, entry);
            av1_fn_0021d2b8(PS2_PTR(entry));
            entry = 0;
        }
    }
    av1_fn_002c40f0(av1_g_00444350);
    av1_fn_00335148();
    av1_fn_00287050(0);
    delete_object<0x1a0>(fonts);
    delete_object<0x8>(pause_menu);
    delete_object<0x1a0>(save_menu);
    delete_object<0x1a0>(load_menu);
    av1_fn_0028d930(1);
    av1_g_0042966c = 1;
    av1_g_00421f38 = 0;
    av1_fn_0028f870(av1_g_00440c20);
    av1_fn_001404a0(((const Game *)PS2_PTR(av1_gp_00421628))->unk_51e0);
}

/* Ends a session: frees what it owns, then destroys its parts; frees the session too when asked. */
extern "C" void func_001354D0(Session *self, s32 flags) {
    self->~Session();
    if (flags & 1) av1_fn_0021d2b8(self);
}
