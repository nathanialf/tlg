/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_findnode.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0045f8f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then its names, each registered with
 * Name's destructor (0x1331800), and 10 lists, each destroyed by the array
 * destructor the compiler writes for it, in this order. What reads the lists is not traced. */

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

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_156afba[15];
extern const char D_14b31ee[5];
extern const char D_14b31f3[6];
extern const char D_15cb21f[8];
extern const char D_15cb031[13];
extern const char D_15cb266[10];
extern const char D_15cb03e[12];
extern const char D_15cb026[11];
extern const char D_15c97b7[16];
extern const char D_15c97a7[16];
extern const char D_156afc9[15];
extern const char D_15c69de[19];
extern const char D_15adecf[10];
extern const char D_156afd8[6];
extern const char D_15abfc2[8];
extern const char D_1594000[11];
extern const char D_156afde[19];
extern const char D_156aff1[18];
extern const char D_15a77d1[8];
extern const char D_15cb414[7];
extern const char D_15c8db4[7];
extern const char D_15a6523[6];
extern const char D_15a8e34[6];
extern const char D_15a8d8d[7];
extern const char D_156b003[3];
extern const char D_156b006[3];
extern const char D_156b009[3];
extern const char D_15a7b38[22];
extern const char D_15a7af8[16];
extern const char D_15a813c[37];
extern const char D_156b00c[29];
extern const char D_15a85e3[18];
extern const char D_15a85f5[18];
extern const char D_15a8607[16];
extern const char D_15a8617[27];
extern const char D_15a8961[25];
extern const char D_15a897a[29];
extern const char D_15a8240[7];
extern const char D_15a8247[14];
extern const char D_15a8255[10];
extern const char D_15a825f[9];
extern const char D_156b029[13];
extern const char D_156b036[16];
extern const char D_15a7cc7[24];
extern const char D_156b046[11];
extern const char D_15a8c95[12];
extern const char D_156b051[15];
extern const char D_156b060[10];
extern const char D_156b06a[12];
extern const char D_156b076[10];
extern const char D_156b080[14];
extern const char D_156b08e[11];
extern const char D_156b099[17];
extern const char D_156b0aa[17];
extern const char D_156b0bb[29];
extern const char D_156b0d8[13];
extern const char D_156b0e5[8];
extern const char D_156b0ed[15];
extern const char D_156b0fc[14];
extern const char D_156b10a[15];
extern const char D_156b119[14];
extern const char D_15a638a[14];
extern const char D_156b127[20];
extern const char D_156b13b[7];
extern const char D_156b142[21];
extern const char D_156b157[7];
extern const char D_156b15e[19];
extern const char D_156b171[19];
extern const char D_156b184[19];
extern const char D_156b197[14];

Name D_57d55e0(D_15cb5dd, false);
Name D_57d55e4(D_15cb5e6, false);
Name D_57d4f60;
Name D_57d5334(D_156afba, false);
Name D_57d536c(D_14b31ee, false);
Name D_57d55e8(D_14b31f3, false);
Name D_57d5368(D_15cb21f, false);
Name D_57d537c(D_15cb216, false);
Name D_57d5384(D_15cb031, false);
Name D_57d5398(D_15cb266, false);
Name D_57d5394(D_15cafec, false);
Name D_57d5390(D_15cb03e, false);
Name D_57d5380(D_15cb026, false);
Name D_57d5388(D_15c97b7, false);
Name D_57d538c(D_15c97a7, false);
Name D_57d548c(D_156afc9, false);
Name D_57d522c(D_15c69de, false);
Name D_57d55ec(D_15adecf, false);
Name D_57d5264(D_156afd8, false);
Name D_57d5304(D_15abfc2, false);
Name D_57d52a0(D_15cb5dd, false);
Name D_57d549c(D_1594000, false);
Name D_57d5498(D_156afde, false);
Name D_57d5300(D_156aff1, false);
Name D_57d5298(D_15a77d1, false);
Name D_57d52f4(D_15cb414, false);
Name D_57d52fc(D_15c8db4, false);
Name D_57d54a4(D_15a6523, false);
Name D_57d5490(D_15a8e34, false);
Name D_57d5494(D_15a8d8d, false);
Name D_57d5270(D_156b003, false);
Name D_57d526c(D_156b006, false);
Name D_57d5268(D_156b009, false);
Name D_57d5320(D_15a7b38, false);
Name D_57d5338(D_15a7af8, false);
Name D_57d547c(D_15a813c, false);
Name D_57d531c(D_156b00c, false);
Name D_57d528c(D_15a85e3, false);
Name D_57d5484(D_15a85f5, false);
Name D_57d533c(D_15a8607, false);
Name D_57d527c(D_15a8617, false);
Name D_57d5284(D_15a8961, false);
Name D_57d5288(D_15a897a, false);
Name D_57d5480(D_15a8240, false);
Name D_57d5478(D_15a8247, false);
Name D_57d5488(D_15a8255, false);
Name D_57d5290(D_15a825f, false);
Name D_57d55f0(D_156b029, false);
Name D_57d55f4(D_156b036, false);
Name D_57d54e0(D_15a7cc7, false);
Name D_57d5278(D_156b046, false);
Name D_57d5280(D_15a8c95, false);
Name D_57d5330(D_156b051, false);
Name D_57d54b0(D_156b060, false);
Name D_57d54b4(D_156b06a, false);
Name D_57d51e8(D_156b076, false);
Name D_57d51ec(D_156b080, false);
Name D_57d5318(D_156b08e, false);
Name D_57d4f80(D_156b099, false);
Name D_57d4f84(D_156b0aa, false);
Name D_57d5294(D_156b0bb, false);
Name D_57d5158(D_156b0d8, false);
Name D_57d5274(D_156b0e5, false);
Name D_57d5250(D_156b0ed, false);
Name D_57d5254(D_156b0fc, false);
Name D_57d5258(D_156b10a, false);
Name D_57d525c(D_156b119, false);
Name D_57d54b8(D_15a638a, false);
Name D_57d54bc(D_156b127, false);
Name D_57d54c0(D_156b13b, false);
Name D_57d5308(D_156b142, false);
Name D_57d529c(D_156b157, false);
Name D_57d55f8(D_156b15e, false);
Name D_57d5314(D_156b171, false);
Name D_57d5310(D_156b184, false);
Name D_57d530c(D_156b197, false);

