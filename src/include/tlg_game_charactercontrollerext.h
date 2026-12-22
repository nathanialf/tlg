/* src/include/tlg_game_charactercontrollerext.h: the component classes
 * whose types register as "ControllerExt" and "CharacterControllerExt"
 * (game region; docs/TARGETS.md). The class and field names in quotes are
 * the registrations' strings; every other name here is derived. */
#ifndef TLG_GAME_CHARACTERCONTROLLEREXT_H
#define TLG_GAME_CHARACTERCONTROLLEREXT_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* FUN_006e0b10 registers it (FUN_00cbb0e0 at 0x6e10c7: the name
 * "ControllerExt", the parent "EntityExt", the size 0x48) with the field
 * records "controllerName" at +0x34 and "HasFocus" +0x38, its own fields
 * in EntityExt's tail padding. Its vtable is at 0x16c7810
 * (config/vtables.derived.base.txt, stored by the creator of the class
 * derived from it, FUN_0069b4c0, and by its destructors in
 * leaf_006e1870.cpp). An entry of two lists of its owner (the pointer at
 * 0x57c9390, its +0x28), keeping its place in each at +0x3c and +0x40 (-1
 * when it is in none); the node that holds it decides the list
 * (FUN_006e15a0). */
class ControllerExt : public Object01343880
{
  public:
    /* inlined in the creator of the class derived from it (FUN_0069b4c0,
     * 0x69b5cd to 0x69b601): EntityExt's constructor, the vptr, the name
     * and the focus cleared and both places -1 (one 16-byte store from
     * 0x15345c0), then the entry put in its owner's lists (defined with the
     * owner, tlg_game_owner006e1870.h) */
    inline ControllerExt(const Name &name);
    virtual ~ControllerExt();

    Name controllerName; /* +0x34: "controllerName" */
    int hasFocus;        /* +0x38: "HasFocus" (record kind 0) */
    int index3c;         /* +0x3c: the place in the owner's first list */
    int index40;         /* +0x40: the place in the owner's second list */
};

/* the class of the type D_58143e0 points to: FUN_007b3320 registers it
 * (FUN_00cbb0e0 at 0x7c3ca7: the name "CharacterControllerExt", the parent
 * "ControllerExt", the size 0xb0) with the field records named in quotes
 * below; the three arrays are arrays of names (record kind 0xa with the
 * array bit), each with its owner index from the thread's heap and its lock
 * free from the creator. Its vtable is at 0x16ac5b0, stored by its creator
 * FUN_0069b4c0 and its destructor FUN_0069b740 (the key function,
 * leaf_0069b740.cpp); the destructor ends with a jump to ControllerExt's,
 * FUN_006e1270. */
class CharacterControllerExt : public ControllerExt
{
  public:
    /* inlined in the creator FUN_0069b4c0 (0x69b606 to 0x69b70a): the base's
     * constructor, the vptr, the fields cleared, the three lists' capacity
     * set to 32 (FUN_01344d90, the emptying of an array of Names), then
     * bit 0 of the flags (defined with ControllerExt's, in
     * tlg_game_owner006e1870.h) */
    inline CharacterControllerExt(const Name &name);

    virtual ~CharacterControllerExt();

    /* slots 9 to 11, the class's own (0x16ac608 to 0x16ac618), named as
     * their addresses' rows name them (D15): an empty body; the requested
     * commands emptied, their block kept; and, for a time that is not zero,
     * the command asked for by hand added to the requested ones (bit 1 of
     * the flags), the line of script run (unless bit 0 is set) and the
     * requested commands copied to the current ones under their lock */
    virtual void FUN_0069bb00();
    virtual void FUN_0069bb10();
    virtual void FUN_0069bb80(float time);

    unsigned characterControllerFlags; /* +0x44: "CharacterControllerFlags" */
    Name type;                         /* +0x48: "Type" */
    /* +0x4c: "Mode" (FUN_00645500 compares its index with a name's) */
    Name mode;
    Array01343a80<Name> proxyCommands;          /* +0x50: "ProxyCommands" */
    Array01343a80<Name> requestControlCommands; /* +0x68: "RequestControlCommands" */
    Array01343a80<Name> controlCommands;        /* +0x80: "ControlCommands" */
    Name callLuaCommandLine;                    /* +0x98: "CallLuaCommandLine" */
    Name debugRequestControlCommand;            /* +0x9c: "DebugRequestControlCommand" */
    Name missionCommand;                        /* +0xa0: "MissionCommand" */
    Name missionTransitionTo;                   /* +0xa4: "MissionTransitionTo" */
    /* +0xa8: "DemoGraphName", emptied by FUN_007f4cd0 when the node's other
     * component is not in the table's list */
    Name demoGraphName;
};

static_assert(offsetof(ControllerExt, controllerName) == 0x34 &&
                  offsetof(ControllerExt, hasFocus) == 0x38 &&
                  offsetof(ControllerExt, index40) == 0x40 && sizeof(ControllerExt) == 0x48 &&
                  offsetof(CharacterControllerExt, characterControllerFlags) == 0x44 &&
                  offsetof(CharacterControllerExt, mode) == 0x4c &&
                  offsetof(CharacterControllerExt, proxyCommands) == 0x50 &&
                  offsetof(CharacterControllerExt, controlCommands) == 0x80 &&
                  offsetof(CharacterControllerExt, callLuaCommandLine) == 0x98 &&
                  offsetof(CharacterControllerExt, demoGraphName) == 0xa8 &&
                  sizeof(CharacterControllerExt) == 0xb0,
              "CharacterControllerExt");

#endif
