/* src/include/tlg_sndx_node00ede520.h: the sound runtime's node that
 * FUN_00ede520 hands a flag and a value down (game region, the sndx runtime
 * at 0xec18b0 to 0xf15220; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_NODE00EDE520_H
#define TLG_SNDX_NODE00EDE520_H

#include "tlg_types.h"

/* derived names: a sound runtime node handed a flag and a value down its
 * tree: the flag is forced on when either int at +0x248 or +0xdc is set or
 * the byte at +0x2ad is; the node's callback (+0x58 of the record at +0x90)
 * is called with them when it has one (the flag kept in a byte and passed
 * as a bool), then each child of the list at +0x10
 * of the object at +0x48 in turn, the next child (+0x10 of the child's link
 * at +0x18) read before the child is visited. The classes are not traced. */
struct Node00ede520; /* derived name */

struct Link00ede520 { /* derived name */
    u8 unknown0[0x10];
    Node00ede520 *next;
};

struct List00ede520 { /* derived name */
    List00ede520 *next;
    List00ede520 *prev; /* +0x8 */
    Node00ede520 *first;
};

struct Methods00ede520 { /* derived name */
    u8 unknown0[0x58];
    void (*unknown58)(Node00ede520 *node, bool flag, float value);
};

struct Node00ede520 { /* derived name */
    u8 unknown0[0x18];
    Link00ede520 *link; /* +0x18 */
    u8 unknown20[0x48 - 0x20];
    List00ede520 *children; /* +0x48 */
    u8 unknown50[0x90 - 0x50];
    Methods00ede520 *methods; /* +0x90 */
    u8 unknown98[0xcc - 0x98];
    u8 unknownCC[0x10]; /* +0xcc: cleared by FUN_00edcf70 */
    int unknownDC;
    u8 unknownE0[0x4];
    u8 unknownE4; /* +0xe4: copied to +0xe5 by FUN_00edcf70 */
    u8 unknownE5;
    u8 unknownE6[0x248 - 0xe6];
    int unknown248;
    u8 unknown24C[0x2ad - 0x24c];
    u8 unknown2AD;
};

void FUN_00ede520(Node00ede520 *node, bool flag, float value);
/* derived name: the node reset with every node under it (leaf_00edcf70.cpp) */
void FUN_00edcf70(Node00ede520 *node); /* derived name */

#endif
