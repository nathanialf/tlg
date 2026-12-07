/* src/include/tlg_game_charactercontrollerext.h: the component classes
 * whose types register as "ControllerExt" and "CharacterControllerExt"
 * (game region; docs/TARGETS.md). The class and field names in quotes are
 * the registrations' strings; every other name here is derived. */
#ifndef TLG_GAME_CHARACTERCONTROLLEREXT_H
#define TLG_GAME_CHARACTERCONTROLLEREXT_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* FUN_006e0b10 registers it (FUN_00cbb0e0 at 0x6e10c7: the name
 * "ControllerExt", the parent "EntityExt", the size 0x48) with the field
 * records "controllerName" at +0x34 and "HasFocus" +0x38; +0x3c to +0x44
 * are not traced, and the derived class below puts its first field at
 * +0x44, in this one's tail padding */
struct ControllerExt : Component00503fb0 {
    Name controllerName; /* +0x34: "controllerName" */
    int hasFocus;        /* +0x38: "HasFocus" (record kind 0) */
    u8 unknown3c[0x8];
};

/* the class of the type D_58143e0 points to: FUN_007b3320 registers it
 * (FUN_00cbb0e0 at 0x7c3ca7: the name "CharacterControllerExt", the parent
 * "ControllerExt", the size 0xb0) with the field records named in quotes
 * below; the three arrays are arrays of names (record kind 0xa with the
 * array bit) */
struct CharacterControllerExt : ControllerExt {
    unsigned characterControllerFlags; /* +0x44: "CharacterControllerFlags" */
    Name type;                         /* +0x48: "Type" */
    /* +0x4c: "Mode" (FUN_00645500 compares its index with a name's) */
    Name mode;
    Array05943280<Name> proxyCommands;          /* +0x50: "ProxyCommands" */
    Array05943280<Name> requestControlCommands; /* +0x68: "RequestControlCommands" */
    Array05943280<Name> controlCommands;        /* +0x80: "ControlCommands" */
    Name callLuaCommandLine;                    /* +0x98: "CallLuaCommandLine" */
    Name debugRequestControlCommand;            /* +0x9c: "DebugRequestControlCommand" */
    Name missionCommand;                        /* +0xa0: "MissionCommand" */
    Name missionTransitionTo;                   /* +0xa4: "MissionTransitionTo" */
    /* +0xa8: "DemoGraphName", emptied by FUN_007f4cd0 when the node's other
     * component is not in the table's list */
    Name demoGraphName;
};

static_assert(offsetof(ControllerExt, hasFocus) == 0x38 && sizeof(ControllerExt) == 0x48 &&
                  offsetof(CharacterControllerExt, characterControllerFlags) == 0x44 &&
                  offsetof(CharacterControllerExt, mode) == 0x4c &&
                  offsetof(CharacterControllerExt, proxyCommands) == 0x50 &&
                  offsetof(CharacterControllerExt, controlCommands) == 0x80 &&
                  offsetof(CharacterControllerExt, callLuaCommandLine) == 0x98 &&
                  offsetof(CharacterControllerExt, demoGraphName) == 0xa8 &&
                  sizeof(CharacterControllerExt) == 0xb0,
              "CharacterControllerExt");

#endif
