/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object016b2930.h"
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_array.h"
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_creation.h"
#include "tlg_game_gamecamera.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016cb3b0.h"
#include "tlg_game_record00204260.h"
#include "tlg_libc.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"

void lua_pushboolean(lua_State *L, int b); /* hks_lua_pushboolean.cpp */

/* derived names: FUN_00640dc0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 7 names from strings, each
 * registered with Name's destructor, then the table of 58 names, each with
 * the function it stands for, at 0x5810c30, destroyed by the array destructor the
 * compiler writes for it (0x642350). FUN_00641d30 reads the table. */

typedef bool (*Handler00640dc0)(); /* derived name */

bool FUN_006423c0(); /* derived name */
bool FUN_006424c0(); /* derived name */
bool FUN_006425c0(); /* derived name */
bool FUN_00642740(); /* derived name */
bool FUN_00642770(); /* derived name */
bool FUN_00642870(); /* derived name */
bool FUN_00642970(); /* derived name */
bool FUN_00642a70(); /* derived name */
bool FUN_00642b70(); /* derived name */
bool FUN_00642c70(); /* derived name */
bool FUN_00642d70(); /* derived name */
bool FUN_00642e70(); /* derived name */
bool FUN_00642f70(); /* derived name */
bool FUN_00643070(); /* derived name */
bool FUN_00643170(); /* derived name */
bool FUN_00643270(); /* derived name */
bool FUN_00643370(); /* derived name */
bool FUN_00643470(); /* derived name */
bool FUN_00643570(); /* derived name */
bool FUN_00643670(); /* derived name */
bool FUN_00643770(); /* derived name */
bool FUN_00643870(); /* derived name */
bool FUN_00643970(); /* derived name */
bool FUN_00643a70(); /* derived name */
bool FUN_00643b70(); /* derived name */
bool FUN_00643c70(); /* derived name */
bool FUN_00643d70(); /* derived name */
bool FUN_00643f50(); /* derived name */
bool FUN_006442f0(); /* derived name */
bool FUN_00644430(); /* derived name */
bool FUN_00644570(); /* derived name */
bool FUN_006446b0(); /* derived name */
bool FUN_00644890(); /* derived name */
bool FUN_00644a70(); /* derived name */
bool FUN_00644c50(); /* derived name */
bool FUN_00644d10(); /* derived name */
bool FUN_00644d30(); /* derived name */
bool FUN_00644e90(); /* derived name */
bool FUN_00644eb0(); /* derived name */
bool FUN_00644f10(); /* derived name */
bool FUN_00644f70(); /* derived name */
bool FUN_00645010(); /* derived name */
bool FUN_00645340(); /* derived name */
bool FUN_00645370(); /* derived name */
bool FUN_00645500(); /* derived name */
bool FUN_00645740(); /* derived name */
bool FUN_006457e0(); /* derived name */
bool FUN_00645880(); /* derived name */
bool FUN_00645920(); /* derived name */
bool FUN_00645950(); /* derived name */
bool FUN_00645980(); /* derived name */
bool FUN_006459b0(); /* derived name */
bool FUN_00645a60(); /* derived name */
bool FUN_00645b60(); /* derived name */
bool FUN_00645c60(); /* derived name */
bool FUN_00645d60(); /* derived name */
bool FUN_00645d70(); /* derived name */

