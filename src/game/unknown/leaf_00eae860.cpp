/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"

/* derived names: a class over the physics object of
 * tlg_game_object00eb2af0.h whose vtable's address point is 0x16be7d0
 * (slot 0 the empty destructor 0x13cc9e0, leaf_013cc9e0.cpp; slot 6, its
 * pointer at 0x16be800, is FUN_00eae860), holding the transform of its body
 * at +0x50 */
class Object016be7d0 : public Object00eb2af0 /* derived name */
{
  public:
    virtual int updateValid(const Argument00eb2af0 *argument);

  private:
    u8 unknown40[0x10];
    hkTransform transform; /* +0x50 */
};

/* derived names: slot 6: the base's (the valid flag at +0x3c updated, 0
 * below the count), then 0 without a body; with one, its transform when that
 * is usable (hkTransform::FUN_00010ce0), else the identity with a
 * translation of NaN in x, y and z when the body is valid and in the broad
 * phase; 1 */
// NONMATCHING: 64/77 in a mini with leaf_00eb2f70.cpp (the base's slot is
// inlined only there), 309 bytes against 307: the base reads the record at
// +0x28 after the flag's clear and the index (the record named first here
// puts its load before them; named in the second half it is read again
// there), rdx and rsi swapped in the second half, and the rotation's second
// and third columns read off the body's address held for the call ([r14 +
// 0x10], [r14 + 0x20]) where they are folded from the table and the index
// here, as the translation is in both
int Object016be7d0::updateValid(const Argument00eb2af0 *argument) /* derived name */
{
    Record00eb2af0 *record = record28;
    if (!Object00eb2af0::updateValid(argument))
        return 0;
    const int bodyId = bodyIds[argument->index].value;
    if (bodyId == 0x7fffffff)
        return 0;
    const hknpBody &body = record->world[argument->index].bodyManager.bodies[bodyId];
    if (body.transform.FUN_00010ce0()) {
        transform.set(body.transform.rotation, body.transform.translation);
    } else {
        transform.setIdentity();
        if (unknown3c) {
            const float nan = __builtin_nanf("");
            transform.translation = _mm_setr_ps(nan, nan, nan, 0.0f);
        }
    }
    return 1;
}
