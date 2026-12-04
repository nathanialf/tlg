/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_log.h"

/* derived names: the script C function
 * "CharacterHangDynamicsHasMeshSectionResultLog" (FUN_001bd010's
 * registration, lea at 0x1c46c6): for a character (an object of the type
 * D_5814e08 points to), the hang dynamics (the object at +0x20 of its +0x680,
 * of the type D_5817c20 points to) and its mesh sections at +0x1e8 (0x70
 * bytes each from +0x1d8, the count at +0x1e0): each rigid body a section
 * names at +0x48 is logged once with its index, its name, its entity's name
 * and the number of sections that name it. Returns 0. */
struct Entity007d83c0 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
};

struct RigidBody007d83c0 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x18];
    Entity007d83c0 *entity; /* +0x28 */
};

struct Section007d83c0 { /* derived name */
    u8 unknown0[0x48];
    RigidBody007d83c0 *rigidBody; /* +0x48 */
    u8 unknown50[0x20];
};

struct Mesh007d83c0 { /* derived name */
    u8 unknown0[0x1d8];
    Section007d83c0 *sections; /* +0x1d8 */
    unsigned sectionCount;     /* +0x1e0 */
};

class HangDynamics007d83c0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x1c4];
    Mesh007d83c0 *mesh; /* +0x1e8 */
};

struct Dynamics007d83c0 { /* derived name */
    u8 unknown0[0x20];
    Object016b9108 *hang; /* +0x20 */
};

class Character007d83c0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x65c];
    Dynamics007d83c0 *dynamics; /* +0x680 */
};

extern Type00503fb0 *D_5814e08; /* derived name: the character's type */
extern Type00503fb0 *D_5817c20; /* derived name: the hang dynamics' type */

// NONMATCHING: frame 0x78 (this build 0x68): the base reads the thread's heap once for each array,
// with dword stores of 0 at -0x54 and -0x58 between and after the reads, where this build reads it
// once; the casts, the walk, the lookup and both growths are the base's.
int FUN_007d83c0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5814e08))
        return 0;
    Character007d83c0 *character =
        object->isKindOf(D_5814e08) ? static_cast<Character007d83c0 *>(object) : 0;
    Object016b9108 *dynamics = character->dynamics->hang;
    HangDynamics007d83c0 *hang =
        dynamics->isKindOf(D_5817c20) ? static_cast<HangDynamics007d83c0 *>(dynamics) : 0;
    const Mesh007d83c0 *mesh = hang->mesh;
    Array05943280<RigidBody007d83c0 *> rigidBodies;
    Array05943280<int> sectionCounts;
    for (int i = 0; i < mesh->sectionCount; ++i) {
        RigidBody007d83c0 *rigidBody = mesh->sections[i].rigidBody;
        if (!rigidBody)
            continue;
        int index = rigidBodies.indexOf(rigidBody);
        if (index < 0) {
            index = rigidBodies.size();
            rigidBodies.push(rigidBody);
            sectionCounts.push(0);
        }
        ++sectionCounts[index];
    }
    for (unsigned i = 0; i < rigidBodies.size(); ++i) {
        RigidBody007d83c0 *rigidBody = rigidBodies[i];
        FUN_00c831d0(0, "rigid_body[%d]=ext_name:%s,entity_name:%s,num_triangle:%d\n", i,
                     rigidBody->name.string(),
                     rigidBody->entity ? rigidBody->entity->name.string() : "", sectionCounts[i]);
    }
    return 0;
}
