/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016aa8e0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004fe0b0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in declaration order, 51 names,
 * each registered with Name's destructor (0x1331800), and a list, destroyed
 * by the array destructor the compiler writes for it (0x500740). What reads
 * them is not traced. */

extern const char D_1570139[26];
extern const char D_1570153[9];
extern const char D_157015c[8];
extern const char D_1570164[9];
extern const char D_157016d[20];
extern const char D_1570181[33];
extern const char D_15701a2[33];
extern const char D_15701c3[12];
extern const char D_15701cf[42];
extern const char D_15701f9[43];
extern const char D_1570224[33];
extern const char D_1570245[32];
extern const char D_1570265[32];
extern const char D_1570285[35];
extern const char D_15702a8[38];
extern const char D_15702ce[33];
extern const char D_15702ef[33];
extern const char D_1570310[34];
extern const char D_1570332[39];
extern const char D_1570359[38];
extern const char D_157037f[41];
extern const char D_15703a8[39];
extern const char D_15703cf[39];
extern const char D_15703f6[40];
extern const char D_157041e[10];
extern const char D_1570428[14];
extern const char D_1570436[14];
extern const char D_1570444[17];
extern const char D_1570455[20];
extern const char D_1570469[15];
extern const char D_1570478[15];
extern const char D_1570487[15];
extern const char D_1570496[18];
extern const char D_15704a8[16];
extern const char D_15704b8[16];
extern const char D_15704c8[14];
extern const char D_15706f8[7];
extern const char D_15abfbb[7];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca12f[10];
extern const char D_15ca27a[9];
extern const char D_15ca283[10];
extern const char D_15ca367[8];
extern const char D_15cb09c[10];
extern const char D_15cb0e9[10];
extern const char D_15cb21f[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d9cb0(D_15cb5dd, false);
Name D_57d9cb4(D_15cb5e6, false);
Name D_57d9cb8(D_15c627c);
Name D_57d9cbc(D_15c62a5);
Name D_57d9cc0;
Name D_57d9cc4(D_1570139, false);
Name D_57d9cc8(D_15ca367);
Name D_57d9b98(D_15ca27a);
Name D_57d9b94(D_15ca283);
Name D_57d9b90(D_1570153);
Name D_57d9b9c(D_15ca12f);
Name D_57d9ccc(D_15cb21f);
Name D_57d9ba8(D_157015c);
Name D_57d9cd0(D_1570164);
Name D_57d9ba0(D_15cb09c);
Name D_57d9ba4(D_15cb0e9);
Name D_57d9cd4(D_15cb5dd, false);
Name D_57d9cd8(D_15abfbb, false);
Name D_57d9cdc(D_157016d, false);
Name D_57d9ce0(D_1570181, false);
Name D_57d9ce4(D_15701a2, false);
Name D_57d9b3c(D_15706f8, false);
Name D_57d9b40(D_15701c3, false);
Name D_57d9ce8(D_15701cf);
Name D_57d9cec(D_15701f9);
Name D_57d9b48(D_1570224);
Name D_57d9b5c(D_1570245);
Name D_57d9cf0(D_1570265);
Name D_57d9b50(D_1570285);
Name D_57d9b4c(D_15702a8);
Name D_57d9b54(D_15702ce);
Name D_57d9b58(D_15702ef);
Name D_57d9cf4(D_1570310);
Name D_57d9cf8(D_1570332);
Name D_57d9cfc(D_1570359);
Name D_57d9d00(D_157037f);
Name D_57d9d04(D_15703a8);
Name D_57d9d08(D_15703cf);
Name D_57d9d0c(D_15703f6);
Name D_57d9b44(D_157041e);
Name D_57d9b60(D_1570428);
Name D_57d9b28(D_1570436);
Name D_57d9b2c(D_1570444);
Name D_57d9b30(D_1570455);
Name D_57d9b34(D_1570469);
Name D_57d9b38(D_1570478);
Name D_57d9bac(D_1570487);
Name D_57d9d10(D_1570496);
Name D_57d9d14(D_15704a8);
Name D_57d9d18(D_15704b8);

static Name D_57d9af0[] = {D_57d9b48, D_57d9b5c, D_57d9cf0, D_57d9b50, D_57d9b4c,
                           D_57d9b54, D_57d9b58, D_57d9cf4, D_57d9cf8, D_57d9cfc,
                           D_57d9d00, D_57d9d04, D_57d9d08, D_57d9d0c};

Name D_57d9b64(D_15704c8);

/* derived name: Object016aa8e0's constructor (FUN_004f3ad0, called by the
 * creator FUN_004f3970), in the file whose VECTOR_W it reads (0x57d9ae0):
 * the base's constructor, the fields from the list (the three arrays each
 * read the thread's heap for their owner's index), the part at +0x2f0 made
 * and reset, the member at +0x3a0 made, the kind of character set (11) and
 * the culling distance (40), then slot 9 (reset()) tail-called */
// NONMATCHING: the part's reset() inlines its array's clear() (hinted, cost
// 320 under 325), where the base calls FUN_004fef10 (0x4f3d35, no `esi`):
// that is a clear of an array of counted references of another element
// class (the row's Value004fef10) while the destructor releases the same
// member through 0x134f620, over Object016b9108. Object 1106 bytes, base
// 792: the 314 more are that inlined body; the rest not yet compared.
Object016aa8e0::Object016aa8e0(const Name &name)
    : Object016aaa40(name), turnSpeedRatio(1.0f), param_FallOkHeight(2.0f),
      param_HillClimingAngle(40.0f), param_LiveryPower(1.0f), unknown1b0(), baseMotionRatio(1.0f),
      unknown274(false), unknown290(VECTOR_W), unknown2a0(VECTOR_W), unknown380(0),
      unknown384(1.0f), bUseRideTrico(0), bUseShockBall(0), unknown390(false), unknown4f0(VECTOR_W),
      unknown510(false), unknown530(0), unknown534(0), bDbgPadControl(0), enableDebugDisp(0)
{
    for (int i = 0; i < 5; ++i)
        unknown200[i] = VECTOR_W;
    charaType = 0xb;
    cullingPlayerDistance = 40.0f;
    reset();
}
