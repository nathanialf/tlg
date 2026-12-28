/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_charactersensorext.h"
#include "tlg_game_component002a45c0.h"
#include "tlg_game_names057d5190.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_direction.h"
#include "tlg_game_findnode.h"
#include "tlg_game_heading.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_manager004ae010.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object00441e80.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_object01345900.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a9b50.h"
#include "tlg_game_object016aa1b0.h"
#include "tlg_game_object016aa320.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016b3ae8.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_trophysetting.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: FUN_0045f8f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then its names, each registered with
 * Name's destructor (0x1331800), and 10 lists, each destroyed by the array
 * destructor the compiler writes for it, in this order. The lists of hits, of the
 * motions a hit waits for and of the things a trophy counts are read by FUN_0043c7b0. */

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

/* a hit's motion with its strength (1 or 2) and its side (0 to 3), 32 of them */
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
    const Float4A &rotation = node->unknown140.xyzw;
    Float4A local;
    FUN_01343bb0(&local, direction, Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const Object0020d4b0 turn(VECTOR_Z, normalized(Float4A(local.x, 0.0f, local.z, local.w)));
    const float heading = anglesOf(turn.rotation.xyzw).y;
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

extern Name D_57d5ecc;
extern Name D_57d6b88;
extern Name D_57d6b8c; /* derived name: "_soldier" */
extern Name D_57d6b9c; /* derived name: "RequestDelete" */
extern Name D_57d6d2c;
extern Name D_57d6d38;
extern Name D_57d8554;
extern Name D_57d85a0;

extern Type00503fb0 *D_57d5968;       /* derived name: Object016a9b50's type */
extern Type00503fb0 *D_5814678;       /* derived name: CharacterSensorExt's type */
extern Type00503fb0 *D_581b510;       /* derived name: GameObjectExt's type */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */
extern const Type00503fb0 *D_57d7b20; /* derived name: SoldierTargetCondor's type */

/* derived names: the soldier's motion codes: landing by the weapon, attacks by the hit's side,
 * strength and weapon, and the first state machine's steps */
static const int D_14efba0[3] = {
#include "gen/D_14efba0.inc"
};
static const int D_14efbd0[3][4] = {
#include "gen/D_14efbd0.inc"
};
static const int D_14efc00[3][4] = {
#include "gen/D_14efc00.inc"
};
static const int D_14efc30[3][4][4] = {
#include "gen/D_14efc30.inc"
};
static const int D_15572a0[4] = {
#include "gen/D_15572a0.inc"
};
static const int D_14f0ae0[8][9] = {
#include "gen/D_14f0ae0.inc"
};

/* derived names: an object with an array of names at +0x50 */
struct Object05827190 { /* derived name */
    u8 unknown0[0x50];
    Array05943280<Name> names; /* +0x50 */
};

extern Object05827190 *D_5827190;

/* derived names: the object the name at +0x9c8 names: the record at its +0x260 with a key */
struct Record0043fd4e { /* derived name */
    u8 unknown0[0x28];
    int key; /* +0x28 */
};

struct Named0043fd15 : Object016b9108 { /* derived name */
    u8 unknown24[0x23c];
    Record0043fd4e *record; /* +0x260 */
};

void FUN_00440600(SimpleSoldierAi2Ext *soldier);            /* derived name */
void FUN_00441010(SimpleSoldierAi2Ext *soldier, bool free); /* derived name */
void FUN_00441670(const Object016b9108 *object, const Name &first,
                  const Name &third);                                        /* derived name */
bool FUN_0045e660(SimpleSoldierAi2Ext *soldier);                             /* derived name */
void FUN_0048fc20(Object016b85e0 *entity);                                   /* derived name */
void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */
void FUN_004ae010(Manager004ae010 *manager, const Float4A &value,
                  Object016b9108 *object);                  /* derived name */
void FUN_004bc570(unsigned soldier, int state, bool force); /* derived name */
void FUN_00a1cd10(const char *name, int progress);          /* derived name */
void FUN_00ad7ec0(const Object016b9108 *from, const Object016b9108 *to,
                  int value);                                    /* derived name */
void FUN_00cb5f90(Trophies00cb5f90 *trophies, const char *name); /* derived name */

/* whether the name is one of the list's */
static inline bool isListed(const Name &name, const Name *names, int count) /* derived name */
{
    for (int i = 0; i < count; ++i)
        if (name == names[i])
            return true;
    return false;
}

static inline bool isListed(const Name &name, const Entry0045f8f0 *entries,
                            int count) /* derived name */
{
    for (int i = 0; i < count; ++i)
        if (name == entries[i].name)
            return true;
    return false;
}

/* derived name (tlg_game_names057d5190.h) */
bool isListed057d5190(const Name &name)
{
    return isListed(name, D_57d5190, 2);
}

static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

static inline float distanceXZ(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float z = a.z - b.z;
    return sqrtf(x * x + z * z);
}

/* the kind of the target while it was taken, else -1 */
static inline int targetKind(const SoldierTargetInfo *info) /* derived name */
{
    const SoldierTarget *target = info->activeTarget();
    return target ? target->kind : -1;
}

/* the target at +0x48 while it is shown and the state does not keep the soldier from it */
static inline SoldierTargetInfo *openTarget48(const SimpleSoldierAi2Ext *self) /* derived name */
{
    SoldierTargetInfo *other = self->targetInfo->shownTarget48();
    const State004590c0 *state = self->state390;
    return other && !(state && (state->unknown36 || state->unknown3c)) ? other : 0;
}

/* the soldier's subtype: the name it was given, else the SubType of its object's "soldier" record
 * (asked twice in a row, 0x43d71e and 0x43d75b) */
static inline const Name &subtypeName(const SimpleSoldierAi2Ext *self) /* derived name */
{
    if (self->name39c.index)
        return self->name39c;
    const GameObjectExt *record = FUN_002a45c0(self->node, &D_57d5304, 1);
    return record == 0 ? D_57d4f60 : record->name58;
}

static inline const Object00481ec0 *soldiersOf() /* derived name */
{
    return D_57c9390->world38->soldiers900;
}

/* whether a second kind of attack was asked for and may begin: a second before now or later */
static inline bool mayChange(const Machines00ad5370 *state) /* derived name */
{
    return state->target8 == 2 && state->currentc == -1;
}

/* whether the ray hits something with an index (PartBase0134af20's holdsPoint(), 0x43fadf) */
static inline bool hitsGround(const Object01345900 &query) /* derived name */
{
    const float fraction = query.member10.record20.unknown10;
    if (fraction < 0.0f || fraction > 1.0f)
        return false;
    const Holder0134af20 *holder =
        static_cast<const Holder0134af20 *>(query.member10.record20.unknown78.get());
    return holder && holder->unknown30 != 0;
}

/* whether the motion of that name is one of a hit */
static inline bool isHitMotion(const Name &name) /* derived name */
{
    for (int i = 0; i < 32; ++i) {
        if (D_57d4f90[i].name == name)
            return true;
    }
    return false;
}

/* a slope's weight a frame on: halved while the slope is within the limit, else 10 more */
static inline void leanWeight(float &weight, bool within) /* derived name */
{
    weight = within ? weight * 0.5f : weight + 10.0f;
}

/* a direction laid flat and made of unit length, its own w kept */
static inline Float4A normalizedXZ(const Float4A &v) /* derived name */
{
    const Float4A unit = normalized(Float4A(v.x, 0.0f, v.z, v.w));
    return Float4A(unit.x, unit.y, unit.z, v.w);
}

/* the direction from one point to another, laid flat and made of unit length in place, as the script's
 * Ai2GetNormalizeXZ does it (FUN_002a4ed0): w is stored by the difference, ahead of the length
 * (0x43e465, 0x43e5c3), read for its division behind it (0x43e500, 0x43e65d) and not written again */
static inline Float4A directionXZ(const Float4A &from, const Float4A &to) /* derived name */
{
    Float4A direction = to - from;
    direction.y = 0.0f;
    const Float4A unit = normalized(direction);
    direction.x = unit.x;
    direction.y = unit.y;
    direction.z = unit.z;
    return direction;
}

/* whether the soldier may throw what it holds at the target it has */
static inline bool mayThrow(const SimpleSoldierAi2Ext *self) /* derived name */
{
    const Object00481ec0 *soldiers = soldiersOf();
    if (!soldiers->unknown208)
        return false;
    const State00abf750 *mode = self->modes->mode;
    if (!mode || mode->kind != 3)
        return false;
    if (soldiers->namee8.index != 0)
        return false;
    const float time = soldiers->time44;
    const float since = time - soldiers->timef0;
    if (soldiers->unknown8) {
        if (since < 4.0f)
            return false;
    } else if (since < 2.0f) {
        return false;
    }
    if (!self->source || self->source->unknown4 == 2)
        return false;
    const SoldierTargetInfo *info = self->targetInfo->target50;
    if (!info || (info->recognitionFlags & 0x80))
        return false;
    if (info->unknown78 >= -15) {
        const Named0043fd15 *named = 0;
        if (self->name9c8.index)
            named = static_cast<const Named0043fd15 *>(usableNamed(self->name9c8));
        if (!named)
            return false;
        const int key = named->record->key;
        const Entry0043c7b0 *entry = soldiers->buckets78[key & 15];
        while (entry && entry->key != key)
            entry = entry->next;
        if (!entry || entry->value != 20)
            return false;
    }
    if (!self->motion340->holds(D_57d5280))
        return false;
    if (self->unknown348->time30 + 0.5f > time)
        return false;
    const Machines00ad5370 *state = self->unknown380;
    /* set in two ways, as the base has them (0x440305, 0x440536). Measured: a conditional expression
     * between the two is a load from a table of both */
    float reach;
    if (mayChange(state) && time - state->time10 >= -1.0f)
        reach = 3.5f;
    else
        reach = 3.0f;
    const float height = info->worldPosition().y - self->pos.y;
    if (height < -0.75f || height >= 2.0f)
        return false;
    return distanceXZ(self->pos, info->worldPosition()) <= reach;
}

/* the ground it stands on taken anew: false where it fell to its death, or fell or rose off the mesh;
 * its one user is FUN_0043c7b0 (its three ways out: 0x43d3da, 0x43d8e5, 0x43d98a) */
static inline bool stands(SimpleSoldierAi2Ext *self, const Float4A &pos,
                          float fall) /* derived name */
{
    Part0043c0c0_348 *part = self->unknown348;
    const Float4Data before = part->ground;
    const float now = self->time520;
    part->ground = pos;
    part->time3c = now;
    if (fall >= 17.0f) {
        if (const Object016b85e0 *node = self->node)
            postMessage(D_57d528c, node->name, D_57d5290);
        return false;
    }
    if ((fall >= 2.0f && !FUN_00441580(self, pos)) ||
        (fall < -2.0f && !self->state390->unknown3b &&
         !(FUN_00441580(self, pos) && FUN_004417e0(self, pos, before)))) {
        FUN_00441670(self->node, D_57d527c, D_57d5ecc);
        return false;
    }
    return true;
}

/* the soldier's step, once a frame: its target chosen, those before it at each queued target
 * counted, a fall and a landing, the point it looks at, the slope it leans on, a hit taken by its
 * strength and side, the motion codes of the frame, its weapon's next kind and its state's step;
 * whether it is in the state asked for. Every name here is derived. */
// NONMATCHING: about the base's 15943 bytes, the whole text; its frame, the count of those before
// it, the fall, the way back, the hit and the weapon but for registers, the places of blocks and two
// ways: the slope's third weight has one halving for the four sides (0x43de35) and + 10 three times,
// one of them for the last two (0x43de3f); guarded is tested again where the state sets it (0x43e891).
bool FUN_0043c7b0(SimpleSoldierAi2Ext *self) /* derived name */
{
    if (self->unknown48b) {
        self->unknown9d8 = 0;
        self->unknown4f0 = -HUGE_VALF;
    }

    SoldierTargetInfoManager *info = self->targetInfo;
    SoldierTargetInfo *chosen = info->target50;
    if (!chosen) {
        SoldierTargetInfo *other = openTarget48(self);
        if (other)
            chosen = self->part388->unknown44 ? other : 0;
    } else if (targetKind(chosen) != 0 && targetKind(chosen) != 1) {
        SoldierTargetInfo *other = openTarget48(self);
        if (other && targetKind(chosen) == 11)
            chosen = self->part388->unknown44 ? other : chosen;
    }
    self->held9a8.set(chosen);

    Part0043c0c0_348 *part = self->unknown348;
    part->unknown44 = part->unknown48;
    part->unknown48 = 0;
    part->unknown4c = part->unknown50;
    part->unknown50 = 0;
    part->unknown54 = 0;
    part->unknown58 = 0;
    part->unknown60 = 0;

    if (self->unknown48a) {
        FUN_00440600(self);
        return false;
    }
    if (self->unknown480 != 0)
        return false;
    const State00abf750 *mode = self->modes->mode;
    if (mode && mode->kind != -1 && mode->kind != 0 && mode->kind != 10 && mode->kind != 13)
        FUN_00440600(self);

    /* the soldiers nearer each queued target than this one */
    info = self->targetInfo;
    if (info->unknown60 + info->unknown64 != 0) {
        const int targets = info->targets.size();
        const Object00481ec0 *soldiers = soldiersOf();
        for (int i = 0; i < targets; ++i) {
            SoldierTargetInfo *target = info->targets.at(i);
            const SoldierTarget *taken = target->activeTarget();
            if (!taken || (taken->kind != 9 && taken->kind != 10))
                continue;
            const Object016b85e0 *node = taken->entity.get();
            const float reach = info->takes(node) ? 2.0f : 0.0f;
            const float own = distance(target->worldPosition(), self->pos) - reach;
            const SoldierTargetInfo *current = info->target50;
            int preceding = 0;
            const int count = soldiers->soldiers.size();
            for (int j = 0; j < count; ++j) {
                const SimpleSoldierAi2Ext *soldier = soldiers->soldiers.at(j).get();
                if (soldier == self)
                    continue;
                const float itsReach = soldier->targetInfo->takes(node) ? 2.0f : 0.0f;
                const Float4A &point = target->worldPosition();
                float length;
                int before = 0;
                if (soldier->standsBy(point, 1.0f, &length) && length - itsReach <= own)
                    before = 1;
                else if (own <= (target == current ? 1.0f : 2.0f))
                    before = distance(target->worldPosition(), soldier->pos) - itsReach <= own;
                preceding += before;
            }
            target->precedingCount = preceding;
        }
    }

    if (self->unknowna00 != 0) {
        if (soldiersOf()->time44 - self->timea04 < 1.2f)
            return false;
        self->unknowna00 = 0;
    }

    /* the fall */
    Motion0043c0c0 *motion = self->motion340;
    if (motion->holds(D_57d5274))
        self->time4ec = self->time520 + 0.2f;
    const Float4A &pos = self->pos;
    const float fall = self->unknown348->ground.y - pos.y;
    if (fall > 0.0f)
        self->fallHeight = fall;
    if (fall >= 100.0f) {
        if (self->node)
            FUN_004a6bf0(D_57d6b9c, D_57d6b8c, self->node->name);
        return false;
    }
    if (motion->unknowna0 == 0 && motion->unknowna4 >= 2) {
        int stands;
        if (motion->unknowna8.index) {
            const Object016b9108 *named = usableNamed(motion->unknowna8);
            stands = named && named->isKindOf(D_5939080)
                         ? static_cast<const Object016b85e0 *>(named)->unknown24 & 1
                         : 0;
        } else {
            const Object016b9108 *named = usableNamed(self->namea78);
            stands = named && named->isKindOf(D_581b510)
                         ? static_cast<const GameObjectExt *>(named)->unknown30
                         : self->namea78.index == 0;
        }
        if (!stands) {
            if (self->state390->unknown40) {
                FUN_00441010(self, true);
                return false;
            }
            if (self->unknown49b && subtypeName(self).index != 0)
                FUN_004bc570(subtypeName(self).index, 3, false);
            if (self->node)
                FUN_004a6bf0(D_57d6b9c, D_57d6b8c, self->node->name);
            return false;
        }
        FUN_00441010(self, false);
        if (self->motion340->holds(D_57d5278) && self->time4ec < self->time520) {
            int code = 0x4c;
            if (!(soldiersOf()->namee8 == self->name)) {
                code = 0x4a;
                if (self->unknown368 >= 8 && self->unknown368 <= 10)
                    code = D_14efba0[self->unknown368 - 8];
            }
            self->codes.push(code);
            return false;
        }
    } else {
        FUN_00441010(self, false);
        if (self->motion340->unknowna0 != 0 && !stands(self, pos, fall))
            return false;
    }

    /* the point it looks at */
    part = self->unknown348;
    const Float4A *look = 0;
    if (part->time80 >= soldiersOf()->time44) {
        look = &part->look90;
    } else if (part->unknown68 != 0) {
        look = &part->look70;
    } else if (const SoldierTargetInfo *held = self->held9a8.get()) {
        switch (targetKind(held)) {
        case 1:
            look = &self->part388->unknown0;
            break;
        case 11: {
            const SoldierTarget *target = held->soldierTarget.get();
            const Object016b85e0 *child = target->entity.get()->parent;
            look = child ? &child->unknown120 : &held->worldPosition();
            self->unknown54b = true;
            break;
        }
        default:
            if (self->history.size() >= 2) {
                /* the point 4 back on its way over its last points */
                const int count = self->history.size();
                float left = 4.0f;
                Float4A at = pos;
                Float4A behind;
                bool reached = false;
                for (int i = 0; i < count; ++i) {
                    const Float4A next = self->history.at(i);
                    const float length = distance(at, next);
                    if (left <= length) {
                        behind = at;
                        reached = true;
                        break;
                    }
                    left -= length;
                    at = next;
                }
                if (reached || left <= 0.0f) {
                    /* where the walk began: a value of its own, kept over the call and measured
                     * from again (0x43e591, 0x43ea27), where the target's direction reads the
                     * member (0x43e5b9) */
                    const Float4A start = pos;
                    const Float4A back = directionXZ(start, behind);
                    const Float4A toward = directionXZ(pos, held->worldPosition());
                    if (FUN_00441a50(toward, back) > 90.0f) {
                        float reach;
                        if (targetKind(held) != 0 || (held->recognitionFlags & 0x80) ||
                            held->unknown78 > 15) {
                            reach = 4.0f; /* the way that falls (0x43e738) */
                        } else {
                            reach = 8.0f;
                            if (degreesBetweenXYZ(normalizedXZ(toward), self->dirXZ) > 30.0f)
                                reach = 6.0f;
                        }
                        self->unknown54b = distanceXZ(start, held->worldPosition()) > reach;
                    }
                }
            }
            /* its position is asked for in two places, as in the base: where the type does not hold the flag is
             * known clear (0x43eacb), on the other ways it is tested again (0x43ead4). Measured: with one
             * call for both it is tested again on every way */
            if (targetKind(held) == 0 && !(held->recognitionFlags & 0x80))
                look = isA(held->soldierTarget.get(), D_57d84e0)
                           ? &static_cast<const SoldierTargetPlayer *>(held->soldierTarget.get())
                                  ->unknown60
                           : &held->worldPosition();
            else
                look = &held->worldPosition();
            break;
        }
    } else if (self->modes->mode && self->modes->mode->kind == 9) {
        look = &self->position;
        self->unknown54b = true;
    }
    if (!self->unknown54b) {
        motion = self->motion340;
        if (motion->unknownf8 > (motion->unknownd0 == 0 ? 0.25f : 0.1f) &&
            !self->part388->unknown44)
            self->unknown54b = true;
    }
    self->unknown54a = true;
    if (look) {
        self->look570 = *look;
    } else {
        self->look570 = self->pos + self->dirXZ * 10.0f;
        self->unknown54b = true;
    }

    /* the slope it leans on */
    motion = self->motion340;
    for (int i = 0; i < 32; ++i) {
        if (D_57d4f90[i].name == motion->name24) {
            self->hitLevel = D_57d4f90[i].unknown4;
            self->hitSide = D_57d4f90[i].unknown8;
            break;
        }
    }
    if (self->hitSide != -1 && self->leanSide != self->hitSide) {
        self->leanSide = self->hitSide;
        self->leanSmall = 0.0f;
        self->leanMiddle = 0.0f;
        self->leanLarge = 0.0f;
    }
    if (self->leanSide != -1 && (self->unknowna70 == 1 || motion->holds(D_57d5294))) {
        switch (self->leanSide) {
        case 0:
            leanWeight(self->leanSmall, motion->slope1d0 < 7.0f);
            leanWeight(self->leanMiddle, motion->slope1d0 < 14.0f);
            leanWeight(self->leanLarge, motion->slope1d0 < 25.0f);
            break;
        case 1:
            leanWeight(self->leanSmall, motion->slope1d4 > -7.0f);
            leanWeight(self->leanMiddle, motion->slope1d4 > -14.0f);
            leanWeight(self->leanLarge, motion->slope1d4 > -25.0f);
            break;
        case 2:
            leanWeight(self->leanSmall, motion->slope1d4 < 7.0f);
            leanWeight(self->leanMiddle, motion->slope1d4 < 14.0f);
            leanWeight(self->leanLarge, motion->slope1d4 < 25.0f);
            break;
        case 3:
            leanWeight(self->leanSmall, motion->slope1d0 > -7.0f);
            leanWeight(self->leanMiddle, motion->slope1d0 > -14.0f);
            leanWeight(self->leanLarge, motion->slope1d0 > -25.0f);
            break;
        }
    }
    if (self->node) {
        if (Object016a9b50 *component =
                static_cast<Object016a9b50 *>(self->node->component(D_57d5968))) {
            component->lean[0] = self->leanSmall;
            component->lean[1] = self->leanMiddle;
            component->lean[2] = self->leanLarge;
        }
    }

    /* a hit */
    if (soldiersOf()->time44 >= self->time4d4) {
        motion = self->motion340;
        if (self->hitSide != -1 && !isHitMotion(motion->name24)) {
            self->hitLevel = 0;
            self->hitSide = -1;
            self->hitUntil = -HUGE_VALF;
            self->askedSide = -1;
            self->askedSecondSide = -1;
            self->leanSide = -1;
            self->leanSmall = 0.0f;
            self->leanMiddle = 0.0f;
            self->leanLarge = 0.0f;
            self->unknowna70 = 0;
        }
        if (!(motion->hitKind == D_57d5298)) {
            const Object0043c7b0_e8 *hit = self->motion340->hit;
            const float force = self->motion340->hitForce;
            if (hit) {
                GameObjectExt *thrown = FUN_002a45c0(hit->node, &D_57d529c, 1);
                const GameObjectExt *interest = thrown ? FUN_002a45c0(hit->node, &D_57d52a0, 1) : 0;
                if (interest) {
                    if (isListed(interest->name58, D_57d52b0, 9)) {
                        thrown->name = D_57d4f60;
                        Object016ce308 *counts = D_57c9390->save108->PerpetualData.get();
                        const int count = ++counts->soldierItemHit;
                        if (count >= FUN_00a285e0()->soldierItemHit)
                            FUN_00cb5f90(D_5938c40->trophies, "TROPHY_Hit_Soldier_with_Barrel");
                        FUN_00a1cd10("TROPHY_Hit_Soldier_with_Barrel", counts->soldierItemHit);
                        FUN_00a26130(D_57c9390->save108);
                    }
                }
            }
            motion = self->motion340;
            bool busy = isListed(motion->name24, D_57d51a0, 18) || self->unknown484 ||
                        isListed(motion->name24, D_57d5160, 12) || force <= 0.0f;
            if (self->unknown9dc)
                busy = true;

            /* nothing is taken while it is busy but what was asked for */
            if (!busy || self->askedSide >= 0 || self->askedSecondSide >= 0) {
                unsigned level = 0;
                int side;
                bool second = false;
                bool listed = false;
                if (self->askedSide >= 0) {
                    level = 2;
                    side = self->askedSide;
                    self->askedSide = -1;
                } else if (self->askedSecondSide >= 0) {
                    level = 2;
                    side = self->askedSecondSide;
                    second = true;
                    self->askedSecondSide = -1;
                } else {
                    bool third = false;
                    if (motion->hitKind == D_57d52f4) {
                        second = true;
                        if (D_5827190)
                            listed = D_5827190->names.indexOf(Name(D_57d52f8)) >= 0;
                    } else {
                        third = motion->hitKind == D_57d52fc;
                    }
                    const float angle = self->motion340->hitAngle;
                    side = 0;
                    if (angle <= 315.0f && angle >= 45.0f) {
                        side = 1;
                        if (angle > 135.0f)
                            side = angle < 225.0f ? 3 : 2;
                    }
                    const int lastSide = self->hitSide;
                    if (second) {
                        if (!(soldiersOf()->namee8 == self->name)) {
                            FUN_00ad7ec0(self->unknownd68, 0, 2);
                            const SoldierTarget *target =
                                self->targetInfo->target40->activeTarget();
                            if (target && isA(target, D_57d84e0)) {
                                const SoldierTargetPlayer *player =
                                    static_cast<const SoldierTargetPlayer *>(target);
                                const bool held = player->names4f0.indexOf(D_57d85a0) >= 0;
                                if (listed || held) {
                                    level = 2 | (lastSide == side && self->hitLevel == 2);
                                } else {
                                    listed = false;
                                    const bool longEnough = player->unknown590 > 1.8f;
                                    const bool named = player->names508.indexOf(D_57d8554) >= 0;
                                    if (longEnough && named)
                                        level = (lastSide == side && self->hitLevel == 2) * 2 + 1;
                                }
                            }
                        }
                    } else if (third) {
                        FUN_00ad7ec0(self->unknownd68, 0, 6);
                        level = force >= 0.5f;
                    } else if (const Object0043c7b0_e8 *hit = self->motion340->hit) {
                        const GameObjectExt *kind = FUN_002a45c0(hit->node, &D_57d5300, 0);
                        if (!(kind && kind->name58 == D_57d5304)) {
                            const float speed = sqrtf(hit->velocity.x * hit->velocity.x +
                                                      hit->velocity.y * hit->velocity.y +
                                                      hit->velocity.z * hit->velocity.z);
                            const GameObjectExt *weight = FUN_002a45c0(hit->node, &D_57d5308, 1);
                            if (weight && weight->name58 == D_57d530c) {
                                if (speed > 2.5f)
                                    level = 3;
                                else if (speed > 1.5f)
                                    level = 2 | (lastSide == side && self->hitLevel == 2);
                            } else if (weight && weight->name58 == D_57d5310) {
                                if (speed > 2.5f)
                                    level = 2 | (lastSide == side && self->hitLevel == 2);
                                else if (speed > 1.5f)
                                    level = 2;
                            } else if (weight && weight->name58 == D_57d5314) {
                                if (speed > 2.5f)
                                    level = 2 | (lastSide == side && self->hitLevel == 2);
                                else if (speed > 1.5f)
                                    level = 1;
                            } else {
                                if (speed > 2.5f)
                                    level = 1 + (lastSide == side && self->hitLevel == 2);
                                else if (speed > 1.5f)
                                    level = 1;
                            }
                        }
                    }
                }

                const Object016a9b50 *component =
                    self->node
                        ? static_cast<const Object016a9b50 *>(self->node->component(D_57d5968))
                        : 0;
                bool guarded = component && component->unknown84 == 1;
                const State004590c0 *state = self->state390;
                if (state && state->unknown39)
                    guarded = true;
                int strength = level;
                if (guarded)
                    strength = FUN_0045e660(self) ? 0 : std::min(2u, level);
                if (!listed) {
                    if (state && !state->unknown31 && state->unknown48 == 2 &&
                        self->targetInfo->target40 && self->targetInfo->target40->activeTarget() &&
                        isA(self->targetInfo->target40->activeTarget(), D_57d84e0)) {
                        const SoldierTargetPlayer *player =
                            static_cast<const SoldierTargetPlayer *>(
                                self->targetInfo->target40->activeTarget());
                        const bool held = player->names4f0.indexOf(D_57d85a0) >= 0;
                        if (!(second && held))
                            strength = 0;
                    }
                    if (strength >= 3 && self->leanSmall < 100.0f)
                        strength = 2;
                }
                motion = self->motion340;
                const bool capped = motion->holds(D_57d4f84);
                if (strength > 1)
                    strength = capped ? 1 : strength;
                if (strength > 0 &&
                    (!FUN_0045e660(self) || motion->has(D_57d5318) || self->unknowna74 == 1)) {
                    if (self->unknowna74 == 1)
                        strength = std::max(strength, 2);
                    bool heavy = false;
                    if (self->node) {
                        const CharacterSensorExt *own = static_cast<const CharacterSensorExt *>(
                            self->node->component(D_5814678));
                        heavy = own && own->move.record0.type == 3;
                        if (heavy && self->hitSide == side)
                            strength = 3;
                    }
                    self->hitSide = side;
                    self->hitLevel = strength;
                    /* made ahead of the look-up and kept over its call (0x43ed3b, 0x43edac) */
                    const int row = strength - 1;
                    /* looked up again and its answer not read (0x43ed3f to 0x43ed9b) */
                    if (self->node)
                        self->node->component(D_5814678);
                    int code;
                    if (row == 2 && heavy) {
                        code = D_15572a0[side];
                    } else if (self->motion340->holds(D_57d4f80)) {
                        const Machines00ad5370 *machine = self->unknown380;
                        if (mayChange(machine) && soldiersOf()->time44 - machine->time10 >= -1.0f)
                            code = D_14efbd0[row][side];
                        else
                            code = D_14efc00[row][side];
                    } else {
                        const int weapon = self->unknown368;
                        code = D_14efc30[row][side][weapon == 8    ? 1
                                                    : weapon == 9  ? 2
                                                    : weapon == 10 ? 3
                                                                   : 0];
                    }
                    self->hitLevel %= 3;
                    if (code != -1) {
                        if (second) {
                            FUN_00441670(self->node, D_57d531c, D_57d4f60);
                            if (strength > 0 && self->node) {
                                if (const GameObjectExt *record =
                                        FUN_002a45c0(self->node, &D_57d6d38, 1))
                                    FUN_004a6bf0(D_57d6d2c, D_57d6b88, record->name58);
                            }
                        }
                        /* read once (0x43ef54), its members again behind the first store (0x43ef85) */
                        const Game057c9390 *game = D_57c9390;
                        self->time4d4 = game->world38->soldiers900->time44 + 0.6f;
                        self->hitUntil = self->hitLevel + game->world38->soldiers900->time44;
                        if ((unsigned)code <= 0x9a)
                            self->codes.pushOwned(code);
                    }
                }
            }
        }
    }

    /* the soldiers are read behind the test of self (0x43ec0c, 0x43f06d) and again below (0x43f093) */
    if (self && soldiersOf()->namee8 == self->name)
        self->timea80 = soldiersOf()->time44;

    /* the codes of the frame */
    const Object00481ec0 *soldiers = soldiersOf();
    if (soldiers->unknown50->unknown20 &&
        (self->unknown380->target >= 2 && self->unknown380->target <= 4) &&
        self->part388->unknown10 >= soldiers->time44)
        self->codes.push(0x4f);
    const Part016a9a38_388 *condor = self->part388;
    if ((condor->unknown48 != 0 ? condor->unknown40 : condor->unknown40 || condor->unknown3c > 2) ||
        condor->unknown45)
        self->codes.push(0x2c);
    if (self->unknown489 || soldiersOf()->unknown174) {
        const SoldierTargetInfo *near = self->targetInfo->target48;
        if (near && (near->recognitionFlags & 0x81) == 1) {
            bool moving = false;
            if (near->value64 > 0.0f) {
                moving = true;
            } else if (!self->unknown48b && self->history.size() != 0) {
                if (self->history.size() > 2) {
                    moving = true;
                } else {
                    const Float4A &last = self->history.at(self->history.size() - 1);
                    const float x = self->pos.x - last.x;
                    const float y = self->pos.y - last.y;
                    const float z = self->pos.z - last.z;
                    moving = x * x + y * y + z * z > 1.0f;
                }
            }
            if ((!moving || (self->part388->unknown18 <= 16.0f &&
                             fabsf(near->worldPosition().y - self->pos.y) <= 2.0f)) &&
                near->activeTarget() && isA(near->activeTarget(), D_57d7b20) &&
                static_cast<const SoldierTargetCondor *>(near->activeTarget())->unknown6f8) {
                const Float4A &point = self->part388->unknown0;
                const Float4A toward = normalized(
                    Float4A(point.x - self->pos.x, 0.0f, point.z - self->pos.z, point.w));
                if (toward.x * self->dirXZ.x + toward.y * self->dirXZ.y + toward.z * self->dirXZ.z >
                    0.5f) {
                    self->unknown348->time38 = soldiersOf()->time44;
                    self->codes.push(0x59);
                }
            }
        }
    }

    /* the weapon's next kind */
    Machines00ad5370 *machine = self->unknown380;
    const int wanted = machine->target8;
    bool ranged = (machine->current != -1 ? machine->current : machine->target) == 2;
    if (ranged) {
        const State004590c0 *flags = self->state390;
        if (flags && (flags->unknown36 || flags->unknown3c ||
                      (flags->unknown38 && !(self->targetInfo->target50 &&
                                             targetKind(self->targetInfo->target50) == 0))))
            ranged = false;
    }
    const int weapon = self->unknown368;
    /* the answer is a value of its own, stored and asked twice (0x43f674, 0x43f7d6): the second time in one
     * condition with ranged, which is tested again where it is known clear (0x43f707 to 0x43f7d1) */
    const bool changes = ranged != (weapon == 8); /* derived name */
    self->unknown486 = changes;
    int next = wanted;
    if (changes && self->motion340->holds(D_57d5280)) {
        if (!(mayChange(machine) && soldiersOf()->time44 - machine->time10 >= -1.0f)) {
            next = 0;
            if (ranged) {
                float wait = 10.0f;
                const SoldierTargetInfo *target = self->targetInfo->target50;
                if (target && targetKind(target) == 1) {
                    const int state = self->part388->unknown48;
                    wait = state == 3 ? 10.0f : state != 0 ? 5.0f : 10.0f;
                }
                next = wanted;
                if (weapon == -1 && self->time520 - self->time36c >= wait)
                    next = 1;
            }
        }
    }
    if (!ranged && !changes)
        next = mayThrow(self) ? 2 : 0;
    if (next != wanted) {
        machine->unknown14 = false;
        machine->currentc = next;
    }

    if (self->unknown9e0 > 0 && self->node) {
        if (self->unknown9e0 == 1) {
            float value = self->unknown9f0.x;
            if (value < 1.0f)
                value += 0.1f;
            else
                self->unknown9e0 = 0;
            self->unknown9f0.x = value;
            self->unknown9f0.y = value;
            self->unknown9f0.z = value;
        }
        FUN_0048fc20(self->node);
    }
    if (self->flags46c != 0 && soldiersOf()->namee8.index == 0) {
        if (self->flags46c & 3)
            FUN_00441670(self->node, D_57d5284, D_57d4f60);
        else if (self->flags46c & 4)
            FUN_00441670(self->node, D_57d5288, D_57d4f60);
    }

    bool arrived = true;
    machine = self->unknown380;
    if (machine->current == machine->target) {
        machine->current = -1;
    } else if (machine->current != -1) {
        if (machine->current == 0 || machine->target8 != 2) {
            const int code = D_14f0ae0[machine->target][machine->current + 1];
            if (code != -1)
                FUN_0043c0c0(self, code);
        }
        arrived = false;
    }
    self->unknown380->step(self);

    /* the ground between its feet asked for now and then */
    if (self->motion340->holds(D_57d5158) && self->time520 >= self->time514) {
        const float time = self->time520;
        const Float4A middle = (self->foot2a0 + self->foot2b0) * 0.5f;
        {
            Float4A start;
            start = self->pos;
            start.y = middle.y;
            CommandQueue05938c40 *queue = D_5938c40->queue;
            Object01345900 query;
            query.member10.rotation0 = start;
            query.member10.rotation10 = middle;
            query.unknown0 = 0x40a040;
            query.unknown4 = 0;
            queue->lockRead();
            queue->query(&query);
            queue->unlockRead();
            if (!hitsGround(query))
                FUN_004ae010(soldiersOf()->unknown88, middle,
                             soldiersOf()->unknown88->unknowna8.get());
        }
        soldiers = soldiersOf();
        const Value004aeee0 *value =
            static_cast<const Value004aeee0 *>(soldiers->unknown88->unknowna8.get());
        /* the last index is a value made ahead of the choice (0x43fc00 to 0x43fc17, no jump). Measured: with
         * the index clamped inside the choice, by std::min or written out, a jump stays */
        const int last = std::min(soldiers->count154 - 1, 7);
        self->time514 = time + value->spans50[soldiers->count154 > 0 ? last : 0].drawn();
    }
    return arrived;
}

/* derived names: whether the mesh's path from one point ends at the other:
 * false without the mesh at +0x228 or when the mesh does not find the
 * second point (FUN_00441580's search: an Object0134a810 of the point,
 * (0.01, 2, 0.01, 1) and the point at +0x110); else a path is searched from
 * the first to the second (an Object0134b370 with the object's +0x220 and
 * (3, 15, 3, 1) twice), and the answer is whether its last point is within
 * 2 of the found point in height and 0.5 of it on the ground; false for a
 * path of no points. Callers FUN_0044f9e0 (twice) and FUN_00459dc0. */
bool FUN_004417e0(SimpleSoldierAi2Ext *self, const Float4A &from,
                  const Float4Data &to) /* derived name */
{
    if (Mesh00912740 *mesh = self->mesh) {
        const Float4A extent(0.01f, 2.0f, 0.01f, 1.0f);
        Object0134a810 found(to, extent, &self->point110);
        FUN_00912740(mesh, &found);
        if (!found.unknown44Value())
            return false;
        Object0134b370 path(from, to, &self->point110);
        path.unknown38 = self->unknown220;
        path.unknown50 = Float4A(3.0f, 15.0f, 3.0f, 1.0f);
        path.unknown60 = Float4A(3.0f, 15.0f, 3.0f, 1.0f);
        FUN_00912740(self->mesh, &path);
        const int count = path.points().size();
        if (count > 0) {
            const Vec4 &last = path.points().at(count - 1);
            if (fabsf(lane(last, 1) - found.hit[1]) > 2.0f)
                return false;
            const float x = found.hit[0] - lane(last, 0);
            const float z = found.hit[2] - lane(last, 2);
            return sqrtf(x * x + z * z) <= 0.5f;
        }
    }
    return false;
}

/* derived name: the angle in degrees between two directions laid flat */
float FUN_00441a50(const Float4A &a, const Float4A &b) /* derived name */
{
    return degreesBetweenXYZ(normalizedXZ(a), normalizedXZ(b));
}

/* derived name: the angle in degrees between the soldier's direction and another laid flat */
float FUN_00441cd0(SimpleSoldierAi2Ext *self, const Float4A &direction) /* derived name */
{
    return degreesBetweenXYZ(normalizedXZ(direction), self->dirXZ);
}

/* derived names: the way to go in a direction: the direction as it is, and true,
 * where none of the three sectors around it has a weight; else the direction laid
 * flat and turned about the y axis by the object's turn, an eighth of a circle at
 * most, and false (two call sites in FUN_004422b0) */
bool FUN_00442000(Object00441e80 *self, const Float4A &direction, Float4A &way) /* derived name */
{
    Float4A flat = direction;
    flat.y = 0.0f;
    const Float4A unit = normalized(flat);
    flat.x = unit.x;
    flat.y = unit.y;
    flat.z = unit.z;
    way = flat;
    const int sector = sectorOf(direction.unaligned());
    bool clear = true;
    bool found = false;
    for (int i = -1; i <= 1 && !found; ++i) {
        found = self->sectors[(sector + 8 + i) % 8].weight > 0.0f;
        if (found)
            clear = false;
    }
    if (!clear) {
        const float angle = std::min(1.0f, std::max(self->turn, -1.0f)) * 0.785398185f;
        const float cosine = cosf(angle);
        const float sine = sinf(angle);
        const float x = way.x;
        const float z = way.z;
        way.x = x * cosine + z * sine;
        way.z = -x * sine + z * cosine;
        return false;
    }
    way = direction;
    return true;
}

/* derived names: FUN_0044e770 (4714 bytes) works out the point the object
 * goes to from its position; not written */
Float4 FUN_0044e770(SimpleSoldierAi2Ext *self, const Float4 &position, Float4A *unknown270,
                    const Source00459a00 *source);

/* derived name: whether the mesh finds a point: false without the mesh at
 * +0x228; else an Object0134a810 made from the point given, (0.01, 2, 0.01,
 * 1) and the point at +0x110 is handed to FUN_00912740, and the answer is
 * whether its int at +0x44 is not zero. In line in FUN_0044e520 (0x44e67c to
 * 0x44e728) and called by FUN_00ac7c90 (0xac7d11), another file's. */
bool FUN_00441580(SimpleSoldierAi2Ext *self, const Float4A &point) /* derived name */
{
    if (Mesh00912740 *mesh = self->mesh) {
        const Float4A extent(0.01f, 2.0f, 0.01f, 1.0f);
        Object0134a810 query(point, extent, &self->point110);
        FUN_00912740(mesh, &query);
        return query.unknown44Value() != 0;
    }
    return false;
}

/* derived name: the target set from the object where it stands: the nine
 * values' defaults, the object's position and direction (and the opposite
 * direction), no names, and whether the mesh finds the position
 * (FUN_00441580, in line in the base). */
void FUN_0044e520(SimpleSoldierAi2Ext *self) /* derived name */
{
    Target00459a00 *target = self->target;
    target->unknown70 = 0.0f;
    target->unknown74 = 0.0f;
    target->unknown78 = 0.1f;
    target->unknown7c = 360.0f;
    target->unknown80 = 0.0f;
    target->unknown84 = 0.1f;
    target->unknown88 = 360.0f;
    target->unknown8c = 180.0f;
    target->unknown90 = 1;
    target->position50 = self->pos;
    target->opposite60.set(-self->dirXZ.x, -self->dirXZ.y, -self->dirXZ.z, self->dirXZ.w);
    target->position30 = self->pos;
    target->direction40 = self->dirXZ;
    target->name94.release();
    target->name98.release();
    target->name9c.release();
    target->unknowna0 = 0;
    target->founda4 = FUN_00441580(self, self->pos);
    target->unknowna8 = 0;
    target->unknownac = 0;
}

/* derived names: whether the object has arrived (called twice by
 * FUN_0044f9e0): a source of kind 0x14 sets the target at once; otherwise
 * the point to go to is within 2 of the position in height and within the
 * source's reach (1 with none) across. */
bool FUN_00459a00(SimpleSoldierAi2Ext *self) /* derived name */
{
    const Source00459a00 *source = self->source;
    if (source && source->kind == 0x14) {
        FUN_0044e520(self);
        self->target->unknown8c = self->source->unknown24;
        return true;
    }
    const Float4 position(self->position);
    const Float4 goal = FUN_0044e770(self, position, &self->unknown270, source);
    const float reach = self->source ? self->source->reach : 1.0f;
    const float dy = position.y - goal.y;
    if (dy > 2.0f || dy < -2.0f)
        return false;
    const float dx = goal.x - position.x;
    const float dz = goal.z - position.z;
    return sqrtf(dx * dx + dz * dz) <= reach;
}
