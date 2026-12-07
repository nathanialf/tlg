/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00c9c8d0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b8d40.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16b53f8 (config/vtables.derived.base.txt; stored also by FUN_00b1f8c0):
 * it stores the vtable, runs 0x134f620, the destructor of its member at
 * +0x58 (which frees the pointers in the array at +0x0 of that member counted
 * by the int at +0x8), written as a free function on that record, and runs
 * its base's destructor FUN_00ca38f0 as a tail call. FUN_01392750, slot 1, is
 * the deleting one. FUN_00ca38f0 stores its own class's vtable (0x16b8d40,
 * unnamed) first: the base destructor, its row named for it (D15). The
 * destructor is the class's key function, so this file
 * emits the vtable. */

class Object01392720 : public Object016b8d40 /* derived name */
{
  public:
    virtual ~Object01392720();

    /* slot 12 */
    virtual void slot12(float step);

  private:
    Object0134f620 unknown58; /* +0x58: the objects whose vector it moves */
    /* +0x70: the float it moves among their vectors' lanes, a vector index
     * times four plus the lane */
    unsigned component70;
    float speed74; /* +0x74: units per unit of the step */
    float low78;   /* +0x78: the range the float wraps around in, when it */
    float high7c;  /* +0x7c: is not empty */
};

Object01392720::~Object01392720() {}

// NONMATCHING: 416 bytes against 367 (round 1501C, two compiles): the frame, the unswitched loops over
// the range test, the wrap and the call are the base's; left: the base copies the vector with one
// unaligned 16-byte load (`vmovups xmm0, [rax+r14]; vmovaps [rbp-0x40], xmm0`, the SLP form of a
// copy field by field) where this build moves four ints, and it reads low and high (+0x78, +0x7c)
// before the step's product
/* derived names: while the object is on (+0x50), moves the one float of
 * each held object's vector by the step times the speed, wrapped into
 * [low, high) when the range is not empty, and sets the vector back
 * (FUN_00c9c8d0); an object whose array is too short is passed over */
void Object01392720::slot12(float step)
{
    if (!unknown50)
        return;
    const unsigned index = component70 / 4;
    const unsigned lane = component70 % 4;
    const float delta = step * speed74;
    const float low = low78;
    const float high = high7c;
    const float range = high - low;
    for (Ref00503fb0<Object016b9108> &held : unknown58) {
        Object00c9c8d0 *object = static_cast<Object00c9c8d0 *>(held.get());
        if (index >= object->values.size())
            continue;
        Float4A value(object->values[index]);
        float moved = delta + (&value.x)[lane];
        if (range > 0.0f) {
            if (moved >= high)
                moved -= range;
            else if (moved < low)
                moved += range;
        }
        (&value.x)[lane] = moved;
        FUN_00c9c8d0(object, index, value);
    }
}
