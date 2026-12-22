/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_findnode.h"
#include "tlg_game_name.h"
#include "tlg_game_object00431030.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_target004ad600.h"
#include "tlg_game_valued004a0450.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004a0450 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies, then
 * its objects, among them 15 lists, each destroyed by the array destructor
 * the compiler writes for it, in this order. What reads the lists is not
 * traced. */

// NONMATCHING: the initializer is equal in a mini with the five lists of values external (0x57d6b00, 0x57d6bb0,
// 0x57d6bf0, 0x57d6c20, 0x57d6d40): static, their values are not stored where no code reads them (the base
// stores them, 0x4a22e7 on for the first). The gate proves an array destructor's name by a static array only.

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15ca420[7];

Name D_57d7130(D_15cb5dd, false);
Name D_57d7134(D_15cb5e6, false);
Name D_57d7138(D_15ca420, false);

/* derived names: the debug flag tables FUN_00490100 fills */
Object016c7020 D_57d6668;
Object016c7020 D_57d6788;
Object016c7020 D_57d68a8;
Object016c7020 D_57d69c8;

/* the empty name the lists copy (leaf_00accd20.cpp) */
Name D_57d6b70; /* derived name */

/* an entry of 8 bytes, the name first: the initializer stores the name only
 * (the second word not traced) */
struct Entry004a0450 { /* derived name */

