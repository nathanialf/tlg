/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: a structure type by its id (its low 16 bits: the base widens the
 * argument again, `movzx ecx, dx`): the structure the table
 * at an index keeps under the id (a light userdata key), its type returned
 * (the VM's structure operations, FUN_00d98d00) */
HksStructurePrototype *FUN_00dbaac0(lua_State *s, int index, int id)
{
    pushLightUserdata(s, reinterpret_cast<void *>(static_cast<u64>(static_cast<u16>(id))));
    hksi_lua_rawget(s, index);
    HksStruct *structure = static_cast<HksStruct *>(toPointer(s, -1));
    HksStructurePrototype *type = structure->type;
    pop(s, 1);
    return type;
}