extern const char D_158ad4b[12];
extern const char D_158ad57[13];
extern const char D_158ad64[11];
extern const char D_158ad6f[10];
extern const char D_158ad79[16];
extern const char D_158ad89[20];
extern const char D_158ad9d[28];
extern const char D_158adb9[28];
extern const char D_158add5[32];
extern const char D_158adf5[32];
extern const char D_158ae15[27];
extern const char D_158ae30[27];
extern const char D_158ae4b[26];
extern const char D_158ae65[26];
extern const char D_158ae7f[31];
extern const char D_158ae9e[31];
extern const char D_158aebd[27];
extern const char D_158aed8[27];
extern const char D_158aef3[25];
extern const char D_158af0c[27];
extern const char D_158af27[34];
extern const char D_158af49[34];
extern const char D_158af6b[36];
extern const char D_158af8f[36];
extern const char D_158afb3[33];
extern const char D_158afd4[33];
extern const char D_158aff5[35];
extern const char D_158b018[35];
extern const char D_158b03b[31];
extern const char D_158b05a[27];
extern const char D_158b075[28];
extern const char D_158b091[30];
extern const char D_158b0af[30];
extern const char D_158b0cd[28];
extern const char D_158b0e9[33];
extern const char D_158b10a[28];
extern const char D_158b126[11];
extern const char D_158b131[15];
extern const char D_158b140[24];
extern const char D_158b158[13];
extern const char D_158b165[15];
extern const char D_158b174[14];
extern const char D_158b182[14];
extern const char D_158b190[18];
extern const char D_158b1a2[13];
extern const char D_158b1af[18];
extern const char D_158b1c1[13];
extern const char D_158b1ce[19];
extern const char D_158b1e1[17];
extern const char D_158b1f2[19];
extern const char D_158b205[14];
extern const char D_158b213[25];
extern const char D_158b22c[30];
extern const char D_158b24a[11];
extern const char D_158b255[16];
extern const char D_158b265[16];
extern const char D_158b275[19];
extern const char D_158b288[7];
extern const char D_158b28f[8];
extern const char D_158b297[8];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5810c10(D_15cb5dd, false);
Name D_5810c14(D_15cb5e6, false);
Name D_5810c18(D_15ca420, false);
Name D_5810c1c(D_15c627c);
Name D_5810c20(D_15c62a5);
Name D_5810ae0(D_158ad4b);
Name D_5810b18(D_158ad57);

/* a name and the function it stands for, 16 bytes */
struct Entry00640dc0 {       /* derived name */
    Name name;               /* +0x0 */
    Handler00640dc0 handler; /* +0x8 */
};

static Entry00640dc0 D_5810c30[] = {
    {Name(D_158ad64), FUN_006423c0}, {Name(D_158ad6f), FUN_006424c0},
    {Name(D_158ad79), FUN_006425c0}, {Name(D_158ad89), FUN_00642740},
    {Name(D_158ad9d), FUN_00642770}, {Name(D_158adb9), FUN_00642870},
    {Name(D_158add5), FUN_00642970}, {Name(D_158adf5), FUN_00642a70},
    {Name(D_158ae15), FUN_00642b70}, {Name(D_158ae30), FUN_00642c70},
    {Name(D_158ae4b), FUN_00642d70}, {Name(D_158ae65), FUN_00642e70},
    {Name(D_158ae7f), FUN_00642f70}, {Name(D_158ae9e), FUN_00643070},
    {Name(D_158aebd), FUN_00643170}, {Name(D_158aed8), FUN_00643270},
    {Name(D_158aef3), FUN_00643370}, {Name(D_158af0c), FUN_00643470},
    {Name(D_158af27), FUN_00643570}, {Name(D_158af49), FUN_00643670},
    {Name(D_158af6b), FUN_00643770}, {Name(D_158af8f), FUN_00643870},
    {Name(D_158afb3), FUN_00643970}, {Name(D_158afd4), FUN_00643a70},
    {Name(D_158aff5), FUN_00643b70}, {Name(D_158b018), FUN_00643c70},
    {Name(D_158b03b), FUN_00643d70}, {Name(D_158b05a), FUN_00643f50},
    {Name(D_158b075), FUN_006442f0}, {Name(D_158b091), FUN_00644430},
    {Name(D_158b0af), FUN_00644570}, {Name(D_158b0cd), FUN_006446b0},
    {Name(D_158b0e9), FUN_00644890}, {Name(D_158b10a), FUN_00644a70},
    {Name(D_158b126), FUN_00644c50}, {Name(D_158b131), FUN_00644d10},
    {Name(D_158b140), FUN_00644d30}, {Name(D_158b158), FUN_00644e90},
    {Name(D_158b165), FUN_00644eb0}, {Name(D_158b174), FUN_00644f10},
    {Name(D_158b182), FUN_00644f70}, {Name(D_158b190), FUN_00645010},
    {Name(D_158b1a2), FUN_00645340}, {Name(D_158b1af), FUN_00645370},
    {Name(D_158b1c1), FUN_00645500}, {Name(D_158b1ce), FUN_00645740},
    {Name(D_158b1e1), FUN_006457e0}, {Name(D_158b1f2), FUN_00645880},
    {Name(D_158b205), FUN_00645920}, {Name(D_158b213), FUN_00645950},
    {Name(D_158b22c), FUN_00645980}, {Name(D_158b24a), FUN_006459b0},
    {Name(D_158b255), FUN_00645a60}, {Name(D_158b265), FUN_00645b60},
    {Name(D_158b275), FUN_00645c60}, {Name(D_158b288), FUN_00645d60},
    {Name(D_158b28f), FUN_00645d70}, {Name(D_158b297), FUN_00645d70},
};

