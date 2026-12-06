/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the script C function "Sound_GetContainingVolumes2" (its
 * usage "Sound_GetContainingVolumes2(ent_name)"; FUN_00a44ab0's registration
 * through FUN_00c87e30, lea at 0xa44b5c): the scene node the first
 * argument's name names (of the type at 0x5939080 or one derived from it)
 * is handed to FUN_00a50350 with the second argument as an int when two are
 * given, else 1; then, under the lock of the volumes found (+0x5be8 of the
 * object the pointer at 0x5827b50 holds, 16 bytes each), a table of tables
 * { volume = the volume's name, tag = the name its slot 16 gives, alpha =
 * the entry's float } indexed from 1 is pushed; an empty table for no such
 * node. One result. The types are not traced beyond these fields. */
class Volume00a44fa0 /* derived name */
{
  public:
    virtual void slot0();      /* derived name; not traced */
    virtual void slot1();      /* derived name; not traced */
    virtual void slot2();      /* derived name; not traced */
    virtual void slot3();      /* derived name; not traced */
    virtual void slot4();      /* derived name; not traced */
    virtual void slot5();      /* derived name; not traced */
    virtual void slot6();      /* derived name; not traced */
    virtual void slot7();      /* derived name; not traced */
    virtual void slot8();      /* derived name; not traced */
    virtual void slot9();      /* derived name; not traced */
    virtual void slot10();     /* derived name; not traced */
    virtual void slot11();     /* derived name; not traced */
    virtual void slot12();     /* derived name; not traced */
    virtual void slot13();     /* derived name; not traced */
    virtual void slot14();     /* derived name; not traced */
    virtual void slot15();     /* derived name; not traced */
    virtual const Name &tag(); /* derived name; slot 16 */

    u8 unknown8[0x4];
    Name name; /* +0xc */
};

struct VolumeEntry00a44fa0 { /* derived name */
    Volume00a44fa0 *volume;  /* +0x0 */
    float alpha;             /* +0x8 */
};

struct Object05827b50 { /* derived name */
    u8 unknown0[0x5be8];
    Array01343a80<VolumeEntry00a44fa0> volumes; /* +0x5be8 */
};

extern Object05827b50 *D_5827b50;
extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */

/* derived name: finds the volumes that hold the node; not traced */
void FUN_00a50350(Object016b85e0 *node, int mode);

// NONMATCHING: (module probe) the lock's wait loop copies the exchange's flags in the base (`pushfq; pop rax; push rax; popfq`, docs/DECISIONS.md D88's open class); around it the name's index is kept in a frame slot and ecx by the base, in r15 by the build. The table's body is the base's.
int FUN_00a44fa0(lua_State *state) /* derived name */
{
    int count = argumentCount(state);
    Name name = nameArgument(state, 1);
    if (Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080)) {
        int mode = count == 2 ? int(toNumber(state, 2)) : 1;
        FUN_00a50350(node, mode);
        D_5827b50->volumes.lock.lock();
        FUN_00d91880(state, D_5827b50->volumes.size(), 0);
        for (unsigned i = 0; i < D_5827b50->volumes.size(); ++i) {
            pushNumber(state, int(i + 1));
            FUN_00d91880(state, 0, 3);
            pushString(state, "volume");
            pushString(state, D_5827b50->volumes.at(i).volume->name.string());
            setTable(state);
            pushString(state, "tag");
            pushString(state, D_5827b50->volumes.at(i).volume->tag().string());
            setTable(state);
            pushString(state, "alpha");
            pushNumber(state, D_5827b50->volumes.at(i).alpha);
            setTable(state);
            setTable(state);
        }
        D_5827b50->volumes.lock.unlock();
    } else {
        FUN_00d91880(state, 0, 0);
    }
    return 1;
}
