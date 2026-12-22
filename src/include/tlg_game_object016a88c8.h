/* src/include/tlg_game_object016a88c8.h: the class whose vtable is at 0x16a88c8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A88C8_H
#define TLG_GAME_OBJECT016A88C8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134d7b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16a88c8
 * (config/vtables.derived.base.txt, stored by FUN_00351be0 FUN_00351f60), 0x110 bytes
 * (`mov edi, 0x110` before operator new in its creator FUN_00351a80),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor; its destructor FUN_00351f60 stores 0x16b9118 after its
 * own members and drops the two names at +0x10 and +0xc). The fields are
 * typed from the destructor and the constructor's stores (FUN_00351be0:
 * the arrays' allocator index and lock word at +0x10 and +0x14 of each;
 * the words at +0x28, +0x2c, +0x90 and +0xb4, the float at +0xb0, the
 * aligned value at +0x40 and the four words from +0xf0 set in its body). */
extern Type00503fb0
    *D_57cebe8; /* derived name: the class's type, registered as "CondorCmnPathTool" */

struct lua_State;

class Object016a88c8 : public Object016b9108 /* derived name */
{
  public:
    /* the object when it is of this class (its type D_57cebe8 or one
     * derived from it), else null (FUN_00358220: the walk's flag and
     * `cmovne rax, rcx` at 0x3583ed) */
    static Object016a88c8 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_57cebe8) ? static_cast<Object016a88c8 *>(object) : 0;
    }

    Object016a88c8(const Name &name); /* FUN_00351be0 */
    virtual ~Object016a88c8();        /* FUN_00351f60 */

    /* FUN_00352640: the two blocks of records from new[] at +0x68 and +0x70
     * destroyed and freed, each pointer cleared (called by the constructor,
     * the destructor and FUN_00352860, FUN_00356580, FUN_00358220) */
    void releaseEntries(); /* derived name */

    /* a script's function: the records made again for a list of names
     * (leaf_00358220.cpp) */
    friend int FUN_00358220(lua_State *state);
    /* a script's function: the edges' objects made again for a list of
     * names (leaf_00359e50.cpp) */
    friend int FUN_00359e50(lua_State *state);

  private:
    Name name24;   /* +0x24 */
    int unknown28; /* +0x28 */
    int unknown2c; /* +0x2c */
    /* +0x30: the object whose links the destructor takes out (unlinkAll) */
    AtomicRef0045c470<Object016bdb18> held30;
    Name name38;       /* +0x38 */
    Name name3c;       /* +0x3c */
    Float4A unknown40; /* +0x40: cleared with one aligned store */
    /* +0x50: the nodes; the destructor takes the links out once for each
     * node that has a component of the type at 0x5945fa0 */
    Array01343a80<Ref00503fb0<Object016b85e0>> nodes50;
    /* +0x68 and +0x70: blocks of records from new[], each record made by
     * FUN_013455b0 (0x3584a3, 0x3584f3: tlg_game_part0134af20.h's member) */
    Member013455b0 *entries68;
    Member013455b0 *entries70;
    Array01343a80<Name> names78; /* +0x78 */
    int unknown90;               /* +0x90 */
    u8 padding94[0x4];
    Array01343a80<Member013455b0> entries98; /* +0x98 */
    float unknownb0;                         /* +0xb0: 0.5; registered "raySpan" */
    int unknownb4; /* +0xb4: 3; registered "rayFilter": 1 World, 2 CondorSpaceCheck */
    Array01343a80<Object0134d7b0> objectsb8; /* +0xb8 */
    Array01343a80<Name> namesd0;             /* +0xd0 */
    u8 unknowne8[0x8];
    void *unknownf0;  /* +0xf0 */
    void *unknownf8;  /* +0xf8 */
    void *unknown100; /* +0x100 */
    void *unknown108; /* +0x108 */
};

#endif