/* derived names: the object the name at 0x15aba40 names, of the type the
 * pointer at 0x5814678 holds (as leaf_006442f0.cpp's), its fields as these
 * handlers read them */
struct Named006442f0 : Object016b9108 /* derived name */
{
    u8 unknown24[0x190];
    float unknown1b4; /* +0x1b4 */
    u8 unknown1b8[0xc91];
    u8 flagse49; /* +0xe49 */
    u8 unknowne4a[0x146];
    float unknownf90; /* +0xf90 */
    u8 unknownf94[0x4];
    float unknownf98; /* +0xf98 */
    u8 unknownf9c[0x5c];
    int unknownff8; /* +0xff8 */
};

extern const char D_15aba40[18];
extern const Type00503fb0 *D_5814678;

/* derived name: whether the int at +0xff8 of that object is `state`, the
 * object looked up for the test (leaf_006442f0.cpp) */
static inline bool hasState(int state)
{
    Named006442f0 *object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    bool result = false;
    if (object && object->unknownff8 == state)
        result = true;
    return result;
}

/* derived name: whether the object is there with a flag of its byte at
 * +0xe49 set, the object looked up for the test (leaf_006442f0.cpp) */
static inline bool hasFlag(u8 flag)
{
    Named006442f0 *object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    return object && (object->flagse49 & flag);
}

/* derived names: whether the int at +0xff8 of the object is one of four
 * values, the object looked up again for each */
bool FUN_00643f50() /* derived name */
{
    Named006442f0 *object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    if (object && object->unknownff8 == 8)
        return true;
    object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    if (object && object->unknownff8 == 9)
        return true;
    object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    if (object && object->unknownff8 == 11)
        return true;
    object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    if (object && object->unknownff8 == 12)
        return true;
    return false;
}

/* the states FUN_00644430 and FUN_00644570 test for, in order; read only:
 * nothing in the executable writes them */
static const int D_14f0190[5] = {5, 18, 20, 22, 24};
static const int D_14f0170[5] = {6, 19, 21, 23, 25};

/* derived names: FUN_006442f0's test (leaf_006442f0.cpp) over the five ints
 * at 0x14f0190 and at 0x14f0170 */
bool FUN_00644430() /* derived name */
{
    for (unsigned i = 0; i < 5; i++) {
        if (hasState(D_14f0190[i]))
            return true;
    }
    return false;
}

bool FUN_00644570() /* derived name */
{
    for (unsigned i = 0; i < 5; i++) {
        if (hasState(D_14f0170[i]))
            return true;
    }
    return false;
}

/* derived names: the records of the object the pointer at 0x57c9390 holds,
 * as these handlers read them (leaf_006442f0.cpp's Game006425c0): at +0x38
 * a list whose first object (+0x858, count +0x860) is tested for the type
 * D_57d35a8 points to, at +0x40 a record with a settings record at +0x1a0
 * and an object at +0x1e8 whose components are searched */
/* derived names: the lists of objects by name the game keeps (+0x48 of
 * D_57c9390's object), 256 buckets from +0x28, each entry's value the list
 * of the objects that name gathers; an object's kind at +0x58 and its body
 * at +0x28, live while bit 0 of its flags at +0x24 is set, its position at
 * +0x120 (FUN_0067ee80) */
struct Body0067ee80 { /* derived name */
    u8 unknown0[0x24];
    u8 flags24; /* +0x24 */
    u8 unknown25[0xfb];
    float x; /* +0x120 */
    float y; /* +0x124 */
    float z; /* +0x128 */
};

