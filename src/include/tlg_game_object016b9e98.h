/* src/include/tlg_game_object016b9e98.h: the class whose vtable is at
 * 0x16b9e98 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9E98_H
#define TLG_GAME_OBJECT016B9E98_H

#include "tlg_types.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the identity, row by row from the base's constants (0x15573a0, 0x1557390,
 * 0x15573b0, 0x15573c0: one `vmovaps` load of each, shared by the four in FUN_00d0b590). A
 * value, so that the projector's matrices are made ahead of its other members, as the creator
 * stores them */
static inline Matrix01343890 identityMatrix() /* derived name */
{
    const Row016b85e0 axisX = {1.0f, 0.0f, 0.0f, 0.0f};
    const Row016b85e0 axisY = {0.0f, 1.0f, 0.0f, 0.0f};
    const Row016b85e0 axisZ = {0.0f, 0.0f, 1.0f, 0.0f};
    const Row016b85e0 axisW = {0.0f, 0.0f, 0.0f, 1.0f};
    Matrix01343890 result;
    result.setRow(0, axisX);
    result.setRow(1, axisY);
    result.setRow(2, axisZ);
    result.setRow(3, axisW);
    return result;
}

/* derived names: the class whose vtable is at 0x16b9e98
 * (config/vtables.derived.base.txt, stored by its creator FUN_00d0b590 and by
 * FUN_00c1e120), registered as "Projector" (type record 0x5947380, 0x430
 * bytes, parent "Entity", the field names below: regs.txt). Its destructor
 * is leaf_00d0b7f0.cpp. */
class Object016b9e98 : public Object016b85e0 /* derived name */
{
  public:
    /* the vptr, the four matrices the identity, the members zero but the
     * projection's values; the body's values after them (+0x3e0 and +0x3f0
     * stored after +0x400, 0xd0b797, 0xd0b79f, not merged into the zero
     * from +0x380). Out of line, in its creator's unit (leaf_00d0b590.cpp),
     * so that only the link inlines it into Camera's constructor: there the
     * unit's vectoriser takes the camera's own stores by sixteens from its
     * vptr on (+0x430 to +0x44f, +0x460 to +0x46f, three floats alone, then
     * +0x47c to +0x48b: 0xc1e274 to 0xc1e29e), where the projector's
     * fourteen before them would part +0x430 from +0x438. The executable
     * has no copy of it */
    Object016b9e98(const Name &name);

    virtual ~Object016b9e98();

    /* the two depths the view is cut at, set together (0xc82733, 0x607eb7 in
     * FUN_006071a0 and 0xd8bd04 in FUN_00d8ba30) */
    void setDepths(float nearest, float farthest) /* derived name */
    {
        minz = nearest;
        maxz = farthest;
    }

    u8 unknown238[0x8];
    Matrix01343890 matrix240;  /* +0x240 */
    Matrix01343890 matrix280;  /* +0x280 */
    Matrix01343890 matrix2c0;  /* +0x2c0 */
    Row016b85e0 matrix300[4];  /* +0x300: not stored by the creator */
    Matrix01343890 matrix340;  /* +0x340 */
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
