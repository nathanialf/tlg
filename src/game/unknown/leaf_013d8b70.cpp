/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_object016d3d88.h"
#include "tlg_game_object016d3dd0.h"
#include "tlg_math.h"

/* The three classes whose vtables FUN_00f71bc0 stores: Object016d3dd0,
 * Object016d3d88 and the class derived from it that holds two of the
 * first. One file: the derived class's destructor (0x13d9d50) has the other
 * two in line, and all are in one run of the executable (0x13d8b70 to
 * 0x13da0c0). */

/* derived name: the complete destructor of the class whose vtable is at
 * 0x16d3dd0 (tlg_game_object016d3dd0.h): it stores the vtable, runs the
 * class's FUN_013d8be0 on the object, then releases the heap block it owns
 * at +0x8 (tlg_game_block.h). FUN_013d9060, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016d3dd0::~Object016d3dd0()
{
    FUN_013d8be0();
    FUN_00ebf3f0(block8);
}

/* derived names: an array of a fixed size, its elements and then their count:
 * FUN_00f71bc0 stores a 2 behind each of the three in Object016bfc70, at
 * +0x78, +0xc0 and +0xf0 (0xf74f06, 0xf74f9e, 0xf74fb5), and the next one
 * starts at its own elements' alignment */
template <class T, int N> struct FixedArray013d9d50 { /* derived name */
    T data[N];                                        /* +0x0 */
    int count;                                        /* +N * sizeof(T) */
};

/* derived names: the class whose vtable is at 0x16bfc70
 * (config/vtables.derived.base.txt, stored by FUN_00f71bc0 and its two
 * destructors), derived from Object016d3d88: slot 2 is its own
 * (FUN_013d90d0), slot 3 the base's, slot 4 its own (declared; its body is
 * not written here), slots 5 and 6 the base's. Its destructor is the implicit
 * one: the deleting one (FUN_013d9ec0) holds the body (0x13d9ec0 to
 * 0x13da003), over the limit of a destructor written out. FUN_013d9d50, the
 * complete one, destroys the array at +0x80, its two elements last first (the
 * array's address held: `mov r14, rbx; sub r14, -0x80` before the first
 * call), then the base. Slot 2 is the key function, so this file emits the vtable. */
class Object016bfc70 : public Object016d3d88 /* derived name */
{
  public:
    virtual void slot2(); /* derived name: FUN_013d90d0 */
    virtual void slot4(); /* derived name; FUN_00f7d610, not traced */

  private:
    /* each element of the first and the third set to zero with the second's of
     * the same index (slot 2) */
    FixedArray013d9d50<int, 2> unknown70;            /* +0x70 */
    FixedArray013d9d50<Object016d3dd0, 2> members80; /* +0x80 */
    FixedArray013d9d50<Float4A, 2> unknownd0;        /* +0xd0 */
};

/* FUN_013d90d0: the base's slot 2, then each element at +0x80 run through its
 * FUN_013d8be0, its int and its vector set to zero */
void Object016bfc70::slot2()
{
    Object016d3d88::slot2();
    members80.data[0].FUN_013d8be0();
    unknown70.data[0] = 0;
    unknownd0.data[0].set(0.0f, 0.0f, 0.0f, 0.0f);
    members80.data[1].FUN_013d8be0();
    unknown70.data[1] = 0;
    unknownd0.data[1].set(0.0f, 0.0f, 0.0f, 0.0f);
}

/* derived name: the complete destructor (slot 0 of 0x16d3d88): the body is
 * empty; the Name at +0x30 is released, then the block at +0x18.
 * FUN_013da0c0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016d3d88::~Object016d3d88() {}