    template <size_t N> Entry004a0450(const char (&string)[N], bool add = true) : name(string, add)
    {
    }

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

/* a name with a value */
struct Pair004a0450 { /* derived name */
    Name name;        /* +0x0 */
    int value;        /* +0x4 */
};

extern const char D_156d8ea[19];
extern const char D_156d8fd[19];
extern const char D_156d910[19];
extern const char D_156d923[19];
extern const char D_156d936[29];
extern const char D_156d953[29];
extern const char D_156d970[29];
extern const char D_156d98d[29];
extern const char D_156d9aa[29];
extern const char D_156d9c7[29];
extern const char D_156d9e4[29];
extern const char D_156da01[29];
extern const char D_156da1e[29];
extern const char D_156da3b[29];
extern const char D_156da58[29];
extern const char D_156da75[29];
extern const char D_156da92[29];
extern const char D_156daaf[29];
extern const char D_156dacc[29];
extern const char D_156dae9[29];
extern const char D_156db25[19];
extern const char D_156db38[27];
extern const char D_156db53[27];
extern const char D_156db6e[27];
extern const char D_156db89[27];
extern const char D_156dba4[27];
extern const char D_156dbbf[31];
extern const char D_156dbde[31];
extern const char D_156dbfd[31];
extern const char D_156dc1c[31];
extern const char D_156dc3b[31];
extern const char D_156dc5a[31];
extern const char D_156dc79[31];
extern const char D_156dc98[31];
extern const char D_156dcb7[31];
extern const char D_156dcd6[31];
extern const char D_156dcf5[31];
extern const char D_156dd14[31];
extern const char D_156dd33[26];
extern const char D_156dd4d[26];
extern const char D_156dd67[31];
extern const char D_156dd86[31];
extern const char D_156dda5[31];
extern const char D_156ddc4[31];
extern const char D_156dde3[31];
extern const char D_156de02[31];
extern const char D_156de21[31];
extern const char D_156de40[31];
extern const char D_156de5f[31];
extern const char D_156de7e[31];
extern const char D_156de9d[26];
extern const char D_156deb7[26];
extern const char D_156ded1[26];
extern const char D_156deeb[26];
extern const char D_156df05[27];
extern const char D_156df20[27];
extern const char D_156df3b[27];
extern const char D_156df56[27];
extern const char D_156df71[27];
extern const char D_156df8c[27];
extern const char D_156dfa7[27];
extern const char D_156dfc2[27];
extern const char D_156dfdd[27];
extern const char D_156dff8[27];
extern const char D_156e013[26];
extern const char D_156e02d[26];
extern const char D_156e047[12];
extern const char D_156e053[22];
extern const char D_156e069[43];
extern const char D_156e094[37];
extern const char D_156e0b9[38];
extern const char D_156e0df[42];
extern const char D_156e109[17];
extern const char D_156e11a[17];
extern const char D_156e145[3];
extern const char D_156e148[12];
extern const char D_156e154[14];
extern const char D_156e162[25];
extern const char D_156e17b[27];
extern const char D_156e196[27];
extern const char D_156e1b1[27];
extern const char D_156e1cc[27];
extern const char D_156e1e7[27];
extern const char D_156e202[27];
extern const char D_156e21d[28];
extern const char D_156e239[28];
extern const char D_156e255[27];
extern const char D_156e270[27];
extern const char D_156e28b[27];
extern const char D_156e2a6[26];
extern const char D_156e2c0[26];
extern const char D_156e2da[26];
extern const char D_156e2f4[26];
extern const char D_156e30e[26];
extern const char D_156e328[26];
extern const char D_156e342[19];
extern const char D_156e355[19];
extern const char D_156e368[15];
extern const char D_156e377[14];
extern const char D_156e385[5];
extern const char D_156e38a[14];
extern const char D_156e398[17];
extern const char D_156e3a9[12];
extern const char D_156e3b5[12];
extern const char D_156e3c1[13];
extern const char D_156e3ce[11];
extern const char D_156e3d9[13];
extern const char D_156e3e6[13];
extern const char D_156e3f3[12];
extern const char D_156e3ff[12];
extern const char D_156e40b[12];
extern const char D_156e417[19];
extern const char D_156e42a[17];
extern const char D_156e43b[16];
extern const char D_156e44b[17];
extern const char D_156e45c[45];
extern const char D_156e489[24];
extern const char D_156e4a1[23];
extern const char D_156e4b8[50];
extern const char D_156e4ea[12];
extern const char D_156e4f6[10];
extern const char D_156e500[14];
extern const char D_156e50e[19];
extern const char D_156e521[16];
extern const char D_156e531[16];
extern const char D_156e541[13];
extern const char D_156e54e[17];
extern const char D_156e55f[15];
extern const char D_156e56e[18];
extern const char D_156e580[16];
extern const char D_156e590[14];
extern const char D_156e59e[20];
extern const char D_156e79a[20];
extern const char D_156edcd[12];
extern const char D_15968d4[5];
extern const char D_15a8d1c[13];
extern const char D_15a8d29[18];
extern const char D_15a8d3b[17];
extern const char D_15a8d4c[12];
extern const char D_15a8d58[17];
extern const char D_15a8d69[16];
extern const char D_15a8e34[6];
extern const char D_15acaf3[4];
extern const char D_15ae0f9[19];
extern const char D_15ae10c[19];
extern const char D_15ae11f[19];
extern const char D_15bd9ba[5];
extern const char D_15c8db4[7];
extern const char D_15c9dee[6];
extern const char D_15cb414[7];

extern const char D_156d7eb[9];
extern const char D_156d80b[10];
extern const char D_15b1dea[7];
extern const char D_156d815[27];
extern const char D_156d830[14];
extern const char D_156d83e[16];
extern const char D_15abfc2[8];
extern const char D_15a647d[39];
extern const char D_156d84e[46];
extern const char D_156d87c[49];
extern const char D_156d8ad[15];
extern const char D_156d8bc[11];
extern const char D_15be009[5];
extern const char D_15bdfea[6];
extern const char D_14ccd02[6];
extern const char D_14cccfe[4];
extern const char D_15cb21f[8];
extern const char D_156d8c7[15];
extern const char D_15a8d8d[7];
extern const char D_156d8d6[20];

Name D_57d6b8c(D_156d7eb, false);
Name D_57d6b88(D_156d80b, false);
Name D_57d713c(D_15cb414, false);
Name D_57d6ee4(D_15b1dea, false);
Name D_57d6b90(D_156d815, false);
Name D_57d6b9c(D_156d830, false);
Name D_57d6ba0(D_156d83e, false);
Name D_57d6d38(D_15abfc2, false);
Name D_57d6b7c(D_15a647d, false);
Name D_57d6b80(D_156d84e, false);
Name D_57d6b84(D_156d87c, false);
Name D_57d6be8(D_156d8ad, false);
Name D_57d6cc0(D_156d8bc, false);
Name D_57d6b98(D_15be009, false);
Name D_57d6b94(D_15bdfea, false);
Name D_57d6c08(D_14ccd02, false);
Name D_57d6c0c(D_14cccfe, false);
Name D_57d6d60(D_15cb21f, false);
Name D_57d6c10(D_156d8c7, false);
Name D_57d6fdc(D_15a8d8d, false);
Name D_57d6fe0(D_156d8d6, false);

/* destroyed by FUN_004a6e30 */
static Name D_57d6dd0[] = {Name(D_156d8ea, false), Name(D_156d8fd, false), Name(D_156d910, false),
                           Name(D_156d923, false), Name(D_156d8fd, false)};

Name D_57d6b74(D_15cb5dd, false);
Name D_57d6b78(D_15a8d8d, false);

/* destroyed by FUN_004a6f60 (one loop over the ten names); five pairs,
 * the first names searched first (FUN_0048fc20) */
static Name D_57d6d70[5][2] = {{Name(D_156d936, false), Name(D_156d953, false)},
                               {Name(D_156d970, false), Name(D_156d98d, false)},
                               {Name(D_156d9aa, false), Name(D_156d9c7, false)},
                               {Name(D_156d9e4, false), Name(D_156da01, false)},
                               {Name(D_156d970, false), Name(D_156d98d, false)}};

/* destroyed by FUN_004a6fd0 */
static Name D_57d6da0[] = {Name(D_156da1e, false), Name(D_156da3b, false), Name(D_156da58, false),
                           Name(D_156da75, false), Name(D_156da92, false), Name(D_156daaf, false),
                           Name(D_156dacc, false), Name(D_156dae9, false), Name(D_156da58, false),
                           Name(D_156da75, false)};

extern const char D_156db06[15];
extern const char D_156db15[16];
extern const char D_15cb266[10];

Name D_57d7140(D_156db06, false);
Name D_57d6fe8(D_156db15, false);
Name D_57d7144(D_15cb266, false);

/* destroyed by FUN_004a7040 */
static Name D_57d6ef0[] = {
    Name(D_156db25, false), Name(D_156db38, false), Name(D_156db53, false), Name(D_156db6e, false),
    Name(D_156db89, false), Name(D_156dba4, false), Name(D_156dbbf, false), Name(D_156dbde, false),
    Name(D_156dbfd, false), Name(D_156dc1c, false), Name(D_156dc3b, false), Name(D_156dc5a, false),
    Name(D_156dc79, false), Name(D_156dc98, false), Name(D_156dcb7, false), Name(D_156dcd6, false),
    Name(D_156dcf5, false), Name(D_156dd14, false), Name(D_156dd33, false), Name(D_156dd4d, false),
    Name(D_156dd67, false), Name(D_156dd86, false), Name(D_156dda5, false), Name(D_156ddc4, false),
    Name(D_156dde3, false), Name(D_156de02, false), Name(D_156de21, false), Name(D_156de40, false),
    Name(D_156de5f, false), Name(D_156de7e, false), Name(D_156de9d, false), Name(D_156deb7, false),
    Name(D_156ded1, false), Name(D_156deeb, false), Name(D_156df05, false), Name(D_156df20, false),
    Name(D_156df3b, false), Name(D_156df56, false), Name(D_156df71, false), Name(D_156df8c, false),
    Name(D_156dfa7, false), Name(D_156dfc2, false), Name(D_156dfdd, false), Name(D_156dff8, false),
    Name(D_156e013, false), Name(D_156e02d, false), Name(D_156e047, false), Name(D_156e053, false),
    Name(D_57d6b70)};

/* destroyed by FUN_004a70b0 */
static Entry004a0450 D_57d6fc0[] = {
    Entry004a0450(D_156e069, false), Entry004a0450(D_156e094, false),
    Entry004a0450(D_156e0b9, false), Entry004a0450(D_156e0df, false)};

/* destroyed by FUN_004a71b0 */
static Name D_57d6ed8[] = {Name(D_156e109, false), Name(D_156e11a, false), Name(D_57d6b70)};

extern const char D_156e12b[26];

Name D_57d6fe4(D_156e12b, false);

/* destroyed by FUN_004a7270 */
static Entry004a0450 D_57d6df0[] = {
    Entry004a0450(D_156e145, false), Entry004a0450(D_15acaf3, false),
    Entry004a0450(D_15968d4, false), Entry004a0450(D_156e148, false)};

/* destroyed by FUN_004a7370 */
static Valued004a0450 D_57d6b00[] = {
    {0, Name(D_15cb414, false)},  {1, Name(D_15c8db4, false)},  {2, Name(D_15a8d1c, false)},
    {3, Name(D_15a8d3b, false)},  {4, Name(D_15a8d29, false)},  {5, Name(D_15a8d69, false)},
    {6, Name(D_15a8d58, false)},  {7, Name(D_15a8d4c, false)},  {8, Name(D_15a8e34, false)},
    {9, Name(D_15c9dee, false)},  {10, Name(D_156e154, false)}, {11, Name(D_156edcd, false)},
    {12, Name(D_156e162, false)}, {-1, Name(D_57d6b70)}};

/* destroyed by FUN_004a73e0 */
static Pair004a0450 D_57d6e10[] = {
    {Name(D_156db6e, false), 2}, {Name(D_156db38, false), 2}, {Name(D_156db53, false), 2},
    {Name(D_156e17b, false), 2}, {Name(D_156e196, false), 2}, {Name(D_156e1b1, false), 2},
    {Name(D_156e1cc, false), 2}, {Name(D_156e1e7, false), 2}, {Name(D_156e202, false), 2},
    {Name(D_156e21d, false), 2}, {Name(D_156e239, false), 2}, {Name(D_156e255, false), 2},
    {Name(D_156e270, false), 2}, {Name(D_156e28b, false), 2}, {Name(D_156dd33, false), 2},
    {Name(D_156dd4d, false), 2}, {Name(D_156e2a6, false), 2}, {Name(D_156e2c0, false), 2},
    {Name(D_156e2da, false), 2}, {Name(D_156e2f4, false), 2}, {Name(D_156e30e, false), 2},
    {Name(D_156e328, false), 2}, {Name(D_156db25, false), 1}, {Name(D_156e342, false), 1},
    {Name(D_156e355, false), 1}};

/* destroyed by FUN_004a7450 */
static Valued004a0450 D_57d6bb0[] = {{0, Name(D_156e368, false)}, {1, Name(D_156e377, false)},
                                     {2, Name(D_15bd9ba, false)}, {3, Name(D_156e385, false)},
                                     {4, Name(D_156e38a, false)}, {5, Name(D_156e398, false)},
                                     {5, Name(D_57d6b70)}};

/* destroyed by FUN_004a7600 */
static Valued004a0450 D_57d6c60[] = {
    {0, Name(D_156e3a9, false)}, {1, Name(D_156e3b5, false)},  {2, Name(D_156e3c1, false)},
    {3, Name(D_156e3ce, false)}, {4, Name(D_156e368, false)},  {5, Name(D_156e377, false)},
    {6, Name(D_156e3d9, false)}, {7, Name(D_156e3e6, false)},  {8, Name(D_156e3f3, false)},
    {9, Name(D_156e3ff, false)}, {10, Name(D_156e40b, false)}, {9, Name(D_57d6b70)}};

/* destroyed by FUN_004a7670 */
static Valued004a0450 D_57d6cd0[] = {
    {0, Name(D_156e417, false)}, {1, Name(D_156e42a, false)},  {2, Name(D_156e43b, false)},
    {3, Name(D_156e44b, false)}, {4, Name(D_156e45c, false)},  {5, Name(D_156e489, false)},
    {6, Name(D_156e4a1, false)}, {7, Name(D_156e4b8, false)},  {8, Name(D_156e4ea, false)},
    {9, Name(D_156e4f6, false)}, {10, Name(D_156e500, false)}, {11, Name(D_156e50e, false)},
    {1, Name(D_57d6b70)}};

/* destroyed by FUN_004a76e0 */
static Valued004a0450 D_57d6d40[] = {{0, Name(D_156e521, false)},
                                     {1, Name(D_156e531, false)},
                                     {2, Name(D_156e541, false)},
                                     {1, Name(D_57d6b70)}};

/* destroyed by FUN_004a77e0 */
static Valued004a0450 D_57d6bf0[] = {
    {0, Name(D_15ae0f9, false)}, {1, Name(D_15ae10c, false)}, {2, Name(D_15ae11f, false)}};

/* destroyed by FUN_004a78a0 */
static Valued004a0450 D_57d6c20[] = {{0, Name(D_156e54e, false)}, {1, Name(D_156e55f, false)},
                                     {2, Name(D_156e56e, false)}, {3, Name(D_156e580, false)},
                                     {4, Name(D_156e79a, false)}, {5, Name(D_156e590, false)},
                                     {6, Name(D_156e59e, false)}};

extern const char D_156e5b2[10];
extern const char D_156e5bc[17];
extern const char D_156e5cd[13];
extern const char D_156e5da[13];

Name D_57d6fec(D_156e5b2, false);
Name D_57d6ff0(D_156e5bc, false);
Name D_57d6ff4(D_156e5cd, false);
Name D_57d6ff8(D_156e5da, false);

extern Type00503fb0 *D_5939080; /* derived name: the soldier node's type (leaf_0046a770.cpp) */
extern Type00503fb0 *D_581b510; /* derived name: GameObjectExt's type (func_00503fb0.cpp) */

/* the type and subtype of the record that marks a soldier whose parts are
 * let go at once: two of this file's objects (the initializer builds them at
 * 0x4a0dd9 and 0x4a0e17, from strings of 8 and 6 characters), not written
 * here with the initializer's other objects */

void FUN_0048af30(Object016b85e0 *entity, bool on, int unknown); /* derived name */

/* derived names: the script C function "Soldier_AddDropSoldierParts"'s work
 * (leaf_0046a770.cpp): when the name names a node of the type D_5939080
 * points to (or one derived from it), its first record (GameObjectExt) whose
 * type is D_57d6b74 is looked for among its components, and when that
 * record's subtype is D_57d6b78 the node is handed to FUN_0048af30 (off,
 * 0); the name is then added to the record's list at +0x190 under the
 * list's lock */
void FUN_0048acc0(Record057c9390_38_900 *record, const Name *name) /* derived name */
{
    if (Object016b85e0 *node = findNamed<Object016b85e0>(*name, D_5939080)) {
        unsigned next = 0;
        while (Object01343880 *component = node->findComponent(D_581b510, next)) {
            GameObjectExt *ext = static_cast<GameObjectExt *>(component);
            if (ext->name == D_57d6b74) {
                if (ext->name58 == D_57d6b78)
                    FUN_0048af30(node, false, 0);
                break;
            }
        }
    }
    record->dropParts190.lock.lock();
    record->dropParts190.add(*name);
    record->dropParts190.lock.unlock();
}

/* derived names: the node of the first name of a pair of D_57d6d70 in the
 * entity's tree, the pairs tried in order until one is found, then the same
 * for the second names, each search under the world's reader lock
 * (tlg_game_findnode.h); whatever was done with the nodes found is not in
 * this build. Called from slot 7 of Mode00accf60 (func_00accf60.cpp). */
void FUN_0048fc20(Object016b85e0 *entity) /* derived name */
{
    Object016b85e0 *found;
    int i = 0;
    do
        found = findNode(D_57d6d70[i][0], entity);
    while (++i < 5 && !found);
    i = 0;
    do
        found = findNode(D_57d6d70[i][1], entity);
    while (++i < 5 && !found);
}

extern Type00503fb0 *D_57db090; /* derived name: the component's type (leaf_0045e3a0.cpp) */

/* the name of the part FUN_0048f8f0 looks for: one of this file's objects
 * (the initializer builds it at 0x4a1a91, between the lists D_57d6ed8 and
 * D_57d6df0, from a string of 25 characters), not written here with the
 * initializer's other objects: a definition here would renumber the lists'
 * destructors the rows name */

/* derived names: the component of the type D_57db090 points to, as far as
 * FUN_0048f8f0 reads and writes it: a name at +0x88 (Component008043f0's,
 * leaf_008043f0.cpp) and an array of named parts at +0x47d8 */
struct Component0048f8f0 : public Object016b9108 { /* derived name */
    u8 unknown24[0x64];
    Name name88; /* +0x88 */
    u8 unknown8c[0x474c];
    Array05943280<Object016b9108 *> parts; /* +0x47d8 */
};

/* derived names: the node of a name of D_57d6dd0 in the entity's tree, the
 * names tried in order until one is found (tlg_game_findnode.h); its
 * parent's component of the type D_57db090 points to, when one of its parts
 * is named D_57d6fe4, has the name at +0x88 set to the fourth entry's of
 * D_57d6df0. Called by FUN_004315b0. */
void FUN_0048f8f0(Object016b85e0 *entity) /* derived name */
{
    Object016b85e0 *found = 0;
    for (int i = 0; i < 5; ++i) {
        found = findNode(D_57d6dd0[i], entity);
        if (found)
            break;
    }
    if (!found)
        return;
    Component0048f8f0 *component = static_cast<Component0048f8f0 *>(
        static_cast<Object016b9108 *>(found->parent->component(D_57db090)));
    if (!component)
        return;
    for (unsigned j = 0; j < component->parts.size(); ++j) {
        if (component->parts.at(j)->name == D_57d6fe4) {
            component->name88 = D_57d6df0[3].name;
            return;
        }
    }
}

extern const Name D_57d549c; /* derived name */
extern const Name D_57d52a0; /* derived name: the key of the weapon's kind record */
extern const Name D_57d6d1c; /* derived name */

void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */

/* derived names: the soldier's component takes up a weapon ("Soldier_
 * PickupWeapon", leaf_00468ed0.cpp): with one held already, whether it is
 * that one; else the int at +0x520 copied to +0x36c and, for a weapon, its
 * record under D_57d549c marked, its kind found from the name of its record
 * under D_57d52a0 in the list D_57d6b00 and, for the kinds 8 to 10, the
 * weapon handed to FUN_00431100 with its kind (8 first posting the record of
 * the owner's node under D_57d6d38 through FUN_004a6bf0, 8 and 9 marking
 * the kind's record). Whether it was taken. */
// NONMATCHING: 308 bytes of 305, single-unit, the blocks, calls and the answer's `and` of two
// flags the base's (round 1702E: the second record as the if statement's own variable, the
// returns inside it and `return false;` after it: the statement's exit number is the base's
// r12b, set behind the null test, the returned value its bl). Left: on the null record's way the
// base's bl still holds the held weapon's compare (`cmp rax, r13; sete bl` at 0x45c54b in the
// entry block, live across the calls; here that way's value is undefined, the compare stands in
// the held arm and the flags are bl and al), and the kind is in ebx where this build has r13d.
// A local for the compare before the held test changes nothing (InstCombine sinks it). An inline
// helper for the kind's part with `record && taken` gives one flag (round 1137E).
bool FUN_0045c530(Object01343880 *component, Object016b9108 *weapon) /* derived name */
{
    Object00431030 *self = static_cast<Object00431030 *>(component);
    if (self->weapon)
        return self->weapon == weapon;
    self->unknown36c = self->unknown520;
    if (!weapon)
        return true;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(weapon);
    if (GameObjectExt *record = FUN_002a45c0(node, &D_57d549c, 0))
        record->flags5c |= 1;
    if (GameObjectExt *record = FUN_002a45c0(node, &D_57d52a0, 0)) {
        int kind = -1;
        for (const Valued004a0450 *entry = D_57d6b00; entry->name.index; ++entry) {
            if (entry->name == record->name58) {
                kind = entry->value;
                break;
            }
        }
        switch (kind) {
        case 8:
            if (self->node) {
                if (GameObjectExt *owner = FUN_002a45c0(self->node, &D_57d6d38, 1))
                    FUN_004a6bf0(D_57d6d1c, D_57d6b88, owner->name58);
            }
            /* fall through */
        case 9:
            record->flags5c |= 1;
            /* fall through */
        case 10:
            FUN_00431100(self, weapon, kind);
            return true;
        default:
            return false;
        }
    }
    return false;
}
