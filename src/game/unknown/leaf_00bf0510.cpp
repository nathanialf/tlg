/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bf03a0.cpp, leaf_00bf0500.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bf03a0(void *, const Name &name);
void FUN_00bf0500(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationRootMot */
extern Type00503fb0 *D_58b6868; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x58b6968 (guard 0x58b6960)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &animationRootMotName() /* derived name */
{
    static Name D_58b6968("AnimationRootMot", false);
    return D_58b6968;
}

/* derived names: the named values of "linMotion", "ignoreLinMotion", "rotMotion", "ignoreRotMotion": guarded static tables (0x58b6878, guard 0x58b6870, vtable 0x16c73a8; 0x58b68b8, guard 0x58b68b0, vtable 0x16c73a8; 0x58b68f8, guard 0x58b68f0, vtable 0x16c73f0; 0x58b6930, guard 0x58b6928, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73a8 &linMotionNames058b6878() /* derived name */
{
    static Object016c73a8 D_58b6878;
    return D_58b6878;
}

inline Object016c73a8 &ignoreLinMotionNames058b68b8() /* derived name */
{
    static Object016c73a8 D_58b68b8;
    return D_58b68b8;
}

inline Object016c73f0 &rotMotionNames058b68f8() /* derived name */
{
    static Object016c73f0 D_58b68f8;
    return D_58b68f8;
}

inline Object016c73f0 &ignoreRotMotionNames058b6930() /* derived name */
{
    static Object016c73f0 D_58b6930;
    return D_58b6930;
}

/* derived names: the registration of the class "AnimationRootMot" under "BhvNode" (0x40 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "linMotion" at +0x28 (kind 0x0, on the table linMotionNames); "ignoreLinMotion" at +0x2c (kind
 * 0x0, on the table ignoreLinMotionNames); "rotMotion" at +0x30 (kind 0x0, on the table
 * rotMotionNames); "ignoreRotMotion" at +0x34 (kind 0x0, on the table ignoreRotMotionNames); "in"
 * at +0x38 (kind 0xc); then the registry's entry (0xbf17ad) */
void FUN_00bf0510(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6868) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &linMotionTable = linMotionNames058b6878();
        if (linMotionTable.size() == 0) {
            linMotionTable.add(Name("None"), 0);
            linMotionTable.add(Name("XYZ"), 1);
            linMotionTable.add(Name("XZ"), 2);
            linMotionTable.add(Name("Y"), 3);
        }
        Object016c73a8 &ignoreLinMotionTable = ignoreLinMotionNames058b68b8();
        if (ignoreLinMotionTable.size() == 0) {
            ignoreLinMotionTable.add(Name("None"), 0);
            ignoreLinMotionTable.add(Name("XYZ"), 1);
            ignoreLinMotionTable.add(Name("XZ"), 2);
            ignoreLinMotionTable.add(Name("Y"), 3);
        }
        Object016c73f0 &rotMotionTable = rotMotionNames058b68f8();
        if (rotMotionTable.size() == 0) {
            rotMotionTable.add(Name("None"), 0);
            rotMotionTable.add(Name("XYZ"), 1);
            rotMotionTable.add(Name("Y"), 2);
        }
        Object016c73f0 &ignoreRotMotionTable = ignoreRotMotionNames058b6930();
        if (ignoreRotMotionTable.size() == 0) {
            ignoreRotMotionTable.add(Name("None"), 0);
            ignoreRotMotionTable.add(Name("XYZ"), 1);
            ignoreRotMotionTable.add(Name("Y"), 2);
        }
        field.setNamed(0x0, 0x0, &linMotionTable, Name("linMotion", false), 0x28);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ignoreLinMotionTable, Name("ignoreLinMotion", false), 0x2c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &rotMotionTable, Name("rotMotion", false), 0x30);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ignoreRotMotionTable, Name("ignoreRotMotion", false), 0x34);
        fields.push(field);
        field.set(0xc, 0x0, Name("in", false), bhvNodeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_58b6868 = FUN_00cbb0e0(D_5945a38, animationRootMotName(), bhvNodeName().index, 0x40,
                                 &fields, flags, create ? create : FUN_00bf03a0,
                                 destroy ? destroy : FUN_00bf0500, 0, 0);
    }
    D_16dc090 = saved;
}
