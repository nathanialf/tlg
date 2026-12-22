/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_registertype.h"

/* derived names: the creator and the deleter of the class
 * (leaf_00cffd90.cpp, leaf_00cffed0.cpp) */
Object016b9108 *FUN_00cffd90(void *, const Name &);
void FUN_00cffed0(Object00cb65f0 *object);

/* the registered type of PS4TaskManager */
extern Type00503fb0 *D_5946db8; /* derived name */

/* derived name: the task manager, held (func_00d6dbf0.cpp) */
extern AtomicRef0045c470<Object016b9108> D_5989c10;

/* derived names: the guarded statics of the class's name and of its
 * parent's (0x5946dc8, its guard at 0x5946dc0; 0x5946dd8, its guard at
 * 0x5946dd0), each registered with Name's destructor 0x1331800 */
inline const Name &ps4TaskManagerName() /* derived name */
{
    static Name D_5946dc8("PS4TaskManager", false);
    return D_5946dc8;
}

inline const Name &taskManagerName() /* derived name */
{
    static Name D_5946dd8("TaskManager", false);
    return D_5946dd8;
}

/* derived names: the task manager made (called once, by FUN_00c32940 at
 * 0xc33572, which keeps the result at +0x50 of its object): the class "PS4TaskManager" is
 * registered under "TaskManager" (0x1c0 bytes, no field: the local array
 * locked and given back empty) unless it is already, on the heap of the
 * table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0); then an object of it is made under the empty name and held
 * at 0x5989c10 in place of the one before. */
Object016b9108 *FUN_00cffee0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946db8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5946db8 = FUN_00cbb0e0(D_5945a38, ps4TaskManagerName(), taskManagerName().index, 0x1c0,
                                 &fields, 0x100, FUN_00cffd90, FUN_00cffed0, 0, 0);
    }
    D_16dc090 = saved;
    Object016b9108 *made = FUN_00cbc5a0(D_5945a38, D_5946db8, Name(), 0);
    D_5989c10.set(made);
    return D_5989c10.get();
}
