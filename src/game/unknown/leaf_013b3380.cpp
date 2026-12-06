/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb7d0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x16b9a30
 * (config/vtables.derived.base.txt, stored by FUN_00cf2bb0 FUN_013b3380 FUN_013b3430), derived from
 * Object016cb7d0 (the class whose destructor is 0x13671a0): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced only where its destructor FUN_013b3380 tears them
 * down (the counted reference at +0x100); the rest are not traced. */
/* derived names: the component of the type the pointer at 0x5948180 holds,
 * as slot 8 below reads it: the component's flag byte at +0x3a and its int
 * at +0x40 */
struct Component05948180 : Component00503fb0 /* derived name */
{};

extern Type00503fb0 *D_5948180;

class Object016b9a30 : public Object016cb7d0 /* derived name */
{
  public:
    virtual ~Object016b9a30();
    /* slot 5: 0xcf54b0; not traced */
    virtual int FUN_000058a0();
    /* slot 7: 0xcf5530 (it calls Object00ced570's slot 7 first) */
    virtual void FUN_001af750();
    /* slot 8 */
    virtual void slot8();

  private:
    u8 unknown78[0x28];
    u8 flagsa0; /* +0xa0: bit 5 lets slot 7 follow the source at +0x68 */
    u8 unknowna1[0xb];
    int unknownac; /* +0xac: slot 7 hands the node's components whether it is set */
    u8 unknownb0[0x50];
    /* +0x100: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held100;
    u8 unknown108[0x8];
    Float4A position110; /* +0x110: the node's position, copied by slot 7 */
    Float4A rotation120; /* +0x120: the node's rotation, copied by slot 7 */
};

/* derived names: the object of kind 6 (+0xb0) the reference at +0x68 may
 * hold: a table at +0xc8 whose entries (0x40 bytes each, at +0x70) it
 * indexes by its +0xd4 */
struct Entry00cf5530 { /* derived name */
    u8 unknown0[0x34];
    int value; /* +0x34 */
    u8 unknown38[0x8];
};

struct Table00cf5530 { /* derived name */
    u8 unknown0[0x70];
    Entry00cf5530 *entries; /* +0x70 */
};

class Source00cf5530 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x8c];
    int kind; /* +0xb0 */
    u8 unknownb4[0x14];
    Table00cf5530 *table; /* +0xc8 */
    u8 unknownd0[0x4];
    unsigned index; /* +0xd4 */
};

struct Setting00cf5b00 { /* derived name */
    int enabled;         /* +0x0 */
};

void FUN_00cf5b00(Object016b85e0 *node,
                  const Setting00cf5b00 *setting); /* derived name; leaf_00cf5b00.cpp */

/* Object00ced570's slot 7 (0xcebe40), written so far as a function of its
 * object (leaf_00cebe40.cpp); its header names the slot after the base's
 * empty one, so a qualified call would reach 0x1af750 */
void FUN_00cebe40(Object016b9108 *node); /* derived name */

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_013671a0 runs as a tail call. FUN_013b3430, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b9a30::~Object016b9a30() {}

/* derived name: slot 8: the first component of the node at +0x28 (the
 * pointer slot 6 of Object01343880 sets) whose type
 * is the one the pointer at 0x5948180 holds or derives from it (the node's
 * reader count not taken): its flag 2 at +0x3a cleared and its int at +0x40
 * set to 1 where it is 0. */
void Object016b9a30::slot8()
{
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    const Type00503fb0 *type = D_5948180;
    Component00503fb0 *found = 0;
    for (unsigned i = 0; i < node->componentCount; ++i) {
        if (::isKindOf(node->componentAt(i)->type, type)) {
            found = node->componentAt(i);
            break;
        }
    }
    if (found) {
        Component05948180 *component = static_cast<Component05948180 *>(found);
        component->flags3a &= ~2;
        if (component->unknown40 == 0)
            component->unknown40 = 1;
    }
}

/* derived name: slot 7: the base's slot 7 first; with bit 5 of +0xa0, a
 * source of kind 6 at +0x68 gives +0x5c the value of its entry, or, with no
 * entries, is let go (+0x58 cleared, flag bit 0 set) and the slot ends;
 * then the node's position and rotation copied, and its components given
 * the flag +0xac when it is set */
// NONMATCHING: 51/100 single-unit, 390 bytes for 374: the setting at -0x30 where the base has it at -0x2c
// beside the guard; the reference's emptying peels its first exchange (the null test after it threaded
// away on the known source, where the base enters the loop at the exchange and tests); the thread flag
// read through __tls_get_addr single-unit (initial-exec in the base)
void Object016b9a30::FUN_001af750()
{
    FUN_00cebe40(this);
    Source00cf5530 *source = static_cast<Source00cf5530 *>(held68.get());
    if (source && source->kind == 6 && (flagsa0 & 0x20)) {
        Entry00cf5530 *entries = source->table->entries;
        if (!entries) {
            held68.clear();
            unknown58 = 0;
            flags |= 1;
            return;
        }
        setUnknown5c(entries[source->index].value);
    }
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    position110 = node->position;
    rotation120 = node->rotation;
    Setting00cf5b00 setting;
    setting.enabled = unknownac != 0;
    if (setting.enabled)
        FUN_00cf5b00(node, &setting);
}
