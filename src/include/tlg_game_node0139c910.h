/* src/include/tlg_game_node0139c910.h: the node FUN_0139c910 numbers with
 * the nodes linked below it and FUN_00b65b10 parts from the nodes its
 * sockets are joined to (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_NODE0139C910_H
#define TLG_GAME_NODE0139C910_H

#include "tlg_types.h"

struct Node0139c910; /* derived name */

/* derived names: a link of the node (the pointers from +0x3e8), its node
 * at +0x10 */
struct Link0139c910 { /* derived name */
    u8 unknown0[0x10];
    Node0139c910 *node; /* +0x10 */
};

/* derived names: a socket of the node, 0x48 bytes: in state 2 it is
 * joined to the socket at +0x18 of the node at +0x10 */
struct Socket0139c910 {  /* derived name */
    int state;           /* +0x0 */
    u8 unknown4[0xc];    /* not traced */
    Node0139c910 *other; /* +0x10 */
    int otherSocket;     /* +0x18 */
    u8 unknown1c[0x2c];  /* not traced */
};

struct Node0139c910 { /* derived name */
    u8 unknown0[0x8];
    int unknown8; /* +0x8: -1 after FUN_00b659b0 and FUN_00b65b10 */
    u8 unknownc[0xde - 0xc];
    bool joined;   /* +0xde */
    int unknowne0; /* +0xe0 */
    int linkCount; /* +0xe4 */
    u8 unknowne8[0xf8 - 0xe8];
    Socket0139c910 sockets[8]; /* +0xf8 */
    u8 unknown338[0x3e8 - 0x338];
    Link0139c910 *links[13]; /* +0x3e8, up to +0x450 */
    int unknown450;          /* +0x450 */
};

/* the socket parted (FUN_0139c970: its state at +0x338 + 20 * socket read
 * first); not traced */
void FUN_0139c970(Node0139c910 *node, int socket); /* derived name */

/* the int at +0x450 set to value in the node and below it (leaf_0139c910.cpp) */
void FUN_0139c910(Node0139c910 *node, int value); /* derived name */

#endif
