/* src/include/tlg_game_soldiersetups004a9d30.h: the soldiers' setup
 * parameters by their names (game region; docs/TARGETS.md), filled by the
 * script C function "Soldier_SetupSoldierSetupParams" (FUN_00467610, its body
 * FUN_004a8e50). The other names here are derived. */
#ifndef TLG_GAME_SOLDIERSETUPS004A9D30_H
#define TLG_GAME_SOLDIERSETUPS004A9D30_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* an entry, 0x18 bytes: the hash at +0x0 (the name's index), the name at
 * +0x4, the reference of the parameters at +0x8 (the 0x58-byte object
 * FUN_004a8e50 makes, the vtable at 0x16cae20), the bucket's next entry at
 * +0x10 */
struct SoldierSetup004a9d30 {          /* derived name */
    u32 hash;                          /* +0x0 */
    Name name;                         /* +0x4 */
    Ref00503fb0<Object016b9108> value; /* +0x8 */
    SoldierSetup004a9d30 *next;        /* +0x10 */
};

/* the parameters by their names, 64 buckets */
struct SoldierSetups004a9d30 : NameTable<SoldierSetup004a9d30, 64> { /* derived name */
    /* the parameters of a name set, the entry looked for by its hash alone
     * (`cmp [rcx], ebx` at 0x4a9d6d); called twice by FUN_004a8e50 */
    void setParameters(const Name &name, unsigned hash,
                       Ref00503fb0<Object016b9108> value); /* derived name */
};

#endif
