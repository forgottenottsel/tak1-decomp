/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 command[4];
    s32 state;
    s32 self;
    s32 number;     /* 0x18 */
    void *client;   /* 0x1c */
    u32 function;   /* 0x20 */
    s32 pad24[7];
} Packet;

typedef struct {
    s32 id;
    void *(*function)(s32 number, void *data, s32 size);
    void *buffer;   /* 0x08 */
    s32 size;       /* 0x0c: of the data that came */
    s32 pad10[3];
    void *client;   /* 0x1c */
    s32 packet;     /* 0x20: where the caller expects the answer */
    s32 number;     /* 0x24: of the function called */
    s32 reply;      /* 0x28: where the caller expects the result */
    s32 reply_size; /* 0x2c */
    s32 answered;   /* 0x30: whether the caller wants to know of the end */
    u32 state;      /* 0x34 */
} Server;

/* One block for the copier between the two processors. */
typedef struct {
    s32 from; /* addresses */
    s32 to;
    s32 size;
    s32 flags;
} Transfer;

#define ANSWER 0x80000008U
#define CALL 0x8000000aU
#define NUMBERED 4

extern u8 av1_g_0045c180[]; /* state of remote calls */
extern void av1_fn_0038d900(void *at, s32 size); /* writes the data cache back */
extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* and on */
extern void *av1_fn_0038dc70(void *rpc, u32 index); /* a certain packet */
extern void *av1_fn_0038dc40(void *rpc);            /* the next one */
extern s32 av1_fn_0038d758(u32 command, void *packet, s32 size, void *from, s32 to, s32 n);
extern s32 av1_fn_0038b820(void *list, s32 n);

/* Runs the function that was called of a server and sends its result back. */
void func_0038E520(void *arg) {
    Server *server = (Server *)arg;
    Transfer list[2];
    Packet *packet;
    void *result;
    s32 size = 0;
    s32 count;
    s32 i;
    s32 sent;

    result = server->function(server->number, server->buffer, server->size);
    if (result) size = server->reply_size;
    if (server->size > 0) av1_fn_0038d900(server->buffer, server->size);
    if (size > 0) av1_fn_0038d900(result, size);
    av1_fn_00390218();
    if (server->state & NUMBERED) packet = (Packet *)av1_fn_0038dc70(av1_g_0045c180, server->state >> 16);
    else packet = (Packet *)av1_fn_0038dc40(av1_g_0045c180);
    av1_fn_00390260();
    packet->client = server->client;
    packet->function = CALL;
    if (server->answered) {
        while (av1_fn_0038d758(ANSWER, packet, sizeof(Packet), result, server->reply, size) == 0) {
        }
        return;
    }
    packet->number = 0;
    packet->state = 0;
    count = 0;
    if (size > 0) {
        list[count].from = PS2_ADDR(result);
        list[count].to = server->reply;
        list[count].size = size;
        list[count].flags = 0;
        count++;
    }
    list[count].from = PS2_ADDR(packet);
    list[count].to = server->packet;
    list[count].size = sizeof(Packet);
    list[count].flags = 0;
    count++;
    do {
        sent = av1_fn_0038b820(list, count);
        if (sent == 0) {
            for (i = 0x100000; --i != -1;) { /* waits before the next try */
            }
        }
    } while (sent == 0);
}
