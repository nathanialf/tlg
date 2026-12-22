/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

extern const float FLOAT_ZERO;
extern const float FLOAT_BOUND;

/* The scene node's constructor (0xc55320, "Entity"): the root's with the
 * name, then the fields in their order: the flags, the tree's size and the
 * reader count zero, no parent, the two arrays empty with the calling
 * thread's heap, the position and the rotation at the origin with no turn,
 * the scales 1, the local and world bounds empty (+1e9 below -1e9), the
 * names empty, the index -1; then the body: the four sets of rows made the
 * identity, each row copied from its constant (stored after +0x230, from
 * four 16-byte loads), +0x224 cleared and bit 1 of the flags set (`or byte
 * [rbx+0x20], 2`). */
Object016b85e0::Object016b85e0(const Name &name)
    : Object016b9108(name), unknown24(0), treeSize(0), lock2c(), readers(), parent(0),
      position(0.0f, 0.0f, 0.0f, 1.0f), scale(1.0f, 1.0f, 1.0f, 1.0f),
      rotation(FLOAT_ZERO, FLOAT_ZERO, FLOAT_ZERO, 1.0f), unknown120(0.0f, 0.0f, 0.0f, 1.0f),
      unknown140(FLOAT_ZERO, FLOAT_ZERO, FLOAT_ZERO, 1.0f),
      localMin(FLOAT_BOUND, FLOAT_BOUND, FLOAT_BOUND, 1.0f), localMax(-1e9f, -1e9f, -1e9f, 1.0f),
      worldMin(1e9f, 1e9f, 1e9f, 1.0f), worldMax(-1e9f, -1e9f, -1e9f, 1.0f), index(-1),
      unknown21c(1), unknown220(-1), readers22c()
{
    const Row016b85e0 axisX = {1.0f, 0.0f, 0.0f, 0.0f};
    const Row016b85e0 axisY = {0.0f, 1.0f, 0.0f, 0.0f};
    const Row016b85e0 axisZ = {0.0f, 0.0f, 1.0f, 0.0f};
    const Row016b85e0 axisW = {0.0f, 0.0f, 0.0f, 1.0f};
    localMatrix.setRow(0, axisX);
    localMatrix.setRow(1, axisY);
    localMatrix.setRow(2, axisZ);
    localMatrix.setRow(3, axisW);
    worldMatrix.setRow(0, axisX);
    worldMatrix.setRow(1, axisY);
    worldMatrix.setRow(2, axisZ);
    worldMatrix.setRow(3, axisW);
    unknown190 = axisX;
    unknown1a0 = axisY;
    unknown1b0 = axisZ;
    unknown1c0 = axisW;
    unknown1d0 = axisX;
    unknown1e0 = axisY;
    unknown1f0 = axisZ;
    unknown200 = axisW;
    unknown224 = 0;
    flags |= 2;
}
