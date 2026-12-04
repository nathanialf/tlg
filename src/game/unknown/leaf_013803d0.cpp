/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_vector.h"

/* derived names: a holder (+0x18) of a source object whose settings it
 * copies (FUN_01380880 hands it over, FUN_013803d0 copies). Field meanings
 * are not traced; widths and offsets are from the loads and stores. */
extern Type00503fb0 *D_5821c10; /* derived name: the source's type */
extern Type00503fb0 *D_5821208; /* derived name: the source's +0x50's type */
extern Type00503fb0 *D_58207c0; /* derived name: the source's +0x40's type */

struct Floats013803d0_8 { /* derived name: eight floats copied as one */
    float value[8];
};

struct Floats013803d0_4 { /* derived name */
    float value[4];
};

struct Floats013803d0_3 { /* derived name */
    float value[3];
};

class Mode013803d0 : public Object016b9108 /* derived name: the source's +0x50 */
{
  public:
    static Mode013803d0 *cast(Object016b9108 *object) /* derived name */
    {
        return object && object->isKindOf(D_5821208) ? static_cast<Mode013803d0 *>(object) : 0;
    }

    u8 unknown24[0x58 - 0x24];
    int mode58; /* +0x58 */
};

class Place013803d0 : public Object016b9108 /* derived name: the source's +0x40 */
{
  public:
    u8 unknown24[0x40 - 0x24];
    int unknown40; /* +0x40 */
    u8 unknown44[0x64 - 0x44];
    Floats013803d0_3 unknown64; /* +0x64 */
    Floats013803d0_4 unknown70; /* +0x70 */
};

struct Record013803d0_48 { /* derived name */
    u8 unknown0[0x8c];
    int unknown8c; /* +0x8c */
};

class Source013803d0 : public Object016b9108 /* derived name */
{
  public:
    static Source013803d0 *cast(Object016b9108 *object) /* derived name */
    {
        return object && object->isKindOf(D_5821c10) ? static_cast<Source013803d0 *>(object) : 0;
    }

    u8 unknown24[0x40 - 0x24];
    Object016b9108 *unknown40;    /* +0x40 */
    Record013803d0_48 *unknown48; /* +0x48 */
    Object016b9108 *unknown50;    /* +0x50 */
    u8 unknown58[0x80 - 0x58];
    Vector4 unknown80;          /* +0x80 */
    Vector4 unknown90;          /* +0x90 */
    int unknowna0[9];           /* +0xa0 */
    Floats013803d0_8 unknownc4; /* +0xc4 */
};

class Holder013803d0 /* derived name */
{
  public:
    u8 unknown0[0x18];
    Object016b9108 *source; /* +0x18 */
    u8 unknown20[0x50 - 0x20];
    Vector4 unknown50;          /* +0x50 */
    Vector4 unknown60;          /* +0x60 */
    int unknown70[9];           /* +0x70 */
    Floats013803d0_8 unknown94; /* +0x94 */
    Floats013803d0_3 unknownb4; /* +0xb4 */
    Floats013803d0_4 unknownc0; /* +0xc0 */
    int unknownd0;              /* +0xd0 */
    int unknownd4;              /* +0xd4 */
    int unknownd8;              /* +0xd8 */
    int unknowndc;              /* +0xdc */
    u8 unknowne0[0xe8 - 0xe0];
    Mode013803d0 *mode; /* +0xe8 */
    float unknownf0;    /* +0xf0 */
};

// NONMATCHING: equal under selnull-01 (round 614E)
// the type test's flag: under the installed compiler the walk flags the match (`mov cl, 1`
// before the loop, `cmovne` to the object); the base flags the walk's end (`mov sil, 1` in
// the loop, `xor` on each match, `cmovne` to null): cookbook 6526. Round 616E's held-out
// test of tools/patches/proposed/llvm-3.7.1-selnull-01: equal under it (scratch e616).
/* derived name: copies the source's settings when there is a source and the
 * caller asks for it */
void FUN_013803d0(Holder013803d0 *self, Source013803d0 *source, int copy) /* derived name */
{
    if (!source || !copy)
        return;
    self->unknown50 = source->unknown80;
    self->unknown60 = source->unknown90;
    self->unknown70[0] = source->unknowna0[0];
    self->unknown70[1] = source->unknowna0[1];
    self->unknown70[2] = source->unknowna0[2];
    self->unknown70[3] = source->unknowna0[3];
    self->unknown70[4] = source->unknowna0[4];
    self->unknown70[5] = source->unknowna0[5];
    self->unknown70[6] = source->unknowna0[6];
    self->unknown70[7] = source->unknowna0[7];
    self->unknown70[8] = source->unknowna0[8];
    self->unknown94 = source->unknownc4;
    self->unknownd0 = source->unknown48->unknown8c != 0;
    Mode013803d0 *mode = Mode013803d0::cast(source->unknown50);
    self->mode = mode;
    self->unknownd4 = mode->mode58 == 3 ? 2 : mode->mode58 > 1;
    self->unknownd8 = mode->mode58 == 4;
    Object016b9108 *place = source->unknown40;
    if (place && place->isKindOf(D_58207c0)) {
        Place013803d0 *p = static_cast<Place013803d0 *>(place);
        self->unknownb4 = p->unknown64;
        self->unknownc0 = p->unknown70;
        self->unknowndc = p->unknown40;
    } else {
        self->unknowndc = 0;
    }
}

// NONMATCHING: equal under selnull-01 (round 614E)
// the type test's flag: under the installed compiler the walk flags the match (`mov cl, 1`
// before the loop, `cmovne` to the object); the base flags the walk's end (`mov sil, 1` in
// the loop, `xor` on each match, `cmovne` to null): cookbook 6526. Round 616E's held-out
// test of tools/patches/proposed/llvm-3.7.1-selnull-01: equal under it (scratch e616).
/* derived name: copies the settings of the held source, when it is one */
void FUN_01380880(Holder013803d0 *self) /* derived name */
{
    FUN_013803d0(self, Source013803d0::cast(self->source), 1);
    self->unknownf0 = self->unknown94.value[4];
}
