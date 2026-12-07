/* src/include/tlg_game_charactercontrollerext.h: the component classes
 * whose types register as "ControllerExt" and "CharacterControllerExt"
 * (game region; docs/TARGETS.md). The class and field names in quotes are
 * the registrations' strings; every other name here is derived. */
#ifndef TLG_GAME_CHARACTERCONTROLLEREXT_H
#define TLG_GAME_CHARACTERCONTROLLEREXT_H

#include <stddef.h>

#include "tlg_game_node.h"

/* FUN_006e0b10 registers it (FUN_00cbb0e0 at 0x6e10c7: the name
 * "ControllerExt", the parent "EntityExt", the size 0x48) with the field
 * records "controllerName" at +0x34 and "HasFocus" +0x38; its last bytes
 * are not traced (the derived class below puts its first field at +0x44) */
struct ControllerExt : Component00503fb0 {
    u8 unknown34[0x10];
};

/* the class of the type D_58143e0 points to: FUN_007b3320 registers it
 * (FUN_00cbb0e0 at 0x7c3ca7: the name "CharacterControllerExt", the parent
 * "ControllerExt", the size 0xb0) with the field records
 * "CharacterControllerFlags" at +0x44, "Type" +0x48, "Mode" +0x4c,
 * "ProxyCommands" +0x50, "RequestControlCommands" +0x68, "ControlCommands"
 * +0x80, "CallLuaCommandLine" +0x98 and "DebugRequestControlCommand" +0x9c */
struct CharacterControllerExt : ControllerExt {
    u8 unknown44[0x8];
    /* +0x4c: "Mode", the index of a name (FUN_00645500 compares it with a
     * name's) */
    unsigned nameIndex4c;
    u8 unknown50[0x60];
};

static_assert(sizeof(ControllerExt) == 0x48 &&
                  offsetof(CharacterControllerExt, nameIndex4c) == 0x4c &&
                  sizeof(CharacterControllerExt) == 0xb0,
              "CharacterControllerExt");

#endif
