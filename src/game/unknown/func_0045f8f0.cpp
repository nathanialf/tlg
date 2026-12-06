/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_findnode.h"
#include "tlg_game_string01331840.h"

/* derived names: FUN_0045f8f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies, then
 * its names, each registered with Name's destructor (0x1331800), and 10 lists,
 * each destroyed by the array destructor the compiler writes for it, in this
 * order. What reads the lists is not traced. */

// NONMATCHING: only the lists are written (the initializer FUN_0045f8f0, 0x27a8 bytes, also builds
// the vector constants and 98 single names, not written here).

/* an entry of 8 bytes, the name first: the initializer stores the name only
 * (the second word not traced) */
struct Entry0045f8f0 { /* derived name */

    template <size_t N> Entry0045f8f0(const char (&string)[N], bool add = true) : name(string, add)
    {
    }

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

/* a name with a value (1, 0, 0 in the one list) */
struct Valued0045f8f0 { /* derived name */
    Name name;          /* +0x0 */
    int value;          /* +0x4 */
};

/* a name with two values (the first 1 or 2, the second 0 to 3), 32 of them */
struct Record0045f8f0 { /* derived name */
    Name name;          /* +0x0 */
    int unknown4;       /* +0x4 */
    int unknown8;       /* +0x8 */
};

extern const char D_156b1a5[9];
extern const char D_156b1ae[11];
extern const char D_156b1b9[19];
extern const char D_156b1cc[19];
extern const char D_156b1df[17];
extern const char D_156b1f0[15];
extern const char D_156b1ff[7];
extern const char D_156b206[12];
extern const char D_156b316[19];
extern const char D_156b329[17];
extern const char D_156b33a[18];
extern const char D_156b34c[14];
extern const char D_156b35a[12];
extern const char D_156b366[35];
extern const char D_156b389[33];
extern const char D_156b3aa[40];
extern const char D_156b3d2[38];
extern const char D_156b40e[20];
extern const char D_156b422[19];
extern const char D_156b435[20];
extern const char D_156b449[30];
extern const char D_156b467[29];
extern const char D_156b484[29];
extern const char D_156b4a1[30];
extern const char D_156b4bf[29];
extern const char D_156b4dc[28];
extern const char D_156b4f8[28];
extern const char D_156b514[29];
extern const char D_156b531[31];
extern const char D_156b550[30];
extern const char D_156b56e[31];
extern const char D_156b58d[19];
extern const char D_156b5a0[30];
extern const char D_156b5be[29];
extern const char D_156b5db[29];
extern const char D_156b5f8[30];
extern const char D_156b616[36];
extern const char D_156b63a[35];
extern const char D_156b65d[35];
extern const char D_156b680[36];
extern const char D_156b6a4[27];
extern const char D_156b6bf[26];
extern const char D_156b6d9[26];
extern const char D_156b6f3[27];
extern const char D_156b70e[34];
extern const char D_156b730[33];
extern const char D_156b751[33];
extern const char D_156b772[34];
extern const char D_156b794[28];
extern const char D_156b7b0[27];
extern const char D_156b7cb[27];
extern const char D_156b7e6[28];
extern const char D_156b802[29];
extern const char D_156b81f[28];
extern const char D_156b83b[28];
extern const char D_156b857[29];
extern const char D_156b874[28];
extern const char D_156b890[27];
extern const char D_156b8ab[27];
extern const char D_156b8c6[28];
extern const char D_156b8e2[13];
extern const char D_156b8ef[12];
extern const char D_156b8fb[12];
extern const char D_156b907[13];
extern const char D_156b914[19];
extern const char D_156b927[18];
extern const char D_156b939[18];
extern const char D_156b94b[19];
extern const char D_156b95e[19];
extern const char D_156b971[18];
extern const char D_156b983[18];
extern const char D_156b995[19];
extern const char D_156b9a8[29];
extern const char D_156b9c5[11];
extern const char D_156b9d0[27];
extern const char D_156b9eb[26];
extern const char D_156ba05[27];
extern const char D_156ba20[26];
extern const char D_156ba3a[28];
extern const char D_156ba56[27];
extern const char D_156ba71[28];
extern const char D_156ba8d[27];
extern const char D_156baa8[32];
extern const char D_156bac8[31];
extern const char D_156bae7[28];
extern const char D_156bb03[27];
extern const char D_156d67b[14];
extern const char D_156d689[19];
extern const char D_15a7ee6[30];
extern const char D_15a7fff[14];
extern const char D_15c9da1[7];
extern const char D_15cafd4[11];
extern const char D_15cafdf[13];
extern const char D_15cafec[12];
extern const char D_15caff8[15];
extern const char D_15cb078[11];
extern const char D_15cb083[13];
extern const char D_15cb0c5[11];
extern const char D_15cb0d0[13];
extern const char D_15cb216[9];

/* destroyed by FUN_004622a0 */
static Entry0045f8f0 D_57d52b0[] = {
    Entry0045f8f0(D_15c9da1, false), Entry0045f8f0(D_156b1a5, false),
    Entry0045f8f0(D_156b1ae, false), Entry0045f8f0(D_156b1b9, false),
    Entry0045f8f0(D_156b1cc, false), Entry0045f8f0(D_156b1df, false),
    Entry0045f8f0(D_156b1f0, false), Entry0045f8f0(D_156b1ff, false),
    Entry0045f8f0(D_156b206, false)};

/* destroyed by FUN_004624c0 */
static Entry0045f8f0 D_57d5340[] = {
    Entry0045f8f0(D_156b316, false), Entry0045f8f0(D_156b329, false),
    Entry0045f8f0(D_156b33a, false), Entry0045f8f0(D_156b34c, false),
    Entry0045f8f0(D_156b35a, false)};

/* destroyed by FUN_004625f0 */
static Entry0045f8f0 D_57d5210[] = {
    Entry0045f8f0(D_156b366, false), Entry0045f8f0(D_156b389, false),
    Entry0045f8f0(D_156b3aa, false), Entry0045f8f0(D_156b3d2, false)};

/* destroyed by FUN_004626f0 */
static Name D_57d51a0[] = {Name(D_156b40e, false), Name(D_156b422, false), Name(D_156d689, false),
                           Name(D_156b435, false), Name(D_156b449, false), Name(D_156b467, false),
                           Name(D_156b484, false), Name(D_156b4a1, false), Name(D_156b4bf, false),
                           Name(D_156b4dc, false), Name(D_156b4f8, false), Name(D_156b514, false),
                           Name(D_156b531, false), Name(D_156b550, false), Name(D_15a7ee6, false),
                           Name(D_156b56e, false), Name(D_156d67b, false), Name(D_156b58d, false)};

/* destroyed by FUN_00462760 */
static Name D_57d51f0[] = {Name(D_156b5a0, false), Name(D_156b5be, false), Name(D_156b5db, false),
                           Name(D_156b5f8, false), Name(D_156b616, false), Name(D_156b63a, false),
                           Name(D_156b65d, false), Name(D_156b680, false)};

/* destroyed by FUN_00462940 */
static Record0045f8f0 D_57d4f90[] = {
    {Name(D_156b6a4, false), 1, 0}, {Name(D_156b6bf, false), 1, 3}, {Name(D_156b6d9, false), 1, 1},
    {Name(D_156b6f3, false), 1, 2}, {Name(D_156b70e, false), 2, 0}, {Name(D_156b730, false), 2, 3},
    {Name(D_156b751, false), 2, 1}, {Name(D_156b772, false), 2, 2}, {Name(D_156b794, false), 2, 0},
    {Name(D_156b7b0, false), 2, 3}, {Name(D_156b7cb, false), 2, 1}, {Name(D_156b7e6, false), 2, 2},
    {Name(D_156b802, false), 2, 0}, {Name(D_156b81f, false), 2, 3}, {Name(D_156b83b, false), 2, 1},
    {Name(D_156b857, false), 2, 2}, {Name(D_156b874, false), 2, 0}, {Name(D_156b890, false), 2, 3},
    {Name(D_156b8ab, false), 2, 1}, {Name(D_156b8c6, false), 2, 2}, {Name(D_156b8e2, false), 2, 0},
    {Name(D_156b8ef, false), 2, 3}, {Name(D_156b8fb, false), 2, 1}, {Name(D_156b907, false), 2, 2},
    {Name(D_156b914, false), 2, 0}, {Name(D_156b927, false), 2, 3}, {Name(D_156b939, false), 2, 1},
    {Name(D_156b94b, false), 2, 2}, {Name(D_156b95e, false), 2, 0}, {Name(D_156b971, false), 2, 3},
    {Name(D_156b983, false), 2, 1}, {Name(D_156b995, false), 2, 2}};

/* destroyed by FUN_004629b0 */
static Entry0045f8f0 D_57d5190[] = {Entry0045f8f0(D_15a7fff, false),
                                    Entry0045f8f0(D_156b9a8, false)};

/* destroyed by FUN_00462a30 */
static Valued0045f8f0 D_57d5110[] = {
    {Name(D_15cb216, false), 1}, {Name(D_15cb0c5, false), 0}, {Name(D_15cb078, false), 0}};

/* destroyed by FUN_00462af0 */
static Name D_57d54f0[] = {Name(D_15cb0d0, false), Name(D_15cb0c5, false), Name(D_15cb083, false),
                           Name(D_156b9c5, false), Name(D_15caff8, false), Name(D_15cafec, false),
                           Name(D_15cafdf, false), Name(D_15cafd4, false)};

/* destroyed by FUN_00462cd0 */
static Name D_57d5160[] = {Name(D_156b9d0, false), Name(D_156b9eb, false), Name(D_156ba05, false),
                           Name(D_156ba20, false), Name(D_156ba3a, false), Name(D_156ba56, false),
                           Name(D_156ba71, false), Name(D_156ba8d, false), Name(D_156baa8, false),
                           Name(D_156bac8, false), Name(D_156bae7, false), Name(D_156bb03, false)};

/* derived names: the component of the type D_581b260 points to, as far as
 * FUN_00454c70 reads it: the name of its target at +0x3c (leaf_0048fea0.cpp's
 * view) */
struct Component00454c70 : public Object016b9108 { /* derived name */
    u8 unknown24[0x18];
    Name target3c; /* +0x3c */
};

extern Type00503fb0 *D_581b260; /* derived name: the component's type */
extern const Name D_57d4f60;    /* derived name: the name of no target */
extern const char D_156aef3[];  /* derived name: the target name's format */

/* derived names: for each entry of the list at 0x57d5110 whose value is 1,
 * the node of the tree under `node` it names (FUN_0048fe20, under the
 * world's reader lock); that node's component of the type D_581b260 points
 * to is given a target: with the mode 1 the name formatted from the node's
 * own name, else the name at 0x57d4f60; bit 0 of its flags set.
 * NONMATCHING: mini (with func_00503fb0.cpp) 709 bytes as the base, 16/171 by position, every
 * block, call and the entry's address before the lock the base's (findNode, round 1125E);
 * registers only: the node kept in r13 and the text's address formed again in the mode-1 arm in
 * the base, where the build spills the node and keeps the text's address (hoisted to the
 * preheader) in a register. */
void FUN_00454c70(Object016b85e0 *node, int mode) /* derived name */
{
    if (!node)
        return;
    for (int i = 0; i < 3; ++i) {
        const Valued0045f8f0 &entry = D_57d5110[i];
        if (entry.value != 1)
            continue;
        Object016b85e0 *found = findNode(entry.name, node);
        if (!found)
            continue;
        Component00454c70 *component = static_cast<Component00454c70 *>(
            static_cast<Object016b9108 *>(found->component(D_581b260)));
        if (!component)
            continue;
        if (mode == 1) {
            String01331840 text;
            FUN_01331840(&text, D_156aef3, node->name.string());
            const Name target(text);
            component->target3c = target;
            component->flags |= 1;
        } else {
            component->target3c = D_57d4f60;
            component->flags |= 1;
        }
    }
}
