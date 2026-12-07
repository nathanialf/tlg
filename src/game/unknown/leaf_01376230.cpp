/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"

/* derived names: the types of the held object and of its +0x40 and +0x50
 * (as leaf_013803d0.cpp has the last two) */
extern Type00503fb0 *D_5820440; /* derived name */
extern Type00503fb0 *D_58207c0; /* derived name */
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

/* derived names: the held object's +0x40 when it is of its type */
class Place01376230 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x40 - 0x24];
    Settings01376230 settings40; /* +0x40 */
    int unknown60;               /* +0x60 */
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
 * place's when that is of its type (else none), and its mode's +0x58 kept;
 * then the flags at +0x404 marked */
// NONMATCHING: with func_00503fb0.cpp (isKindOf inlined), the walks and copies are the base's; the base's arm with no place
// sets the int it tests later (`xor eax, eax`) and jumps to the mode's walk, and its other arm tests +0x408 in memory
// (`cmp dword [r14+0x408], 0; setne al`); here the mode's walk is duplicated into the arm with no place and +0x408 is
// loaded into eax first (block placement and the phi's register): the next lead is the shape of the flag's phi
void Object016cc478::FUN_01376230()
{
    Object016b9108 *object = Object016cc450::unknown8.get();
    if (!object || !object->isKindOf(D_5820440))
        return;
    Source01376230 *source = static_cast<Source01376230 *>(object);
    FUN_01374830(this, source, 1);
    int placed = 0; /* derived name */
    Object016b9108 *place = source->place;
    if (place && place->isKindOf(D_58207c0)) {
        Place01376230 *p = static_cast<Place01376230 *>(place);
        unknown428 = p->unknown60;
        settings408 = p->settings40;
        placed = settings408.unknown0 != 0;
        unknown42c = placed;
    } else {
        unknown42c = 0;
    }
    unknown430 = Mode01376230::cast(source->mode)->mode58;
    if (placed)
        unknown404 |= 1;
    if (unknown2c)
        unknown404 |= 4;
}
