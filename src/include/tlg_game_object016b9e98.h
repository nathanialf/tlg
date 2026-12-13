/* src/include/tlg_game_object016b9e98.h: the class whose vtable is at
 * 0x16b9e98 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9E98_H
#define TLG_GAME_OBJECT016B9E98_H

#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"

/* derived name: a 4x4 transform of rows, the identity on construction,
 * row by row from the base's constants (0x15573a0, 0x1557390, 0x15573b0,
 * 0x15573c0: one `vmovaps` load of each, shared by the four in FUN_00d0b590) */
struct Matrix016b9e98 { /* derived name */

    Matrix016b9e98()
    {
        const Row016b85e0 axisX = {1.0f, 0.0f, 0.0f, 0.0f};
        const Row016b85e0 axisY = {0.0f, 1.0f, 0.0f, 0.0f};
        const Row016b85e0 axisZ = {0.0f, 0.0f, 1.0f, 0.0f};
        const Row016b85e0 axisW = {0.0f, 0.0f, 0.0f, 1.0f};
        rows[0] = axisX;
        rows[1] = axisY;
        rows[2] = axisZ;
        rows[3] = axisW;
    }

    Row016b85e0 rows[4];
};

/* derived names: the class whose vtable is at 0x16b9e98
 * (config/vtables.derived.base.txt, stored by its creator FUN_00d0b590 and by
 * FUN_00c1e120), registered as "Projector" (type record 0x5947380, 0x430
 * bytes, parent "Entity", the field names below: regs.txt). Its slots and
 * destructor are not traced. */
class Object016b9e98 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d0b590 (leaf_00d0b590.cpp): the base's
     * constructor 0xc55320 a call, the vptr, the four matrices the
     * identity, the members zero but the projection's values; the body's
     * values after them (+0x3e0 and +0x3f0 stored after +0x400, 0xd0b797,
     * 0xd0b79f, not merged into the zero from +0x380) */
    Object016b9e98(const Name &name)
        : Object016b85e0(name), unknown380(), projType(0), unknown3fc(0), fov(90.0f),
          unknown404(21.65f), unknown408(90.0f), unknown40c(21.65f), zoom(1.0f), aspect(1.0f),
          minz(1.0f), maxz(100.0f)
    {
        unknown3e0 = Row016b85e0();
        screenOffset[0] = 0.0f;
        screenOffset[1] = 0.0f;
        unknown420 = -1;
        lodBias = 0.0f;
    }

    virtual ~Object016b9e98();

  private:
    u8 unknown238[0x8];
    Matrix016b9e98 matrix240;  /* +0x240 */
    Matrix016b9e98 matrix280;  /* +0x280 */
    Matrix016b9e98 matrix2c0;  /* +0x2c0 */
    Row016b85e0 matrix300[4];  /* +0x300: not stored by the creator */
    Matrix016b9e98 matrix340;  /* +0x340 */
    Row016b85e0 unknown380[6]; /* +0x380: zero from the creator */
    Row016b85e0 unknown3e0;    /* +0x3e0: zero from the creator */
    float screenOffset[2];     /* +0x3f0 */
    int projType;              /* +0x3f8 */
    int unknown3fc;            /* +0x3fc: zero from the creator */
    float fov;                 /* +0x400 */
    float unknown404;          /* +0x404: 21.65 from the creator */
    float unknown408;          /* +0x408: 90.0 from the creator */
    float unknown40c;          /* +0x40c: 21.65 from the creator */
    float zoom;                /* +0x410 */
    float aspect;              /* +0x414 */
    float minz;                /* +0x418 */
    float maxz;                /* +0x41c */
    int unknown420;            /* +0x420: -1 from the creator */
    float lodBias;             /* +0x424 */
    u8 unknown428[0x8];        /* the rest of the 0x430 bytes; not traced */
};

#endif
