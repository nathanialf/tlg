/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the condor as this function reads it: its six parts at
 * +0x610 to +0x638 */
struct Condor00468500 { /* derived name */
    u8 unknown0[0x610];
    Object016b9108 *parts[6]; /* +0x610 */
};

/* derived names: the chain from the object at 0x57c9390 to the condor:
 * the record at +0x38, its record at +0x900, that one's record at +0x50
 * and the condor at its +0x20 */
struct Record00468500_50 { /* derived name */
    u8 unknown0[0x20];
    Condor00468500 *condor; /* +0x20 */
};

struct Record00468500_900 { /* derived name */
    u8 unknown0[0x50];
    Record00468500_50 *unknown50; /* +0x50 */
};

struct Record00468500_38 { /* derived name */
    u8 unknown0[0x900];
    Record00468500_900 *unknown900; /* +0x900 */
};

struct Record00468500 { /* derived name */
    u8 unknown0[0x38];
    Record00468500_38 *unknown38; /* +0x38 */
};

extern Record00468500 *D_57c9390;

/* derived names: the six parts' names */
extern Name D_57d6b14;
extern Name D_57d6b1c;
extern Name D_57d6b24;
extern Name D_57d6b2c;
extern Name D_57d6b34;
extern Name D_57d6b3c;

/* derived name: table[key] = object for the table under the stack's top */
static inline void setObjectField(lua_State *state, const Name &key, Object016b9108 *object)
{
    FUN_013aacc0(state, key.string(), key.length());
    FUN_00c89360(state, object);
    setTable(state);
}

/* the script C function "Soldier_GetCondorPartsList" (FUN_002212a0
 * registers it): a table of the condor's six parts under their names; one
 * result */
int FUN_00468500(lua_State *state) /* derived name */
{
    Condor00468500 *condor = D_57c9390->unknown38->unknown900->unknown50->condor;
    FUN_00d91880(state, 0, 6);
    Name key;
    key = D_57d6b14;
    setObjectField(state, key, condor->parts[0]);
    key = D_57d6b1c;
    setObjectField(state, key, condor->parts[1]);
    key = D_57d6b24;
    setObjectField(state, key, condor->parts[2]);
    key = D_57d6b2c;
    setObjectField(state, key, condor->parts[3]);
    key = D_57d6b34;
    setObjectField(state, key, condor->parts[4]);
    key = D_57d6b3c;
    setObjectField(state, key, condor->parts[5]);
    return 1;
}
