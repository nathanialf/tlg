/* src/include/tlg_game_node0139c910.h: the node FUN_0139c910 numbers with
 * the nodes linked below it and FUN_00b65b10 parts from the nodes its
 * sockets are joined to, a sprite of the sheet (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NODE0139C910_H
#define TLG_GAME_NODE0139C910_H

#include "tlg_game_sprite00b659c0.h"

struct Node0139c910; /* derived name */

/* derived names: a socket of the node, 0x48 bytes: in state 2 it is
 * joined to the socket at +0x8 (the socket +0x18 of the node at +0x10);
 * its position at +0x40 (FUN_00b66730) */
struct Socket0139c910 {          /* derived name */
    int state;                   /* +0x0 */
    u8 unknown4[0x4];            /* not traced */
    Socket0139c910 *otherSocket; /* +0x8 */
    Node0139c910 *other;         /* +0x10 */
    int otherIndex;              /* +0x18 */
    bool joined;                 /* +0x1c */
    u8 unknown1d[0x3];           /* not traced */
    float unknown20;             /* +0x20: 2 once parted */
    float unknown24;             /* +0x24: 1 once parted */
    Point0139c660 previous;      /* +0x28: the point at +0x38 kept when the socket parts */
    Point0139c660 placed;        /* +0x30: the point under the node's placement (FUN_0139cba0) */
    Point0139c660 current;       /* +0x38: the origin once parted */
    Point0139c660 position;      /* +0x40 */
};

/* derived names: the end of a socket, 20 bytes (FUN_0139c970 reads its
 * state first): state 1 made 3 when the socket joins, 2 once joined */
struct End0139c910 {        /* derived name */
    int state;              /* +0x0 */
    int socket;             /* +0x4: its index, set when it is given back */
    Point0139c660 position; /* +0x8 */
    int unknown10;          /* +0x10 */
};

/* derived names: the sprite's id at +0x8 is -1 after FUN_00b659b0 and
 * FUN_00b65b10 */
struct Node0139c910 : Sprite00b659c0 { /* derived name */

    /* socket `index` joined to socket `otherIndex` of `node`, and the
     * link counted (FUN_00b66730, once from each side) */
    void join(int index, Node0139c910 *node, int otherIndex) /* derived name */
    {
        Socket0139c910 &socket = sockets[index];
        socket.state = 2;
        socket.otherSocket = &node->sockets[otherIndex];
        socket.other = node;
        socket.otherIndex = otherIndex;
        socket.joined = true;
        linkedNodes[linkCount] = node;
        linkedSockets[linkCount] = &socket;
        if (ends[index].state == 1) {
            ends[index].state = 3;
            ends[index].unknown10 = 0;
        }
        ++linkCount;
        --unknowne0;
    }

    bool joined;     /* +0xde */
    int unknowne0;   /* +0xe0: 0 once parted from all */
    int linkCount;   /* +0xe4 */
    int endCount;    /* +0xe8 */
    float unknownec; /* +0xec: 2 when a socket parts */
    float radius;    /* +0xf0 */
    u8 unknownf4[0x4];
    Socket0139c910 sockets[8]; /* +0xf8 */
    End0139c910 ends[8];       /* +0x338 */
    u8 unknown3d8[0x8];
    unsigned shape; /* +0x3e0: the row of D_5834fe0 its ends are placed from */
    u8 unknown3e4[0x4];
    Socket0139c910 *linkedSockets[4]; /* +0x3e8 */
    Node0139c910 *linkedNodes[4];     /* +0x408 */
    End0139c910 *joinedEnds[5];       /* +0x428 */
    int unknown450;                   /* +0x450 */
    u8 unknown454[0x4];
    float unknown458; /* +0x458: twice +0x45c on a restart (FUN_00b66bf0) */
    float unknown45c; /* +0x45c */
    u8 unknown460[0x10];
    int unknown470; /* +0x470 */
};

/* derived name: the points of the ends of each shape of node, eight to a
 * row, before the node's placement (FUN_0139c970) */
extern Point0139c660 D_5834fe0[][8];

/* the socket parted and its end given back (leaf_0139c970.cpp) */
void FUN_0139c970(Node0139c910 *node, int index); /* derived name */

/* the int at +0x450 set to value in the node and below it (leaf_0139c910.cpp) */
void FUN_0139c910(Node0139c910 *node, int value); /* derived name */

#endif
