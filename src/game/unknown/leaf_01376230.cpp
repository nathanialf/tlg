/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"

/* derived names: the types of the held object and of its +0x50 (as
 * leaf_013803d0.cpp has the second) */
extern Type00503fb0 *D_5820440; /* derived name */
extern Type00503fb0 *D_5821208; /* derived name */

/* derived names: the held object's +0x50 when it is of its type */
class Mode01376230 : public Object016b9108 /* derived name */
{
  public:
    static Mode01376230 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_5821208) ? static_cast<Mode01376230 *>(object) : 0;
    }

    u8 unknown24[0x58 - 0x24];
    int mode58; /* +0x58 */
};

/* derived names: the object held at +0x18 when it is of its type */
class Source01376230 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x40 - 0x24];
    Object016b9108 *place; /* +0x40 */
    u8 unknown48[8];
    Object016b9108 *mode; /* +0x50 */
};

/* derived name: the source's settings taken over by the object (not
 * traced) */
void FUN_01374830(Object016cc478 *self, Source01376230 *source, int copy);

/* derived names: slot 6 of the vtable at 0x16cc478: when the object held at
 * +0x18 is of its type, its settings are taken over (FUN_01374830), its
 * place's when that is of its type (else none: setPlace,
 * leaf_013752a0.cpp), and its mode's +0x58 kept; then the flags at +0x404
 * marked, the first when the place's settings are in use */
void Object016cc478::FUN_01376230()
{
    Object016b9108 *object = Object016cc450::unknown8.get();
    if (!object || !object->isKindOf(D_5820440))
        return;
    Source01376230 *source = static_cast<Source01376230 *>(object);
    FUN_01374830(this, source, 1);
    setPlace(source->place);
    unknown430 = Mode01376230::cast(source->mode)->mode58;
    if (unknown42c)
        unknown404 |= 1;
    if (unknown2c)
        unknown404 |= 4;
}
