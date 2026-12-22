/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_game_links002e1b30.h"
#include "tlg_game_node.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a79b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016cb1a0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00ad11a0.cpp) */
extern Type00503fb0 *D_57fd498; /* derived name: Object016abb00's type (leaf_005abd00.cpp) */

/* derived names: the node handed to the record with a name and a value
 * (0x505 bytes, not written); the same with a value of 0 (0x154 bytes, not
 * written; leaf_003f18f0.cpp declares it) */
void FUN_00aaa750(Links00aabe40 *record, Object016b85e0 *node, const Name *name, float value,
                  float scale, float offset, int index, int unknown7, int unknown8);
void FUN_00aaac60(void *owner, Object016b85e0 *node, const Name *name, int unknown3,
                  float unknown4);

/* derived names: an entry of the object's names by slot: the name, 4 bytes
 * not traced */
struct Slot004070b0 { /* derived name */
    Name name;        /* +0x0 */
    u8 padding4[0x4];
};

/* derived names: FUN_004070b0's object, called by FUN_003fd0a0 for slots
 * 0 and 1 and more; only the fields read here are traced */
struct Owner004070b0 { /* derived name */
    u8 unknown0[0x28];
    Name name28; /* +0x28: the name the record is given */
    u8 unknown2c[0x24];
    Name name50; /* +0x50: the inner table's key of the value handed on */
    Name name54; /* +0x54: the inner table's key of the value stored */
    u8 unknown58[0x8];
    Object016b9108 *object60; /* +0x60: its name names the node */
    u8 unknown68[0x8];
    unsigned slot70; /* +0x70: the slot last chosen */
    u8 padding74[0x4];
    Slot004070b0 slots78[0x5]; /* +0x78 */
};

static_assert(offsetof(Object003319f0, kind48) == 0x48, "Object003319f0::kind48");
static_assert(offsetof(Object003319f0, record) == 0x138, "Object003319f0::record");
static_assert(sizeof(Object016abb00) == 0x1ea0, "Object016abb00");
static_assert(sizeof(InnerEntry013481a0) == 0x18, "InnerEntry013481a0");

/* derived name: the node the object's name names given to the context's
 * record; the slot's table of the context's kind, from the world's object
 * at +0x8b8, gives an inner table; its value under the name at +0x50 goes
 * with the node to the record, the slot is kept, and its value under the
 * name at +0x54 is stored in the context's node's Object016abb00 */
// NONMATCHING: 767 bytes for 815 in a mini with func_00503fb0.cpp (round 1406B). Both lookups of
// a value's address are NameTable::findValue (the address formed in the search's found exit,
// `add rax, 8; mov r13, rax`), equal to the base's; the mini reads the thread's flag through
// __tls_get_addr (a call) and with it the record and the name's address at +0x28 are formed at
// their calls where the base forms them first and spills them (`sub rsp, 0x28`). Next: the
// module (--module).
void FUN_004070b0(Owner004070b0 *self, Object003319f0 *context, unsigned slot) /* derived name */
{
    const Type00503fb0 *nodeType = D_5939080;
    if (Object016b85e0 *node = findNamed<Object016b85e0>(self->object60->name, nodeType))
        FUN_00aaac60(context->record, node, &self->name28, 1, 0.0f);
    NameTable<Entry013481a0, 256> *tables =
        D_57c9390->world38->object8b8->tablesOf(context->kind48);
    NameTable<InnerEntry013481a0, 24> **inner = tables->findValue(self->slots78[slot].name.index);
    const float value = (*inner)->find(self->name50.index)->value;
    if (Object016b85e0 *node = findNamed<Object016b85e0>(self->object60->name, nodeType))
        FUN_00aaa750(context->record, node, &self->name28, value, -1.0f, 0.0f, -1, 0, 1);
    self->slot70 = slot;
    float *value54 = (*inner)->findValue(self->name54.index);
    Object016abb00 *object = static_cast<Object016abb00 *>(
        static_cast<Object016b9108 *>(context->unknown28->component(D_57fd498)));
    object->state1ce0.value28 = *value54;
    object->state1ce0.state24 = 1;
}
