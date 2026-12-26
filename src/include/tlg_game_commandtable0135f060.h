/* src/include/tlg_game_commandtable0135f060.h: the commands a character's proxy keeps by name (game
 * region; docs/TARGETS.md), found by FUN_0135f060 and run by the character's step. */
#ifndef TLG_GAME_COMMANDTABLE0135F060_H
#define TLG_GAME_COMMANDTABLE0135F060_H

#include "tlg_game_characteranimationext.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_math.h"

/* derived names: what a command is handed, on the step's stack (0x722e1c to 0x722e55): the
 * character, its animation's association, the time, and the turn and the move it may change */
struct ProxyDelta0135f060 {                      /* derived name */
    CharacterProxyExt *character;                /* +0x0 */
    const AnimationAssociationData *association; /* +0x8 */
    float elapsed;                               /* +0x10 */
    Quaternion rotDelta;                         /* +0x20 */
    Float4A posDelta;                            /* +0x30 */
};

/* derived names: a command of the table. Its slots 3 and 4 are handed the record too, by
 * FUN_00719c40: slot 3 of every command of the table (0x71c17a), slot 4 of each the controller
 * names (0x71c222); what they do is not read */
class Command0135f060 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual void slot3(ProxyDelta0135f060 &delta);  /* derived name */
    virtual void slot4(ProxyDelta0135f060 &delta);  /* derived name */
    virtual void change(ProxyDelta0135f060 &delta); /* derived name: slot 5 (0x722ee1) */
};

/* derived names: an entry of the table's buckets, as FUN_00719c40 walks them (0x71c170 to
 * 0x71c17d): the command at +0x10, the next at +0x18; the 0x10 bytes ahead are not read (the
 * shape is Entry00c1c9f0's, tlg_game_member00c1c9f0.h). INFERRED: that the command is held by a
 * plain pointer (the walk only reads it) */
struct CommandEntry0135f060 { /* derived name */
    u8 unknown0[0x10];
    Command0135f060 *command;   /* +0x10 */
    CommandEntry0135f060 *next; /* +0x18 */
};

/* derived names: a table of commands kept by name, 128 buckets from +0x8 (`mov rbx, [r13 +
 * r14*8 + 0xf0]` under `cmp r14, 0x80` in FUN_00719c40, the table at +0xe8), its count at +0x408
 * (FUN_0135f060 tests it before it hashes the name with lookup3) */
struct CommandTable0135f060 { /* derived name */
    u8 unknown0[0x8];
    CommandEntry0135f060 *buckets[0x80]; /* +0x8 */
    int count;                           /* +0x408 */
};

/* derived name: the command of a name handed back through a reference;
 * answers whether there was one */
int FUN_0135f060(CommandTable0135f060 *table, const char *name,
                 Ref00503fb0<Command0135f060> *found); /* derived name */

#endif