struct Member0067ee80 { /* derived name */
    u8 unknown0[0x28];
    Body0067ee80 *body; /* +0x28 */
    u8 unknown30[0x28];
    int kind; /* +0x58 */
};

struct GroupEntry0067ee80 {                 /* derived name */
    u32 hash;                               /* +0x0 */
    Name name;                              /* +0x4 */
    Array05943280<Member0067ee80 *> *group; /* +0x8 */
    GroupEntry0067ee80 *next;               /* +0x10 */
};

struct Groups0067ee80 { /* derived name */
    u8 unknown0[0x28];
    NameTable<GroupEntry0067ee80, 256> groups; /* +0x28 */
};

/* the component FUN_00644f70 finds: an int at +0x67c */
struct Component00644f70 : Object01343880 { /* derived name */
    u8 unknown34[0x648];
    int unknown67c; /* +0x67c */
};

extern Type00503fb0 *D_5814e08; /* derived name: the character's type (leaf_007d8be0.cpp) */

/* derived names: whether the object at +0x1e8 of the record at +0x40 has a
 * component of the type D_5814e08 points to (or one derived from it) whose
 * int at +0x67c is 24 */
bool FUN_00644f70() /* derived name */
{
    Object016b85e0 *owner = D_57c9390->cameras40->objects1e8[0];
    if (!owner)
        return false;
    Component00644f70 *component = static_cast<Component00644f70 *>(owner->component(D_5814e08));
    return component && component->unknown67c == 24;
}

/* the first object of the list: its owner at +0x28 */
struct Object00645500 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Object016b85e0 *owner; /* +0x28 */
};

extern const Type00503fb0 *D_57d35a8; /* derived name */
extern const Type00503fb0 *D_58143e0; /* derived name */
extern const char D_15a15d1[5];

/* derived names: whether the first object of the list at +0x38 is of the
 * type D_57d35a8 points to, its owner has a component of the type D_58143e0
 * points to whose name at +0x4c is the one at 0x15a15d1, and the object
 * hasState looks up is there with the float at +0xf98 off zero by more than
 * 5 or the one at +0xf90 above 5 */
bool FUN_00645500() /* derived name */
{
    World057c9390 *list = D_57c9390->world38;
    if (list->entries858.size() == 0)
        return false;
    Object00645500 *first =
        static_cast<Object00645500 *>(kindOf(list->entries858.at(0), D_57d35a8));
    if (!first)
        return false;
    CharacterControllerExt *component =
        static_cast<CharacterControllerExt *>(first->owner->component(D_58143e0));
    if (!component)
        return false;
    if (!(component->mode == Name(D_15a15d1, false)))
        return false;
    Named006442f0 *object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    if (!object)
        return false;
    const float turn = fabsf(object->unknownf98);
    const float lean = object->unknownf90;
    return lean > 5.0f || turn > 5.0f;
}

/* derived names: with the object hasState looks up there and the settings
 * record: while the float at +0x1b4 is above 0.95, the ints at +0x5038 and
 * +0x503c both set once flag 8 is set and +0x503c is clear; otherwise
 * +0x5038 cleared and +0x503c set to flag 8; whether +0x5038 is set */
