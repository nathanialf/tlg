/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived name (leaf_00f0a310.cpp): whose values a variable is read and
 * written in; its fields are not traced */
struct Scope00f0ab60 {
    u8 unknown0[0x8];
};
struct Object00efb0a0; /* derived name (leaf_00f0a310.cpp) */

int FUN_00f0a310(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id, void *unknown,
                 float value);                                          /* derived name */
int FUN_00f0a6f0(u32 id, const char *name, void *unknown, float value); /* derived name */

/* derived names: values written by index, each with its bit set in two
 * masks (one of them cleared where they are read, the other where they are
 * applied: not traced) */
struct Values00ef0050 { /* derived name */
    u32 dirty[2];       /* +0x0 */
    u32 changed[2];     /* +0x8 */
    float values[1];    /* +0x10: as many as the index reaches (not traced) */

    /* derived name: the value of `index` set and its bit raised in both
     * masks */
    void set(u32 index, float value)
    {
        values[index] = value;
        const u32 word = index >> 5;
        const u32 bit = index & 31;
        dirty[word] = (dirty[word] & ~(1u << bit)) | (1u << bit);
        changed[word] = (changed[word] & ~(1u << bit)) | (1u << bit);
    }
};

/* derived names: a track of the player, 0x130 bytes, its values at +0x1c */
struct Track00ef0050 { /* derived name */
    u8 unknown0[0x1c];
    Values00ef0050 values; /* +0x1c */
    u8 unknown30[0x130 - 0x30];
};

struct Node00ef0050; /* derived name */

/* derived name: the link of a node, the next node at +0x10 */
struct Link00ef0050 { /* derived name */
    u8 unknown0[0x10];
    Node00ef0050 *next; /* +0x10 */
};

/* derived names: a node of the player's list, its id at +0x42 and its
 * values at +0x100 */
struct Node00ef0050 { /* derived name */
    u8 unknown0[0x8];
    Link00ef0050 *link; /* +0x8 */
    u8 unknown10[0x42 - 0x10];
    u16 id; /* +0x42 */
    u8 unknown44[0x100 - 0x44];
    Values00ef0050 values; /* +0x100 */
};

struct List00ef0050 { /* derived name */
    u8 unknown0[0x10];
    Node00ef0050 *first; /* +0x10 */
};

/* derived name: the owner of a player, the scope its variables are written
 * in at +0x4f0 */
struct Owner00ef0050 { /* derived name */
    u8 unknown0[0x4f0];
    Scope00f0ab60 scope; /* +0x4f0 */
};

/* derived names: the player whose parameters FUN_00ef0050 sets */
struct Player00ef0050 {   /* derived name */
    Owner00ef0050 *owner; /* +0x0 */
    u8 unknown8[0xa0 - 0x8];
    Object00efb0a0 *object; /* +0xa0 */
    u8 unknownA8[0x458 - 0xa8];
    float levels[8]; /* +0x458 */
    u8 unknown478[0x4d0 - 0x478];
    List00ef0050 *nodes; /* +0x4d0 */
    u8 unknown4d8[0x4f8 - 0x4d8];
    Track00ef0050 *tracks; /* +0x4f8 */
    u8 unknown500[0x968 - 0x500];
    u32 silent[1]; /* +0x968: a bit for each index whose value is 0 (not traced further) */
};

/* derived name: the levels at +0x5c of the object at 0x5a8e0a8 */
struct Bus05a8e0a8 { /* derived name */
    u8 unknown0[0x5c];
    float levels[32]; /* +0x5c */
};

extern Bus05a8e0a8 *D_5a8e0a8;

/* derived names: a parameter of the player set by its kind's letter: 'B'
 * and 'C' a value of the track of the id's low byte, 'D' and 'E' one of the
 * node whose id is the id's low half (the index the id's high half for
 * both), 'P' and 'Q' by the id's third byte (2 a global variable by its
 * id, 4 one of the player's eight levels, 5 one of the 32 levels of the
 * object at 0x5a8e0a8, else a variable of the player's object in its
 * owner's scope), 'R' and 'S' the id's bit raised when the value is 0 */
// NONMATCHING: 414 bytes for 416, all arms equal but the order of the third byte's tests: the
// base tests 2 first (`mov ecx, edx; and ecx, 0xff0000; cmp ecx, 0x20000; je`, then 4, then 5), the
// build 5, 4, then 2 with the id's own register; an if chain gives the same
void FUN_00ef0050(Player00ef0050 *player, int kind, u32 id, float value) /* derived name */
{
    switch (kind) {
    case 'B':
    case 'C':
        player->tracks[id & 0xff].values.set(id >> 16, value);
        break;
    case 'D':
    case 'E':
        for (Node00ef0050 *node = player->nodes->first; node; node = node->link->next) {
            if (node->id == (u16)id) {
                node->values.set(id >> 16, value);
                break;
            }
        }
        break;
    case 'P':
    case 'Q': {
        const u32 index = id & 0xffff;
        switch (id & 0xff0000) {
        case 0x20000:
            FUN_00f0a6f0(index, 0, 0, value);
            break;
        case 0x40000:
            if (index < 8)
                player->levels[index] = value;
            break;
        case 0x50000:
            if (index < 32)
                D_5a8e0a8->levels[index] = value;
            break;
        default:
            FUN_00f0a310(&player->owner->scope, player->object, index, 0, value);
            break;
        }
        break;
    }
    case 'R':
    case 'S': {
        const u32 word = id >> 5;
        const u32 bit = id & 31;
        player->silent[word] =
            (player->silent[word] & ~(1u << bit)) | ((u32)(value == 0.0f) << bit);
        break;
    }
    }
}
