/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a point of a path, 0x90 bytes: its position, the direction
 * of the path there at +0x20, and at +0x50 to +0x64 the flags, the length and
 * the links to the next and previous points FUN_007a5d90 follows */
struct PathPoint00b0bbf0 { /* derived name */
    Float4 position;       /* +0x0 */
    u8 unknown10[0x10];
    Float4 direction; /* +0x20 */
    u8 unknown30[0x60];
};

/* derived names: the owner a force of this kind acts for: its path's
 * points at +0x46d0, a reach at +0x46f4, its position at +0x4c60, and while
 * +0x4c90 is set the index of the path point it is on at +0x4ca8 */
struct Owner00b0bbf0 { /* derived name */
    u8 unknown0[0x46d0];
    PathPoint00b0bbf0 *path; /* +0x46d0 */
    u8 unknown46d8[0x1c];
    float reach; /* +0x46f4 */
    u8 unknown46f8[0x568];
    Float4 position; /* +0x4c60 */
    u8 unknown4c70[0x20];
    int onPath; /* +0x4c90 */
    u8 unknown4c94[0x14];
    int pathIndex; /* +0x4ca8 */
};

/* derived names: what slot 4 of the forces' vtables is given
 * (leaf_00b0a830.cpp's Step00b0a860): the owner, and the velocity it acts on
 * at +0x30 */
struct Step00b0bbf0 {     /* derived name */
    Owner00b0bbf0 *owner; /* +0x0 */
    u8 unknown8[0x28];
    float velocityX, velocityY, velocityZ; /* +0x30 */
};

/* derived name: the path's direction near a point at a distance along it
 * (not traced) */
Float4A FUN_007a5d90(const PathPoint00b0bbf0 *path, int index, int forward, unsigned mask,
                     float reach, float distance); /* derived name */

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16b4ac0 (stored by FUN_00704230): slot 0 the complete destructor, slot 1
 * the deleting one (operator delete of the object), slot 2 0x69a0, slot 3 an
 * empty body (FUN_00b0bbe0), slot 4 the push, slot 5 an empty body
 * (FUN_00b0bd50). */
class Object00b0bbc0 /* derived name */
{
  public:
    virtual ~Object00b0bbc0();
    virtual void destroy();                       /* derived name; 0x69a0 */
    virtual void slot3();                         /* derived name; FUN_00b0bbe0 */
    virtual void apply(Step00b0bbf0 *step) const; /* derived name */
    virtual void slot5();                         /* derived name; FUN_00b0bd50 */
};

Object00b0bbc0::~Object00b0bbc0() {}

/* derived names: while the owner is on its path, the part of the velocity
 * that runs along the path's direction at the owner's point (FUN_007a5d90,
 * from the distance to the path point it is on), when it runs forwards, taken
 * out along that point's own direction */
void Object00b0bbc0::apply(Step00b0bbf0 *step) const
{
    const Owner00b0bbf0 *owner = step->owner;
    if (!owner->onPath)
        return;
    const int index = owner->pathIndex;
    const PathPoint00b0bbf0 *path = owner->path;
    const PathPoint00b0bbf0 &point = path[index];
    const float dx = owner->position.x - point.position.x;
    const float dy = owner->position.y - point.position.y;
    const float dz = owner->position.z - point.position.z;
    const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
    const Float4A direction = FUN_007a5d90(path, index, 1, 0, owner->reach, distance);
    const float along = step->velocityX * direction.x + step->velocityY * direction.y +
                        step->velocityZ * direction.z;
    const float forwards = along > 0.0f ? along : 0.0f;
    const float velocityX = step->velocityX - forwards * point.direction.x;
    const float velocityY = step->velocityY - forwards * point.direction.y;
    const float velocityZ = step->velocityZ - forwards * point.direction.z;
    step->velocityX = velocityX;
    step->velocityY = velocityY;
    step->velocityZ = velocityZ;
}