// NONMATCHING: 61 of 215: not worked past the first difference.
// Round 578E: its conversion is the base's under cvtzero-01 (not installed: tools/patches/
// proposed/llvm-3.7.1-cvtzero-01-extload-cvtss2sd-zero-passthrough.patch); the rest stands.
// Round 1264D (cvtzero-01 installed), mini with func_00503fb0.cpp: 61/215, 824 bytes against
// 808: after the name's release the base zeroes the result (`xor eax, eax`) before the object's
// null test and reads the settings' chain into rcx; the build tests first, the chain in rax
bool FUN_00645010() /* derived name */
{
    Named006442f0 *object = findNamed<Named006442f0>(Name(D_15aba40), D_5814678);
    if (!object)
        return false;
    GameCamera *settings = static_cast<GameCamera *>(D_57c9390->cameras40->camera(0).get());
    if (!settings)
        return false;
    if (object->unknown1b4 > 0.95) {
        if (hasFlag(8) && settings->unknown503c == 0) {
            settings->unknown5038 = 1;
            settings->unknown503c = 1;
        }
    } else {
        settings->unknown5038 = 0;
        settings->unknown503c = hasFlag(8);
    }
    return settings->unknown5038 != 0;
}

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: a script C function: reads its first argument as a Name
 * (FUN_00c91140), runs the handler of every entry of the table that has
 * that name (the last one's answer kept) and pushes whether it answered
 * true; returns 1 */
int FUN_00641d30(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    int result = 0;
    for (unsigned i = 0; i < sizeof D_5810c30 / sizeof D_5810c30[0]; i++) {
        if (name == D_5810c30[i].name && D_5810c30[i].handler)
            result = D_5810c30[i].handler();
    }
    pushBoolean(state, result);
    return 1;
}

/* derived names: a script C function: reads its first argument as a Name
 * (FUN_00c91140) and pushes whether the settings record at +0x1a0 is there
 * and holds that name at +0x68; returns 1 */
int FUN_00641e40(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    GameCamera *settings = static_cast<GameCamera *>(D_57c9390->cameras40->camera(0).get());
    pushBoolean(state, settings && settings->name68 == name);
    return 1;
}

/* derived name: whether the name is one of the record's names at +0x1210
 * (the name taken by value: its copy's reference raised before the record
 * is read, dropped after the search) */
static inline bool isListed(Name name)
{
    const Array05943280<Name> &names = D_57c9390->cameras40->names1210;
    for (unsigned i = 0; i < names.size(); i++) {
        if (names.at(i) == name)
            return true;
    }
    return false;
}

/* derived names: a script C function: reads its first argument as a Name
 * (FUN_00c91140) and pushes whether it is one of the record's names;
 * returns 1 */
int FUN_00641f20(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    bool listed = isListed(name);
    lua_pushboolean(state, listed);
    return 1;
}

/* derived names: FUN_0067ee80 finds the live body nearest to the position at
 * +0x22b0 of its object among the members of the group the name D_5810b18
 * gathers whose kind is the one asked for; null for none */
struct Seeker0067ee80 { /* derived name */
    u8 unknown0[0x22b0];
    float x; /* +0x22b0 */
    float y; /* +0x22b4 */
    float z; /* +0x22b8 */
};

Body0067ee80 *FUN_0067ee80(const Seeker0067ee80 *self, const int *kind)
{
    GroupEntry0067ee80 *entry = D_57c9390->groups48->groups.find(D_5810b18.index);
    if (!entry || !entry->group)
        return 0;
    const Array05943280<Member0067ee80 *> &group = *entry->group;
    Body0067ee80 *nearest = 0;
    float best = -1.0f;
    for (unsigned i = 0; i < group.size(); ++i) {
        Member0067ee80 *member = group.at(i);
        if (member->kind != *kind)
            continue;
        Body0067ee80 *body = member->body;
        if (!(body->flags24 & 1))
            continue;
        float dx = self->x - body->x;
        float dy = self->y - body->y;
        float dz = self->z - body->z;
        float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (best < 0.0f || distance < best) {
            best = distance;
            nearest = body;
        }
    }
    return nearest;
}

/* GameCamera's constructor (tlg_game_gamecamera.h): the fields in their
 * order, this unit's VECTOR_W and VECTOR_Z copied lane by lane
 * (config/header_statics.base.txt), the fifteen objects at +0x31e0 built
 * by their constructor, then slot 5 tail-called. */
// NONMATCHING: 117 of 498 (c1094/p39a0.sh, with currentHeapIndex's unit): the zero blocks at
// +0x2490, +0x2584, +0x25b0, +0x2600, +0x2628 and +0x266c reach MemCpyOpt as clang's memsets in
// member order, where the base's memsets follow the small zero runs after them (built from scalar
// stores, as +0x2414 now is); +0x252c..+0x2538 is one 16-byte value in the base; 0x400 and 0x18
// at +0x20c8, 0x2480/0x2484 and 0.1/0.5 at +0x2a4c still merge here (c1100/stores.md); SLP
// stores +0x26e4 as one ymm in the base; the stores from +0x2720 to +0x2830 in another order.
GameCamera::GameCamera(const Name &name)
    : Object016c7d08(name, 0), name68("Default", false), unknown2184(0), unknown21c0(0),
      forceClip(0), funcFlags(231), cancelFlags(0), dispFlags(3), sphereDispFlags(0),
      unknown2230(0.0f), unknown2234(0), unknown22a0(0), unknown22b0(), unknown22f0(),
      approachHeadRatio(0.0f), unknown2340(), unknown2390(VECTOR_W), unknown23a0(VECTOR_W),
      unknown23b0(0.0f, 0.0f, 0.0f, 0.0f), unknown23c0(VECTOR_Z),
      unknown23d0(0.0f, 0.0f, 0.0f, 0.0f), unknown2400(VECTOR_W), fov2410(70.0f), unknown2414(0.0f),
      unknown2418(0.0f), inputDeniedTimer(0.0f), status(0), statusLast(0), statusFull(0),
      unknown242c(0), statusRod(0), statusRodLast(0), statusRodFull(0), unknown243c(0),
      statusHit(0), statusHitLast(0), statusHitFull(0), unknown244c(0), statusWipe(0),
      statusWipeLast(0), statusWipeFull(0), unknown245c(0), statusExt(0), statusExtLast(0),
      statusExtFull(0), unknown246c(0), unknown2480(0), unknown2484(0), unknown2488(0),
      unknown248c(1.0f), forward2490(0.0f, 0.0f, 0.0f, 0.0f), unknown24a0(), unknown2520(0),
      unknown2524(0), unknown2528(0), unknown252c(0), unknown2530(231), unknown2534(0),
      unknown2538(3), unknown253c(1.0f), unknown2540(0), unknown2544(0), unknown2584(),
      unknown25b0(), unknown25d0(1.0f), unknown25e0(0), unknown25e4(0),
      unknown25f0(0.0f, 0.0f, 0.0f, 1.0f), unknown2600(0.0f, 0.0f, 0.0f, 0.0f),
      unknown2610(0.0f, 0.0f, 0.0f, 0.0f), unknown2620(0.0f), unknown2628(0.0f), angle262c(0.0f),
      angle2630(0.0f), unknown2634(0.0f), unknown264c(0), unknown2650(0), unknown2654(0),
      unknown266c(), unknown2690(0), unknown2694(0), unknown2698(0), unknown269c(1.0f),
      unknown26a0(0), unknown26b0(0.0f, 0.0f, 0.0f, 1.0f), unknown26c0(0),
      unknown26d0(0.0f, 0.0f, 0.0f, 1.0f), unknown26e4(0.0f), unknown26e8(0.0f), unknown26ec(5.0f),
      unknown26f0(0.0f), unknown26f4(0.0f), unknown26f8(0.0f), unknown26fc(1.0f), unknown2700(0.0f),
      unknown2704(0), unknown270c(0), unknown2710(0), unknown2714(1), unknown2720(), unknown2744(),
      unknown2758(0), unknown2768(0), unknown2780(), unknown2800(0.0f, 0.0f, 0.0f, 0.0f),
      unknown28a0(0.0f, 5.0f, 1.0f, 1.0f), unknown28b0(0), unknown28b4(-90.0f), unknown28b8(90.0f),
      unknown28bc(3), unknown28c0(0.0f, 0.0f, 0.0f, 0.0f), unknown28d0(0), unknown28d4(3),
      unknown28d8(), unknown28e8(0), unknown28f0(), unknown2a20(0.0f, 0.0f, 0.0f, 1.0f),
      unknown2a30(), unknown2a4c(0.1f), unknown2a50(0.5f), unknown2a54(0.25f), targets2a60(),
      unknown2aa0(0), unknown31c0(), unknown31d0(0), unknown31d8(0.0f), unknown5038(0),
      unknown503c(0)
{
    for (int i = 0; i < 15; ++i)
        unknown4f40[i] = VECTOR_W;
    Init();
}

/* derived name: inlined in the creator FUN_00623110: the root's constructor
 * (0xcb6310, out of line), the vptr, then the fields in the registration's
 * types (leaf_006233e0.cpp): +0x40 is this file's VECTOR_W (0x623233: two
 * 8-byte loads, four dword stores); the floats from +0x54 and from +0x68 one
 * 16-byte store each (0x623269, 0x623287); variableRodLength's zero alone
 * (0x62328c) and the pitch limits copied whole from FLOAT2_LIMITS_90, which
 * the link folds to one 8-byte store (0x623293); pitchLimit's two lanes
 * stored apart (0x623321, 0x62332b) */
inline Object016cb3b0::Object016cb3b0(const Name &name)
    : Object016b9108(name), unknown24(0), unknown2c(0), unknown38(0), unknown40(VECTOR_W),
      ofsType(0), strength(1.0f), ratio(1.0f), gazeStr(1.0f), rodLength(0.0f), rodLengthType(0),
      variableRange(0.0f, 5.0f), variableRatio(1.0f), variableGazeStr(1.0f),
      variableRodLength(0.0f), variablePitchLimit(FLOAT2_LIMITS_90), variablePitch(), variableYaw(),
      countb4(1), unknownb8(), pitch(), yaw(), pitchLimit(-90.0f, 90.0f),
      unknown128(30.0f, 90.0f, 0.1f, 0.5f), unknown138(0.25f), unknown140(0), unknown144(0)
{
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x580f6b0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_580f6b0;

/* derived name: the creator of Object016cb3b0 (the creator shape: the first
 * argument is not used): the object's 0x150 bytes are allocated, the
 * creation lock taken, the type's record left for Object016b9108's
 * constructor, and the object constructed in place: the root's constructor
 * 0xcb6310 a call, the class's own inlined after it. It is in this file for
 * the VECTOR_W its constructor reads; the implicit destructors
 * (FUN_0135fec0, FUN_0135fed0, FUN_013600f0) and the vtable are emitted with it. */
Object016b9108 *FUN_00623110(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cb3b0));
    D_59458a4.lock();
    D_59458a8 = D_580f6b0;
    return new (memory) Object016cb3b0(name);
}