/* destroyed by FUN_004622a0 */
static Entry0045f8f0 D_57d52b0[] = {
    Entry0045f8f0(D_15c9da1, false), Entry0045f8f0(D_156b1a5, false),
    Entry0045f8f0(D_156b1ae, false), Entry0045f8f0(D_156b1b9, false),
    Entry0045f8f0(D_156b1cc, false), Entry0045f8f0(D_156b1df, false),
    Entry0045f8f0(D_156b1f0, false), Entry0045f8f0(D_156b1ff, false),
    Entry0045f8f0(D_156b206, false)};

extern const char D_156b212[21];
extern const char D_156b227[7];
extern const char D_15a8a5e[14];
extern const char D_156b22e[17];
extern const char D_156b23f[17];
extern const char D_15a82dd[15];
extern const char D_15a8a50[14];
extern const char D_156b250[10];
extern const char D_156b25a[11];
extern const char D_15a16ac[5];
extern const char D_156b265[19];
extern const char D_156b278[28];
extern const char D_156b294[23];
extern const char D_156b2ab[21];
extern const char D_156b2c0[24];
extern const char D_156e145[3];
extern const char D_156b2d8[30];
extern const char D_156b2f6[32];

Name D_57d5324(D_156b212, false);
Name D_57d5328(D_156b227, false);
Name D_57d532c(D_15a8a5e, false);
Name D_57d55fc(D_156b22e, false);
Name D_57d5260(D_156b23f, false);
Name D_57d5378(D_15a82dd, false);
Name D_57d5600(D_15a8a50, false);
Name D_57d5604(D_156b250, false);
Name D_57d5154(D_156b25a, false);
Name D_57d5150(D_15a16ac, false);
Name D_57d54a0(D_156b265, false);
Name D_57d5230(D_156b278, false);
Name D_57d5370(D_156b294, false);
Name D_57d5374(D_156b2ab, false);
Name D_57d54a8(D_156b2c0, false);
Name D_57d54ac(D_156e145, false);
Name D_57d5470(D_156b2d8, false);
Name D_57d5474(D_156b2f6, false);

/* destroyed by FUN_004624c0 */
static Entry0045f8f0 D_57d5340[] = {
    Entry0045f8f0(D_156b316, false), Entry0045f8f0(D_156b329, false),
    Entry0045f8f0(D_156b33a, false), Entry0045f8f0(D_156b34c, false),
    Entry0045f8f0(D_156b35a, false)};

/* destroyed by FUN_004625f0 */
static Entry0045f8f0 D_57d5210[] = {
    Entry0045f8f0(D_156b366, false), Entry0045f8f0(D_156b389, false),
    Entry0045f8f0(D_156b3aa, false), Entry0045f8f0(D_156b3d2, false)};

extern const char D_15a7e94[19];
extern const char D_15a7ea7[19];
extern const char D_156b3f8[6];
extern const char D_156b3fe[16];

Name D_57d5608(D_15a7e94, false);
Name D_57d560c(D_15a7ea7, false);
Name D_57d52f8(D_156b3f8, false);
Name D_57d5364(D_156b3fe, false);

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
            String01331840 text(D_156aef3, node->name.string());
            const Name target(text);
            component->target3c = target;
            component->flags |= 1;
        } else {
            component->target3c = D_57d4f60;
            component->flags |= 1;
        }
    }
}

/* derived name: the quarter a direction lies in as the node sees it: turned
 * back by the node's rotation, laid flat and made of unit length, the angle
 * from this file's VECTOR_Z about y: 0 ahead (from 315 to 45 degrees) and
 * without a node, 1, 2 and 3 the quarters after it */
unsigned FUN_0043c2f0(const Object016b85e0 *node, const Float4A &direction) /* derived name */
{
    if (!node)
        return 0;
    const Float4A &rotation = node->unknown140;
    Float4A local;
    FUN_01343bb0(&local, direction, Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const Object0020d4b0 turn(VECTOR_Z, normalized(Float4A(local.x, 0.0f, local.z, local.w)));
    const float heading = anglesOf(turn.rotation).y;
    const float angle = heading < 0.0f ? heading + 360.0f : heading;
    unsigned quarter = 0;
    if (angle < 45.0f)
        quarter = 0;
    else if (angle < 135.0f)
        quarter = 1;
    else if (angle < 225.0f)
        quarter = 2;
    else if (angle < 315.0f)
        quarter = 3;
    return quarter;
}
