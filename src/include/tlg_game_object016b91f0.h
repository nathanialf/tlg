/* src/include/tlg_game_object016b91f0.h: the class whose vtable is at
 * 0x16b91f0 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B91F0_H
#define TLG_GAME_OBJECT016B91F0_H

#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016d0300.h"

/* derived names: an index and its weight as plain data (the base's
 * Weight00c9ac00 is set field by field, two stores): the constructor copies
 * a constant one whole, one 8-byte store (0xcca17b) */
struct IndexedWeight016b91f0 { /* derived name */
    int index;                 /* +0x0 */
    float weight;              /* +0x4 */
};

/* derived names: a 4x4 matrix of rows, left as it is when built (the
 * Projector's, tlg_game_object016b9e98.h, is the identity when built): the
 * constructor makes five of them the identity after its other values */
struct Matrix016b91f0 { /* derived name */

    void setIdentity() /* derived name */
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

class Value00cca970;
struct Constants01376390; /* tlg_game_constants01376390.h */

/* derived names: the class whose vtable is at 0x16b91f0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00cc9fa0
 * and its complete destructor FUN_00cca6c0), derived from Object016b8b70:
 * five locked arrays of counted references from +0x1e8, the values the constructor
 * gives (most of them floats, five matrices of rows and two of floats the
 * identity) and a polymorphic object
 * it owns at +0x5b0. The destructor empties the arrays to no capacity
 * (FUN_0138c8d0, first to last) and deletes the object (slot 1 behind a
 * null test); then the arrays are torn down, last first, and the base's
 * destructor 0xc9b6e0 runs as a tail call. FUN_00cca790, slot 1, is the
 * deleting one. The destructor is the class's key function, so leaf_00cca6c0.cpp
 * emits the vtable.
 *
 * +0x310 to +0x4f3 is laid out as the Projector's +0x240 to +0x423
 * (tlg_game_object016b9e98.h; five matrices, six rows of zero, a row, the
 * offset on the screen, then the lens) and is given the same values in the
 * same order (0xcca269 to 0xcca291 as 0xd0b781 to 0xd0b7aa): the members
 * here have the names registered there. */
class Object016b91f0 : public Object016b8b70 /* derived name */
{
  public:
    Object016b91f0(const Name &name); /* 0xcc9fa0 */
    virtual ~Object016b91f0();

    /* one entry each per slot of what the material is drawn on, filled by
     * Object009690d0's functions (tlg_game_object009690d0.h) */
    Array01343a80<Ref00503fb0<Object016b9108>> array1e8; /* +0x1e8 */
    Array01343a80<Ref00503fb0<Object016b9108>> array200; /* +0x200 */
    Array01343a80<Ref00503fb0<Object016b9108>> array218; /* +0x218 */
    Array01343a80<Ref00503fb0<Object016b9108>> array230; /* +0x230 */
    Array01343a80<Ref00503fb0<Object016b9108>> array248; /* +0x248 */
    /* +0x260 to +0x5af: not traced past the constructor's values */
    float unknown260[8];
    float unknown280;
    float unknown284;
    float unknown288[8];
    float unknown2a8;
    u8 unknown2ac[0x8];
    int unknown2b4;
    int unknown2b8; /* +0x2b8: raised by FUN_00969e90 in its modes 3 and 4 */
    int unknown2bc;
    int unknown2c0;
    int unknown2c4;   /* +0x2c4: 0 or 1 (0x95bed0, 0x95bee8) */
    float unknown2c8; /* +0x2c8 */
    int unknown2cc;

  private:
    float matrix2d0[4][4];
    Matrix016b91f0 matrix310;
    Matrix016b91f0 matrix350;
    Matrix016b91f0 matrix390;
    Matrix016b91f0 matrix3d0;
    Matrix016b91f0 matrix410;
    Float4A unknown450[6];
    Float4A unknown4b0;
    Float2Data screenOffset; /* +0x4c0: the Projector's is registered as a pair (kind 5) */
    u8 unknown4c8[0x4];
    int unknown4cc;
    float fov;        /* +0x4d0: 90 */
    float unknown4d4; /* 21.65 */
    float unknown4d8; /* 90 */
    float unknown4dc; /* 21.65 */
    float zoom;       /* +0x4e0 */
    float aspect;     /* +0x4e4 */
    float minz;       /* +0x4e8 */
    float maxz;       /* +0x4ec: 100 */
    int unknown4f0;
    u8 unknown4f4[0x2c];
    IndexedWeight016b91f0 unknown520;
    u8 unknown528[0x10];
    int unknown538;
    u8 unknown53c[0x4];

  public:
    float unknown540[4]; /* +0x540: a pair, then zeros (0x95c254) */

  private:
    float unknown550;
    float unknown554[4];
    float unknown564;
    u8 unknown568[0x8];
    float matrix570[4][4];

  public:
    Constants01376390 *owned5b0; /* +0x5b0: deleted by the destructor, made by FUN_00cca460 */
    int unknown5b8;              /* +0x5b8 */
    float unknown5bc;
    Float2Data unknown5c0; /* +0x5c0: copied whole (0x95c28e) */

  private:
    u8 unknown5c8[0x8]; /* to the registered 0x5d0 bytes ("ParticleMaterialDefinition") */
};

/* the five arrays emptied and given `size` null references each, the owned
 * object made when there is none (leaf_00cca460.cpp, a draft) */
void FUN_00cca460(Object016b91f0 *target, unsigned size); /* derived name */

/* the material's reference at +0x1d8 set by compare-and-swap */
void FUN_00cca970(Object016b91f0 *self, Value00cca970 *value); /* derived name */

#endif