/* derived names: FUN_0063ec80 tests whether a point is within reach of
 * either of two named points of an object (the names looked up, not
 * interned, kept in a guarded static list 8 bytes above its guard as
 * cookbook 1194, destroyed by the array destructor 0x6422d0). Each point is
 * the point at +0x1c0 of the joint FUN_00613440 finds for the name, else
 * the default point, this unit's VECTOR_W's first three lanes; the distances are sqrtf's (under -ffast-math one
 * Newton step of the reciprocal square root estimate, -0.5 and -3 at
 * 0x14d68e4 and 0x14d68e0, zero for a zero length). Within reach, or when the flag at
 * +0x21f8 asks for it once, bit 0x4000 of the flags at +0x2420 is set; when
 * that bit differs from the flags at +0x2424, bit 0x200 of the object's flags
 * follows it. */
struct Vec3063ec80 { /* derived name */
    float x, y, z;

    Vec3063ec80 operator-(const Vec3063ec80 &other) const
    {
        Vec3063ec80 d = {x - other.x, y - other.y, z - other.z};
        return d;
    }

    float length() const /* derived name */
    {
        float lengthSquared = x * x + z * z + y * y;
        return sqrtf(lengthSquared);
    }
};

struct Owner063ec80 { /* derived name */
    u8 unknown0[0x1e8];
    Object059453d8 *object; /* +0x1e8, derived name */
};

