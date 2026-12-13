/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b3ae8.h"
#include "tlg_game_target004ad600.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ad8990 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15a8e66[18];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15c640a[18];

Name D_582d490(D_15c627c);
Name D_582d494(D_15c62a5);
Name D_582d3a0(D_15c640a, false);
Name D_582d370(D_15a8e66, false);

/* derived name: the constructor (tlg_game_object016b3ae8.h), in line where
 * FUN_004ae010 and FUN_004ae230 make the object: the references cleared
 * (one 16-byte store at +0x80), then the rotation set in the body to this
 * file's copy of VECTOR_W (0x582d340, read as two quadwords at 0x4ae05a and
 * 0x4ae06b and stored after the clear, 0x4ae072 to 0x4ae095) */
inline Object016b3ae8::Object016b3ae8()
{
    rotation70 = VECTOR_W;
}

/* derived names: unless the manager's byte at +0xcc is set, a new object
 * started at the point from the value (the object the manager holds at
 * +0xa8, FUN_004ad190) and appended to the manager's array at +0x18 under
 * the array's lock */
void FUN_004ae010(Manager004ae010 *manager, const Float4A &value, Object016b9108 *object)
{
    if (manager->unknownCC)
        return;
    Object016b3ae8 *made = new Object016b3ae8;
    made->start(value, *static_cast<Value004aeee0 *>(object));
    manager->objects18.lock.lock();
    manager->objects18.add(made);
    manager->objects18.lock.unlock();
}

/* derived names: FUN_004ae010 with the object's rotation at +0x70 set from
 * the argument after the start, and its byte at +0xd set (0x4ae2c3) */
void FUN_004ae230(Manager004ae010 *manager, const Float4A &position, const Float4A &rotation,
                  Value004aeee0 *value) /* derived name */
{
    if (manager->unknownCC)
        return;
    Object016b3ae8 *made = new Object016b3ae8;
    made->start(position, *value);
    made->unknownD = true;
    made->rotation70 = rotation;
    manager->objects18.lock.lock();
    manager->objects18.add(made);
    manager->objects18.lock.unlock();
}