struct Params063ec80 { /* derived name */
    u8 unknown0[0x14];
    float reach; /* +0x14, derived name */
};

struct Self063ec80 { /* derived name */
    u8 unknown0[0x28];
    Owner063ec80 *owner; /* +0x28, derived name */
    u8 unknown30[0x20d8 - 0x30];
    Params063ec80 *params; /* +0x20d8, derived name */
    u8 unknown20e0[0x21f8 - 0x20e0];
    int force; /* +0x21f8, derived name */
    u8 unknown21fc[0x2420 - 0x21fc];
    u32 flags;         /* +0x2420, derived name */
    u32 previousFlags; /* +0x2424, derived name */
};

extern const char D_15ca367[8];
extern const char D_15cb21f[8];

static Vec3063ec80 pointOf(Object059453d8 *object, const Name &name) /* derived name */
{
    Float4 point(VECTOR_W.data());
    if (const Joint0148a5e0 *joint = FUN_00613440(object, &name))
        point = joint->point1c0();
    const Vec3063ec80 at = {point.x, point.y, point.z};
    return at;
}

// NONMATCHING: 686 bytes for 687 (round 2066C, in this unit: the default point is the unit's VECTOR_W
// built into a Float4 lane by lane, so each point is carried in integer registers as the base's, the
// default read as 8 and 4 bytes; the flag kept as "out of reach" gives the base's tail). Left: the
// registers from the entry (self in r13 and the position in r14 here; the base keeps self in r15 and
// spills the position across the first lookup, reloading it into rbx, 0x63ec94/0x63ed7d, which puts
// the second default in r13), and the first point's subtraction scheduled before the second
// default's load here, after it in the base (0x63ed81).
void FUN_0063ec80(Self063ec80 *self, const Vec3063ec80 *position) /* derived name */
{
    Object059453d8 *object = self->owner->object;
    static Name D_5810b10[] = {Name(D_15ca367, false), Name(D_15cb21f, false)};
    float reach = self->params->reach;
    Vec3063ec80 d0 = pointOf(object, D_5810b10[0]) - *position;
    Vec3063ec80 d1 = pointOf(object, D_5810b10[1]) - *position;
    bool outOfReach = false; /* derived name */
    if (self->force != 0) {
        self->force = 0;
    } else {
        float nearest = reach;
        float l0 = d0.length();
        nearest = nearest < l0 ? nearest : l0;
        float l1 = d1.length();
        nearest = nearest < l1 ? nearest : l1;
        outOfReach = nearest >= self->params->reach;
    }
    if (!outOfReach)
        self->flags |= 0x4000;
    if ((self->flags ^ self->previousFlags) & 0x4000) {
        if (Object059453d8 *object = self->owner->object) {
            if (outOfReach)
                object->flags24 &= ~0x200u;
            else
                object->flags24 |= 0x200;
        }
    }
}

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q);

/* FUN_0063a7c0, slot 12 of GameCamera: the debug drawing, with bit 1 of the
 * registered "cmnFlags" (+0x34) and both of the cameras' "DebugGeometry"
 * objects there. The camera's forward direction and the rod's are made as
 * the lines drawn from them had them (nothing draws them in this build); the
 * ratio at +0x2230 is 1 without the avoidance ahead, else eased to 0, 0.6 or
 * 1 by the rod's and the hit's status; the rod's root is added to its trace
 * and every trace of the first geometry is drawn. The trace's slot stands
 * before the forward direction's (0x63a96e, 0x63a84c), and the root's
 * address is made with the lines' values, not at the trace (0x63a992: an
 * instruction of its own). */
void GameCamera::slot12()
{
    if (!D_5938c40->unknown1f4 || !(unknown34 & 2))
        return;
    Object016a76f8 *geometry = debugGeometry(0);
    Object016a76f8 *lines = debugGeometry(1);
    if (!geometry || !lines)
        return;

    void *trace;
    Float4A forward;
    FUN_01343bb0(&forward, Float4A(VECTOR_Z), rotation22d0);

    const Float4A &root = frame2240.unknown10;
    const float pitch = frame2240.unknown0.x;
    const float yaw = frame2240.unknown0.y;
    const float c = cosf(pitch);
    const Float4A direction(sinf(yaw) * c, sinf(-pitch), cosf(yaw) * c, 0.0f);

    if (!preAvoid || !(preAvoid->flags & 1)) {
        unknown2230 = 1.0f;
    } else {
        const float goal = (statusRod & 0x20000) ? 0.0f : (statusHit & 8) ? 0.6f : 1.0f;
        unknown2230 += (goal - unknown2230) * 0.2f;
    }

    if (cameras28->unknown180 > 0.0f && geometry->table.find("RodRootPos", &trace) && trace)
        static_cast<Record00204260 *>(trace)->add(root);

    for (int i = 0; i < 0x80; ++i)
        for (Table01343090::Entry *entry = geometry->table.buckets[i]; entry; entry = entry->next)
            FUN_002049f0(1, false, entry->key, entry->value);
}
