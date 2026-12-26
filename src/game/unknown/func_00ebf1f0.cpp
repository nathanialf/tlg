/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_direction.h"
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_distance.h"
#include "tlg_game_log.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object00eb3c90.h"
#include "tlg_game_object00f0e560.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ba7c0.h"
#include "tlg_game_object016ba7f8.h"
#include "tlg_game_object016d3628.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_rows0134b9f0.h"
#include "tlg_game_soundlistenerext.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_sndx.h"

/* derived name: a turned frame's inverse by cofactors, the unit's axes where the determinant's size
 * is not over 1e-5. A text of its own beside inverse() of tlg_game_vector.h, by the base's bytes: the
 * first row's four cofactors are made once, for the determinant and for the result (0xeb8095,
 * 0xeb80b9, 0xeb80ee, 0xeb8115), where FUN_01343ce0 makes one again; and the product with the first
 * row's element is added last in the second to fourth of them (0xeb80b9, 0xeb80ee, 0xeb8115) and in
 * the result's third and fourth rows (0xeb828f to 0xeb8394). The
 * size is taken by a comparison (0xeb811d to 0xeb812f), not by fabsf() as inverseOf()'s is. The
 * executable has the same cofactors, comparison and bound a second time at 0xd4fa51 (FUN_00d4f420) */
static inline Matrix01343ce0 inverseOfFrame(const Matrix01343ce0 &matrix)
{
    const Float4A *m = matrix.rows;
    Matrix01343ce0 result;
    const float zw01 = m[0][2] * m[1][3] - m[0][3] * m[1][2];
    const float zw02 = m[0][2] * m[2][3] - m[0][3] * m[2][2];
    const float zw03 = m[0][2] * m[3][3] - m[0][3] * m[3][2];
    const float zw12 = m[1][2] * m[2][3] - m[1][3] * m[2][2];
    const float zw13 = m[1][2] * m[3][3] - m[1][3] * m[3][2];
    const float zw23 = m[2][2] * m[3][3] - m[2][3] * m[3][2];
    /* the determinant takes each cofactor's product as the cofactor is made (0xeb80bd, 0xeb80dd,
     * 0xeb8104, 0xeb811d) */
    const float cofactor0 = m[1][1] * zw23 - m[2][1] * zw13 + m[3][1] * zw12;
    float determinant = m[0][0] * cofactor0;
    const float cofactor1 = m[3][1] * zw02 - m[2][1] * zw03 + m[0][1] * zw23;
    determinant -= m[1][0] * cofactor1;
    const float cofactor2 = m[3][1] * zw01 - m[1][1] * zw03 + m[0][1] * zw13;
    determinant += m[2][0] * cofactor2;
    const float cofactor3 = m[2][1] * zw01 - m[1][1] * zw02 + m[0][1] * zw12;
    determinant -= m[3][0] * cofactor3;
    if ((determinant > 0.0f ? determinant : -determinant) > 1e-5f) {
        const float xy01 = m[0][0] * m[1][1] - m[0][1] * m[1][0];
        const float xy02 = m[0][0] * m[2][1] - m[0][1] * m[2][0];
        const float xy03 = m[0][0] * m[3][1] - m[0][1] * m[3][0];
        const float xy12 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
        const float xy13 = m[1][0] * m[3][1] - m[1][1] * m[3][0];
        const float xy23 = m[2][0] * m[3][1] - m[2][1] * m[3][0];
        const float scale = 1.0f / determinant;
        const float negatedScale = -scale;
        result.rows[0][0] = cofactor0 * scale;
        result.rows[0][1] = cofactor1 * negatedScale;
        result.rows[0][2] = cofactor2 * scale;
        result.rows[0][3] = cofactor3 * negatedScale;
        result.rows[1][0] = (m[1][0] * zw23 - m[2][0] * zw13 + m[3][0] * zw12) * negatedScale;
        result.rows[1][1] = (m[0][0] * zw23 - m[2][0] * zw03 + m[3][0] * zw02) * scale;
        result.rows[1][2] = (m[0][0] * zw13 - m[1][0] * zw03 + m[3][0] * zw01) * negatedScale;
        result.rows[1][3] = (m[0][0] * zw12 - m[1][0] * zw02 + m[2][0] * zw01) * scale;
        result.rows[2][0] = (m[3][3] * xy12 - m[2][3] * xy13 + m[1][3] * xy23) * scale;
        result.rows[2][1] = (m[3][3] * xy02 - m[2][3] * xy03 + m[0][3] * xy23) * negatedScale;
        result.rows[2][2] = (m[3][3] * xy01 - m[1][3] * xy03 + m[0][3] * xy13) * scale;
        result.rows[2][3] = (m[2][3] * xy01 - m[1][3] * xy02 + m[0][3] * xy12) * negatedScale;
        result.rows[3][0] = (m[1][2] * xy23 - m[2][2] * xy13 + m[3][2] * xy12) * negatedScale;
        result.rows[3][1] = (m[3][2] * xy02 - m[2][2] * xy03 + m[0][2] * xy23) * scale;
        result.rows[3][2] = (m[3][2] * xy01 - m[1][2] * xy03 + m[0][2] * xy13) * negatedScale;
        result.rows[3][3] = (m[2][2] * xy01 - m[1][2] * xy02 + m[0][2] * xy12) * scale;
    } else {
        result.rows[0] = VECTOR_X.floats();
        result.rows[1] = VECTOR_Y.floats();
        result.rows[2] = VECTOR_Z.floats();
        result.rows[3] = VECTOR_W.floats();
    }
    return result;
}

/* derived names: FUN_00ebf1f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then a name from the string at 0x15c1a52
 * ("underwater_common_v01"), registered with Name's destructor (0x1331800),
 * and the file's module (tlg_game_module00cb57e0.h) under the name at
 * 0x15c1a68 ("sndx") with the table of one named function at 0x16bead0, its
 * destructor registered last (a tail call). The table is not defined here,
 * as func_01078a90.cpp's. */

extern const char D_15c1a52[22];

Name D_5a8de9c(D_15c1a52, false);

extern const char D_15c1a68[5];

/* derived name: the table of the module's named functions */
extern const ModuleFunction00cb57e0 D_16bead0[1];

Module00cb57e0 D_5a8dd20(D_15c1a68, D_16bead0, 1); /* derived name: the file's module */

/* One body at six places of FUN_00eb6be0 (0xeb8417, 0xebaaa5, 0xebab25,
 * 0xebac24, 0xebac96, 0xebad21): unless the instance's state has bit 7
 * (FUN_00ed8100, `test al, 0x80` at 0xeb8428) the value goes to
 * FUN_00ed7b50 with the entry's handle, the owner's and the owner's id
 * (0xeb8430 to 0xeb8443); below 0 the emitter's +0x68 becomes 1 (0xeb8458)
 * and the state's low eleven bits are printed, the state asked again for
 * each (`cdqe; bt rax, rbx; sbb edx, edx; and edx, 1` with a 64-bit count,
 * 0xeb8464 to 0xeb8489), then the text "\n" (0x14b3b19) twice (0xeb848b to
 * 0xeb84a1). The id and the value are read where the body uses them, behind
 * the state's test (`mov edx, [rbx+0x74]` at 0xebad44, `vmovss xmm0,
 * [r12+0xf8]` at 0xebad47, behind the call of 0xebad2c): a macro's
 * arguments. As an in-line member of the emitter's class taking the value
 * by reference (round 2544E, tags e48 and e49) the compiler left it out of
 * line at all six. The prints' first argument is INFERRED from the rowed
 * callers of FUN_00c831d0 (FUN_0061adc0 and three more hand `this`); the
 * base sets no rdi ahead of the calls here. The loop's bound is the
 * library's count kInstanceStateBits, declared beside the state's getter
 * and defined in the getter's unit: the base keeps one rolled turn with
 * `cmp rbx, 0xb` at every site (0xeb8485). */
#define SET_VARIABLE(index, value) /* derived name */                                              \
    do {                                                                                           \
        if (!(FUN_00ed8100(entry->handle()) & 0x80)) {                                             \
            if (FUN_00ed7b50(entry->handle(), owner->handle, owner->variables20[index], value) <   \
                0) {                                                                               \
                emitter->unknown68 = 1;                                                            \
                for (u64 bit = 0; bit < kInstanceStateBits; ++bit)                                 \
                    FUN_00c831d0(this, "%d ",                                                      \
                                 (FUN_00ed8100(entry->handle()) & (1ULL << bit)) != 0);            \
                FUN_00c831d0(this, "\n");                                                          \
                FUN_00c831d0(this, "\n");                                                          \
            }                                                                                      \
        }                                                                                          \
    } while (0)

/* derived name: a turn's part of a whole, in 0 to 1: the product less its
 * whole part, plus 1.0 when the product is below 0 (`vcvttss2si`,
 * `vcvtsi2ss`, `vsubss`, `vcmpless`, `vaddss`, `vblendvps`: 0xeb98c7 to
 * 0xeb98dc, 0xeb98fd to 0xeb9912 and 0xeb9975 to 0xeb998a: three sites of
 * FUN_00eb6be0). NOT MEASURED: its callers' results have no reader yet */
static float fraction(float value) /* derived name */
{
    const float part = value - (float)(int)value;
    return value >= 0.0f ? part : part + 1.0f;
}

/* FUN_00eb6be0 stands in this file by the addresses it reads: the file's own VECTOR_X,
 * VECTOR_Y, VECTOR_Z and VECTOR_W (0x5a8dd60 to 0x5a8dd9c: 0xeb7a0e, 0xeb861e, 0xeb938c),
 * which the initializer above fills; its names dirLevel0 to dirAngle1 (0x5a8dda8 to
 * 0x5a8ddd8) lie between them and the file's VECTOR_ZERO (0x5a8dea0) */

/* derived name: an emitter ended under its parent's own name: one statement
 * at three places of FUN_00eb6be0 (0xeb7259 to 0xeb72b3, 0xeb72c3 to 0xeb7319
 * and 0xeb76ec to 0xeb7742), the name released behind the call at each
 * (0xeb727c, 0xeb72e6, 0xeb770f) and its place in the frame shared with other
 * locals (`lea rbx, [rsp+0x220]` at 0xeb725d and 0xeb72c7, `lea rbx,
 * [rsp+0x270]` at 0xeb76f0) */
static void endUnderParent(Object00eb3c90 *manager, Object016ba7f8 *emitter) /* derived name */
{
    manager->FUN_00eb6660(emitter, emitter->FUN_0057e840());
}

/* derived name: an emitter ended with no parent's name, under "standalone"
 * (0xeb6c25 to 0xeb6c8c): the name released behind the call and ahead of
 * FUN_00c5a160 (0xeb6c64 to 0xeb6c8c, the call at 0xeb6c9a), its place in the
 * frame the one the other ended emitters' names take (`lea rdx, [rsp+0x220]`
 * at 0xeb6c4a): the frame is this function's only witness */
static void endStandalone(Object00eb3c90 *manager, Object016ba7f8 *emitter) /* derived name */
{
    manager->FUN_00eb6660(emitter, Name("standalone"));
}

/* derived names: one emitter's turn in the sound manager's pass over its
 * emitters' list (called once, 0xebd4a2 in FUN_00ebbba0). An emitter that
 * has been given up (+0x68 set) or whose state at +0x6c is past 2 (an
 * unsigned compare, `jb` at 0xeb6c1f) is put on the ended list under the
 * name "standalone" (FUN_00eb6660, 0xeb6c5f) and handed to FUN_00c5a160
 * (0xeb6c9a); nothing is given back (eax is not set ahead of the one `ret`,
 * 0xeb6cbf).
 * An emitter with a sound whose owner holds a handle of the runtime
 * (0xeb6cc0 to 0xeb6cd7) keeps one entry of the manager's list at +0x2a8 for
 * that owner: an entry made for another owner is marked and deleted
 * (0xeb6ce3 to 0xeb6d04), a new one built in line (0xeb6d07 to 0xeb6d95: the
 * list entry's constructor and Object016beae0's). An entry whose handle is
 * -5 ends the turn (0xeb6d9e). The listener is the emitter's own, else the
 * manager's, else the world's (0xeb6da7 to 0xeb6dd5); one without the word
 * at +0x48 ends the turn (0xeb6dea). The three are typed members, not
 * look-ups, and meet in one load with no adjustment (0xeb6ddb): each is a
 * SoundListenerExt at its declaration (the emitter's +0x50, the manager's
 * +0x160, the world's +0x2d8).
 * An entry with no handle (`js 0xeb7039` at 0xeb6dfa) starts the sound:
 * request 3 of the owner's resource played, by the emitter's soundFx when
 * it names one (FUN_00ed6c20, 0xeb7062) and by its place otherwise
 * (FUN_00ed6a80, 0xeb7076); the instance's handle is stored in the entry at
 * once (0xeb707d) and, when it is none, the emitter is put on the ended
 * list under its own name (slot 11, 0xeb726b; FUN_00eb6660, 0xeb7277) and
 * the turn ends (0xeb72be). Else the handle is stored again with the second
 * handle's -1 and the three stores of +0x34 (0xeb7089 to 0xeb70a1), and an
 * emitter with an xfade has the instance's crossfader set by name
 * (sceSndxInstanceSetXfaderByName in line, 0xeb70b4 to 0xeb74b6), the
 * entry's second handle then the emitter's xfadeIdx (0xeb74bb, 0xeb74c0).
 * The instance of the entry's handle, read again (0xeb74c4), is then given
 * the runtime's callback FUN_00eb6840 with the emitter as its argument
 * (sceSndxInstanceSetCallbackHandler in line, 0xeb74c4 to 0xeb75ea).
 * An entry with
 * a handle whose instance has state bit 8 set (FUN_00ed8100, 0xeb6e08, `test
 * ah, 1`) gives its sound back (0xeb6e16 to 0xeb6e59); a looping emitter
 * then posts "LoopEnd" (0xeb6e75 to 0xeb6f4a), the entry's +0x2c cleared
 * and the emitter's request set while the message lives (0xeb6f5f,
 * 0xeb6f67). One that does not loop (`je 0xeb72c3` at 0xeb6e6f) is put on
 * the ended list under its own name (0xeb72d5, 0xeb72e1); when the entry's
 * +0x2c is 2 the emitter's function at +0x58 is called with 1 if there is
 * one (0xeb732c to 0xeb7345), and the entry's +0x2c becomes 4 (0xeb7347).
 * Every arm that goes on meets at 0xeb75f2: an emitter with no node, or
 * whose node has bit 0 of its +0x24 clear (`test byte [r13+0x24], 1` at
 * 0xeb75fc), has its request cleared, the entry's handle handed to
 * FUN_00ed5e10 (0xeb7613) and the entry's +0x2c cleared (0xeb7618).
 * An emitter whose category_id is 0 gets it from the instance's category
 * flags (FUN_00ed7980, 0xeb7637): 1 with bit 15 (`test ah, 0x80` at
 * 0xeb7643), 2 with bit 17 or 18 (`test eax, 0x60000` at 0xeb7648), 3
 * otherwise. The request is read and cleared (0xeb76a7, 0xeb76af). With a
 * request other than 1, 2, 4 and 6 (`mov eax, 0x56; bt eax, ecx` at
 * 0xeb76c0) the entry's +0x2c decides: 0 or 5 ends the turn (`je 0xebba51`
 * at 0xeb76d4 and 0xeb76dd, the way out through 0xeb6c9f); 4 puts the
 * emitter on the ended list under its own name (slot 11 at 0xeb76fe,
 * FUN_00eb6660 at 0xeb770a), calls the function at +0x58 as above
 * (0xeb774d to 0xeb7766), makes the entry's +0x2c 5 (0xeb7768) and ends the
 * turn (0xeb7770).
 * With a node whose bit 0 is set and an entry whose +0x2c is not 4 (0xeb7775
 * to 0xeb778e; the other way goes to 0xebb64f) the emitter's flags
 * are read (0xeb7794). With bit 2 clear (`test al, 4; jne 0xeb7995`; that
 * arm is not written) and bit 6 set with bit 1 clear (`and eax, 0x42; cmp
 * eax, 0x40` at 0xeb77ac) the emitter's direction is added to the three
 * floats at +0x60 of the listener's frame (0xeb77cb to 0xeb7807); slot 13 is
 * called and, when its answer is not below 0, called again (0xeb781a,
 * 0xeb782e): neither answer is read after 0xeb7831. The sums go through the
 * frame's rows, the first and the third float of each (0xeb7831 to
 * 0xeb7894), the second answer negated (`vxorps` with the sign mask at
 * 0x1548e90, 0xeb789c), both to atan2f (the import behind the stub at
 * 0x14b03c8, named by the project's own table: BaseElf.plt_stubs in
 * tools/base_elf.py); its answer times
 * the float at 0x14da114 (bytes 83 f9 22 3e: 0.15915494, one turn's
 * reciprocal) is given to FUN_00ed73d0 with the entry's handle, read behind
 * the import's call (0xeb78b1), and 1.0 (0x14da0fc), at 0xeb78bd.
 * An owner whose id at +0x5c is not negative (`js 0xeb84b1` at 0xeb78c6) has
 * the emitter's named values searched for "ragdoll_hit" (0xeb78cc to
 * 0xeb798a: the index an int, `movsxd rcx, r13d` at 0xeb7902, compared
 * unsigned with the count, `jb` at 0xeb798a; the element taken ahead of the
 * static's guard, 0xeb790d and 0xeb7911; the guard 0x5a8dd48 tested in every
 * turn, the static 0x5a8dd50 its own); the value of the one so named is read
 * through the array again (0xeb83ed to 0xeb8401), 0 when none is (0xeb78d5).
 * Unless the instance's state has bit 7 (FUN_00ed8100, `test al, 0x80` at
 * 0xeb8428) the value is given to FUN_00ed7b50 with the entry's handle, the
 * owner's and the owner's +0x5c (0xeb8443); below 0 the emitter's +0x68
 * becomes 1 (0xeb8458). The prints behind that store (0xeb844c to 0xeb84a1:
 * eleven "%d " of the state's bits and two of the text at 0x14b3b19, through
 * FUN_00c831d0) are the macro SET_VARIABLE's (round 2544E).
 * Both ways meet at 0xeb84b1 (its three jumps are 0xeb78c6, 0xeb842a and
 * 0xeb844a, all of the arm of bit 2 clear: the meeting is inside that arm):
 * a word of the frame is cleared (`mov dword [rsp+0x270], 0`) and handed to
 * FUN_00ed7980 with the entry's handle (0xeb84ce): the instance's category
 * flags, read again.
 * The volume (0xeb84d3 to 0xeb85f9, 0xeb8a38 to 0xeb8a9d, 0xeb99a3 to
 * 0xeb99f0): a flag (r14d, cleared at 0xeb84d3) is set while the manager's
 * +0x140 is 0, the flags hold a bit of 0x3ffd70 and the emitter's flags lack
 * bit 8 (`test byte [r12+0xd5], 1` at 0xeb84ed): the listener's
 * gamespeed_script is given to FUN_00ed7550 and to FUN_00ed76a0 with the
 * entry's handle (0xeb8511, 0xeb8535) and the flag is whether it is below
 * 0.99 (0x14da124; `vucomiss xmm1, xmm0; seta al` at 0xeb852a). The
 * emitter's gain times the float at +0x84 of the listener's frame (0xeb8542
 * to 0xeb854f) is multiplied by the manager's +0x2f0 (0xeb85bd) when slot 16
 * answers nonzero and the flags hold a bit of 0x3fffc4 (0xeb8563, 0xeb8574),
 * or when it answers 0 and the flags hold a bit of 0x3ffff4 (0xeb8587) or
 * slot 15 answers nonzero and they hold one of 0x2c00000 (0xeb8595,
 * 0xeb85a9); then by the listener's volume_se with a bit of 0x3ff7d6
 * (0xeb85c8), else its volume_bgm with one of 0x2c00000 (0xeb85e1), else its
 * volume_voice with one of 0x5000828 (0xeb8a38). A muted emitter (`cmp dword
 * [r12+0x174], 0` at 0xeb8a4c) has the instance's volume set to 0
 * (FUN_00ed7280, 0xeb99eb). Else, with the manager's +0x131 and +0x130 both
 * clear (0xeb8a63, 0xeb8a6d), the volume is multiplied by the manager's
 * +0x2ec when the flag is set and the manager's +0x140 is 0 (0xeb99a3 to
 * 0xeb99b3); with one of them set, an emitter without bit 20 of its flags
 * (`test byte [r12+0xd6], 0x10` at 0xeb8a7b) and flags without bit 1
 * (0xeb8a8a) and without bit 17 (0xeb8a92) has no volume set (`je 0xeb99f0`).
 * The volume is given to FUN_00ed7280 held between 0 and 1 (`vminss` with
 * 1.0, `vcmpltss` with 0 and `vandnps`, 0xeb99d3 to 0xeb99e4; a second copy
 * at 0xeb99bc). NOT written: with bit 17 and the manager's +0x140 zero the
 * base multiplies the volume by the manager's +0x134 times -5 plus 1
 * (`vmovss xmm0, [r15+0x134]` at 0xeb8aab to 0xeb8ac7) and by +0x2ec when
 * the flag is set (0xeb8ad1): main declares +0x134 an int
 * (tlg_game_object013b9d70.h) and the bytes read a float, so the member's
 * type is to be sieved over its includers before that text is written.
 * FUN_00eb6250 is then called five times with the emitter, the owner, the
 * entry's handle, the owner's, the indexes 16 to 20 and the texts "main" and
 * "sub_01" to "sub_04" (0xeb99f0 to 0xeb9a8e; the two handles loaded again
 * ahead of each call), and the arm jumps to 0xeba9dc (0xeb9a96).
 * From 0xeba9dc (that the arm of bit 2 set comes here too is INFERRED from
 * the entry's move to r14 ahead of the jump, 0xeb9a93: its own jump is not
 * read): an owner whose id at +0x38 is not negative (`js 0xebabd7` at
 * 0xeba9e8) has the named values searched for "footcontact_speed" (0xeba9ee
 * to 0xebaa9f, as the first search: the guard 0x5a8de30 tested in every
 * turn, the static 0x5a8de38). Found or not, the instance's state is asked
 * first (FUN_00ed8100, 0xebab31 and 0xebaab1), and without bit 7 the value
 * of the one found, read through the array behind that test (0xebab46 to
 * 0xebab64), or 0 when none is (`vxorps` at 0xebaad0), goes to FUN_00ed7b50
 * with the owner's +0x38 (0xebab69, 0xebaad4); below 0 the emitter's +0x68
 * becomes 1 (0xebab7e, 0xebaaed). An owner whose id at +0x3c is not negative
 * (`js 0xebad17` at 0xebabe3) has the manager's listener, else the world's
 * (0xebabe9 to 0xebac03, no test of the second), asked for its spell_rate
 * (`vmovss xmm0, [r14+0x80]` at 0xebac3a), 0 with no listener (0xebaca8):
 * the state asked once ahead of the listener's test (0xebac15, 0xebac1f),
 * FUN_00ed7b50 with the owner's +0x3c (0xebac46, 0xebacaf), the emitter's
 * +0x68 as above (0xebac60, 0xebacc5). The prints behind each of those four
 * stores (0xebaae1, 0xebab72, 0xebac53, 0xebacb8: the same eleven "%d " and
 * two texts as at 0xeb844c; rdi is not set ahead of any FUN_00c831d0 call
 * there either) are the macro SET_VARIABLE's, as the tests and the
 * store are. An owner whose id at +0x74 is not negative (0xebad17) has
 * the emitter's scale (0xebad47) set the same way. Unless one of the
 * named values is "no_buss" (0xebadb9 to 0xebae5f) the emitter's
 * category_id decides (0xebae65): with the manager's +0x13c set, 3 has
 * the sends 1 to 3 set to level 0 (FUN_00ed77f0, 0xebae94 to 0xebaeb6)
 * and 2 the volume to 0 (0xebafb6); without it 1 has the volume set to 0
 * (0xebaed4) ahead of the searches for "rev_send" and on (0xebaee1),
 * which are not written. */
// NONMATCHING: the head, the "LoopEnd" message and its other arm, the start through the callback handler's call, the join's first test, the category and the request's first tests, the direction's angle, the "ragdoll_hit" value, the category flags read again, the volume with its factor, the five calls of FUN_00eb6250, the "footcontact_speed" and the spell_rate and the scale values with their prints, the "no_buss" search and the category's arms (0xeb6be0 to 0xeb7995, 0xeb83ed to 0xeb85fe, 0xeb8a38 to 0xeb8adf, 0xeb99a3 to 0xeb9a9b and 0xeba9dc to 0xebaee1 and 0xebaf9e to 0xebafc0; of the arm of bit 2 set the component's look-up, the two speeds, the move factor and the position's copy, 0xeb7995 to 0xeb7a0e, 0xeb85fe to 0xeb861e and 0xeb8735 to 0xeb88cd, the emitter's own points and their store, 0xeb83ab to 0xeb83ed, 0xeb895b to 0xeb8a38, 0xebbaa8 to 0xebbadc and 0xeb8b59 to 0xeb8b85, the darkness_distance value, 0xeb8d50 to 0xeb8dcd, the two distances, 0xeb88cd to 0xeb8956 and 0xeb8b10 to 0xeb8bed, the distance's share under the owner's id 0, 0xeb8dfd to 0xeb8ef0, the manager's +0x2f8, 0xeb8ef0 to 0xeb8f22, the turn, 0xeb8f4e to 0xeb91a9, the value under the owner's id 1, 0xeb91a9 to 0xeb935f, and the direction's level with the arm's volume, 0xeb8f22 to 0xeb8f48 and 0xeb935f to 0xeb9ae2 less 0xeb99a3 to 0xeb9a9b, and the arm's volume's factors and its set, 0xeb9ae2 to 0xeb9cde, with the two ways out at 0xebba5d and 0xebbadc, and the owner's id 4 with the "impulse" and the "velocity" values, 0xeb9cde to 0xeba14e, and the owner's id 5 with the "ang_velocity" value, 0xeba14e to 0xeba40d, and the owner's ids 13 and 12 with the manager's slots 21 and 23 or the "ragdoll_slide" value, 0xeba40d to 0xeba706, and the owner's ids 15 and 10 with the "ragdoll_hit" value of this arm and the listener's depth_boy or depth_condor, 0xeba706 to 0xeba9dc, and the "rev_send" and "rev_send_ratio" values with their product given to the send 1, 0xebaee1 to 0xebb103 less 0xebaf9e to 0xebafc0, and the "del_send" and "del_send_ratio" values with their product given to the send 2, 0xebb103 to 0xebb30e, the "room_send_sub" value given to the send 3, 0xebb30e to 0xebb3fd, the filter (sceSndxInstanceSetFilter, in line), 0xebb3fd to 0xebb596, the instance's flags and the two calls of FUN_00ed6ef0, 0xebb596 to 0xebb635, and the motion handed to slot 14, 0xebb635 to 0xebb647; of 20,362 bytes, round 2556E): the matrices of 0xeb7a0e to 0xeb83ab and 0xeb861e to 0xeb8735 with their use and the pitch of 0xeb8be4 to 0xeb8d50 are written (round 2566E; neither stretch is equal); the call of FUN_00f0df90 with more than two points, 0xeb8adf to 0xeb8af8, is written (round 2584E: the runtime's header tlg_sndx.h declares it and the vectors are cast at the call); no stretch named here is equal as a whole; the direction of 0xeb937d to 0xeb9448 is held as one vector (round 2648E: its lanes leave by the base's instructions at 0xeb9801 to 0xeb9836); ours is shorter than the base's 20,362 bytes; the request's second switch from 0xebb647 is written whole and the fade's test behind it (to 0xebba51; sceSndxInstanceDoRelease and sceSndxInstanceGetFadeInfo in line; rounds 2562E and 2564E)
void Object00eb3c90::FUN_00eb6be0(Object016ba7f8 *emitter) /* derived name */
{
    if (emitter->unknown68 != 0 || emitter->unknown6c >= 3) {
        endStandalone(this, emitter);
        FUN_00c5a160(emitter);
        return;
    }
    Object016ba7c0 *sound = emitter->Sound.get();
    if (!sound)
        return;
    Owner016beae0 *owner = sound->signal48;
    if (!owner || owner->handle < 0)
        return;
    Object016beae0 *entry = emitter->unknown48;
    if (!entry || entry->owner != owner) {
        if (entry) {
            emitter->unknown48 = 0;
            entry->unknown8 = 1;
            delete entry;
        }
        entry = new Object016beae0(&entries2a8, owner);
        emitter->unknown48 = entry;
    }
    const int handle = entry->handle();
    if (handle == -5)
        return;
    SoundListenerExt *listener = emitter->SoundListenerExt.get();
    if (!listener) {
        listener = unknown160;
        if (!listener) {
            listener = D_5938c40->world->camera2d8.get();
            if (!listener)
                return;
        }
    }
    /* the listener's frame, read once and kept (`mov rcx, [rax + 0x48]; mov [rsp + 0x200],
     * rcx; test rcx, rcx` at 0xeb6ddb; the slot read again at 0xeb8adf, 0xeb8af8, 0xeb8c0e) */
    const SoundListenerFrame *frame = listener->unknown48;
    if (!frame)
        return;
    if (handle < 0) {
        const int instance = emitter->soundFx.index != 0
                                 ? FUN_00ed6c20(owner->handle, emitter->soundFx.string(), 3)
                                 : FUN_00ed6a80(owner->handle, 3);
        entry->sound.id = instance;
        if (instance < 0) {
            endUnderParent(this, emitter);
            return;
        }
        /* the handle stored a second time, with the reset of what goes with
         * it (`mov [r14+0xc], ebx` at 0xeb707d and again at 0xeb7089) */
        entry->sound.id = instance;
        entry->other28.id = -1;
        entry->unknown34 = -2;
        memset(entry->unknown35, -1, sizeof(entry->unknown35));
        entry->unknown37 = -1;
        if (emitter->xfade.index != 0) {
            if (sceSndxInstanceSetXfaderByName(instance, emitter->xfadeIdx, owner->handle,
                                               emitter->xfade.string()) >= 0)
                entry->other28.id = emitter->xfadeIdx;
        }
        sceSndxInstanceSetCallbackHandler(entry->handle(), FUN_00eb6840, emitter);
    } else if (FUN_00ed8100(handle) & 0x100) {
        entry->releaseSound();
        if (emitter->loop != 0) {
            Object016d3628 message(*emitter, "LoopEnd", 0);
            D_5938c40->links->sendCopy(message);
            entry->unknown2c = 0;
            emitter->unknownD0 = 1;
        } else {
            endUnderParent(this, emitter);
            if (entry->unknown2c == 2 && emitter->unknown58)
                emitter->unknown58(emitter, 1);
            entry->unknown2c = 4;
        }
    }
    Object016b85e0 *node = emitter->node;
    if (!node || !(node->unknown24 & 1)) {
        emitter->unknownD0 = 0;
        FUN_00ed5e10(entry->handle());
        entry->unknown2c = 0;
    }
    if (emitter->category_id == 0) {
        u32 flags;
        FUN_00ed7980(entry->handle(), &flags);
        if (flags & 0x8000)
            emitter->category_id = 1;
        else if (flags & 0x60000)
            emitter->category_id = 2;
        else
            emitter->category_id = 3;
    }
    /* the motion slot 14 is given at the arm's end, its five members cleared
     * ahead of the request's switch: the two vectors at +0x00 and +0x10 and
     * the speed at +0x20 by one 32-byte store and a word (0xeb7677 to
     * 0xeb7688), the vector at +0x30 and the speed at +0x40 (0xeb7693,
     * 0xeb769c); the bytes between the members are not written. That the
     * members are cleared by the struct's constructor (this is its one site)
     * is read from the two copies' stores (tlg_game_object016ba7f8.h) */
    Motion00b4b9b0 motion;
    const int request = emitter->unknownD0;
    emitter->unknownD0 = 0;
    switch (request) {
    case 1:
    case 2:
    case 4:
    case 6:
        break;
    default:
        if (entry->unknown2c == 0 || entry->unknown2c == 5)
            return;
        if (entry->unknown2c == 4) {
            endUnderParent(this, emitter);
            if (entry->unknown2c == 2 && emitter->unknown58)
                emitter->unknown58(emitter, 1);
            entry->unknown2c = 5;
            return;
        }
        break;
    }
    if (node && (node->unknown24 & 1) && entry->unknown2c != 4) {
        const int flags = emitter->flags;
        if (!(flags & 4)) {
            if ((flags & 0x42) == 0x40) {
                /* the place's three sums are made ahead of slot 13's call
                 * (0xeb77cb to 0xeb7811); its fourth float is read by nothing,
                 * 1.0 as the function's other points have it */
                const Float4A place(emitter->direction.x + frame->offset.x,
                                    emitter->direction.y + frame->offset.y,
                                    emitter->direction.z + frame->offset.z, 1.0f);
                /* the width is not asked for: slot 13's answers are read by
                 * nothing (0xeb781a to 0xeb782e) */
                const float turn = emitter->angleIn(frame, place, 0) * 0.15915494f;
                FUN_00ed73d0(entry->handle(), turn, 1.0f);
            }
            if (owner->variables20[15] >= 0) {
                float value = 0.0f;
                for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                    Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                    /* its guard (0x5a8dd48) is tested in every turn of the
                     * loop (0xeb7911): the static stands in the loop's body */
                    static Name D_5a8dd50("ragdoll_hit", false);
                    if (param->name == D_5a8dd50) {
                        value = emitter->arrayA0.at(i).get()->value;
                        break;
                    }
                }
                SET_VARIABLE(15, value);
            }
            u32 categories = 0;
            FUN_00ed7980(entry->handle(), &categories);
            int slowed = 0;
            if (unknown140 == 0 && (categories & 0x3ffd70) && !(emitter->flags & 0x100)) {
                const float speed = listener->gamespeed_script;
                FUN_00ed7550(entry->handle(), speed);
                slowed = speed < 0.99f;
                FUN_00ed76a0(entry->handle(), speed);
            }
            float volume = frame->unknown84 * emitter->gain;
            /* one multiplication, reached from both tests (0xeb857a, 0xeb858d, 0xeb85ae to 0xeb85bd) */
            if (FUN_013ba1f0()
                    ? (categories & 0x3fffc4) != 0
                    : (categories & 0x3ffff4) || (FUN_013ba1e0() && (categories & 0x2c00000)))
                volume *= unknown2f0;
            if (categories & 0x3ff7d6)
                volume *= listener->volume_se;
            else if (categories & 0x2c00000)
                volume *= listener->volume_bgm;
            else if (categories & 0x5000828)
                volume *= listener->volume_voice;
            if (emitter->mute != 0) {
                FUN_00ed7280(entry->handle(), 0.0f);
            } else if (unknown131 || unknown130) {
                /* each arm sets the volume itself: the two tests are two jumps
                 * (0xeb8a7b, 0xeb8a8a) and the clamp stands twice, on the
                 * volume as it came (0xeb99d3) and on the product (0xeb99bc).
                 * Without bit 17 nothing is set (`je 0xeb99f0` at 0xeb8a97);
                 * with it and the manager's +0x140 clear (`cmp dword
                 * [r15+0x140], 0; jne` at 0xeb8a9d) the volume takes the factor
                 * of the manager's +0x134 (0xeb8aab to 0xeb8ac7; the constants
                 * at 0x14da128 and 0x14da0fc as round 2542E read them) and,
                 * slowed (`test r14d, r14d` at 0xeb8ab4), the manager's +0x2ec
                 * (0xeb8ad1) */
                if (emitter->flags & 0x100000) {
                    volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                    FUN_00ed7280(entry->handle(), volume);
                } else if (categories & 2) {
                    volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                    FUN_00ed7280(entry->handle(), volume);
                } else if (categories & 0x20000) {
                    if (unknown140 != 0) {
                        volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                        FUN_00ed7280(entry->handle(), volume);
                    } else {
                        volume = (unknown134 * -5.0f + 1.0f) * volume;
                        if (slowed)
                            volume *= unknown2ec;
                        volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                        FUN_00ed7280(entry->handle(), volume);
                    }
                }
            } else {
                /* read into a register and tested there (0xeb99a8, 0xeb99af),
                 * where the arm above compares it in memory (0xeb8a9d) */
                const int held = unknown140; /* derived name */
                if (slowed && held == 0) {
                    volume *= unknown2ec;
                    volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                    FUN_00ed7280(entry->handle(), volume);
                } else {
                    volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                    FUN_00ed7280(entry->handle(), volume);
                }
            }
            FUN_00eb6250(emitter, owner, entry->handle(), owner->handle, 16, "main");
            FUN_00eb6250(emitter, owner, entry->handle(), owner->handle, 17, "sub_01");
            FUN_00eb6250(emitter, owner, entry->handle(), owner->handle, 18, "sub_02");
            FUN_00eb6250(emitter, owner, entry->handle(), owner->handle, 19, "sub_03");
            FUN_00eb6250(emitter, owner, entry->handle(), owner->handle, 20, "sub_04");
        } else {
            /* the arm of bit 2 set. With bit 3 the motion's linear part is given the
             * emitter's speed as its x alone (0xeb83ab, 0xeb83b3), ahead of the count
             * of its own points (0xeb83ba); the later distance adds it to the point
             * (0xeb8c7c) */
            if (flags & 8)
                motion.linear.x = emitter->speed;
            /* with bit 3 and no point the arm ends at once (`mov edx, [r12+0x12c];
             * test edx, edx; je 0xeba9dc` at 0xeb83ba to 0xeb83c4). That the
             * developers' text is this one condition is NOT shown: the jump to the
             * arm's end fits a function of its own taken in line as well */
            if (!(flags & 8) || emitter->unknown12c != 0) {
                float distance;
                /* the place the sound is heard from: the node's +0x120 without bit
             * 3 (0xeb88cd, 0xeb88d4), the emitter's own point with it; the turn
             * reads its three floats in both (0xeb8f9b to 0xeb8fd3). That it is
             * four floats in both arms is INFERRED from the point's store
             * (0xeb8b59 on): the base moves 8 and 4 bytes at 0xeb88cd */
                Float4A point;
                if (!(flags & 8)) {
                    /* the arm of bit 2 set, without bit 3 (`test al, 8; jne 0xeb83ab`
             * at 0xeb799d): the node's
             * component of the type at 0x5946a58, looked up under the node's
             * read lock (FUN_01331c10 with the node's +0x30 at 0xeb79b8, the
             * components' count and block at 0xeb79bd and 0xeb79cc, each
             * type's chain walked at 0xeb79d7 to 0xeb79eb, `lock dec dword
             * [r13+0x30]` at 0xeb79f8) */
                    Component00ff5660 *body =
                        static_cast<Component00ff5660 *>(node->component(D_5946a58));
                    if (body) {
                        /* its +0x130 and +0x140 copied whole (0xeb7a1e and 0xeb7a5a,
                 * 0xeb8735 and 0xeb873d) */
                        /* each a load and a store of the four floats as one vector,
                     * the store by the frame's displacement (0xeb7a5a, 0xeb873d) */
                        motion.linear = body->unknown130;
                        /* the unit's four axes as a matrix's rows, taken by value ahead of the
                     * rows' call (sixteen loads at 0xeb7a0e to 0xeb7b21, FUN_0134b9f0 at
                     * 0xeb7b3b with the node's +0x140), their product (sixteen sums,
                     * 0xeb7b40 on) and its inverse, or the axes read anew (0xeb861e to
                     * 0xeb8680 where the determinant is too small:
                     * inverseOfFrame()); the body's +0x130 through that matrix
                     * as a point is the motion's position, its fourth float 1.0 (0xeb868a
                     * to 0xeb872a) */
                        Matrix01343ce0 object;
                        object.rows[0] = Float4A(VECTOR_X);
                        object.rows[1] = Float4A(VECTOR_Y);
                        object.rows[2] = Float4A(VECTOR_Z);
                        object.rows[3] = Float4A(VECTOR_W);
                        Rows0134b9f0 rows;
                        FUN_0134b9f0(&rows, node->unknown140.xyzw);
                        Matrix01343ce0 turned;
                        turned = Matrix01343890(
                            rows.rows[0].x * object.rows[0].x + rows.rows[1].x * object.rows[0].y +
                                rows.rows[2].x * object.rows[0].z +
                                rows.rows[3].x * object.rows[0].w,
                            rows.rows[0].y * object.rows[0].x + rows.rows[1].y * object.rows[0].y +
                                rows.rows[2].y * object.rows[0].z +
                                rows.rows[3].y * object.rows[0].w,
                            rows.rows[0].z * object.rows[0].x + rows.rows[1].z * object.rows[0].y +
                                rows.rows[2].z * object.rows[0].z +
                                rows.rows[3].z * object.rows[0].w,
                            rows.rows[0].w * object.rows[0].x + rows.rows[1].w * object.rows[0].y +
                                rows.rows[2].w * object.rows[0].z +
                                rows.rows[3].w * object.rows[0].w,
                            rows.rows[0].x * object.rows[1].x + rows.rows[1].x * object.rows[1].y +
                                rows.rows[2].x * object.rows[1].z +
                                rows.rows[3].x * object.rows[1].w,
                            rows.rows[0].y * object.rows[1].x + rows.rows[1].y * object.rows[1].y +
                                rows.rows[2].y * object.rows[1].z +
                                rows.rows[3].y * object.rows[1].w,
                            rows.rows[0].z * object.rows[1].x + rows.rows[1].z * object.rows[1].y +
                                rows.rows[2].z * object.rows[1].z +
                                rows.rows[3].z * object.rows[1].w,
                            rows.rows[0].w * object.rows[1].x + rows.rows[1].w * object.rows[1].y +
                                rows.rows[2].w * object.rows[1].z +
                                rows.rows[3].w * object.rows[1].w,
                            rows.rows[0].x * object.rows[2].x + rows.rows[1].x * object.rows[2].y +
                                rows.rows[2].x * object.rows[2].z +
                                rows.rows[3].x * object.rows[2].w,
                            rows.rows[0].y * object.rows[2].x + rows.rows[1].y * object.rows[2].y +
                                rows.rows[2].y * object.rows[2].z +
                                rows.rows[3].y * object.rows[2].w,
                            rows.rows[0].z * object.rows[2].x + rows.rows[1].z * object.rows[2].y +
                                rows.rows[2].z * object.rows[2].z +
                                rows.rows[3].z * object.rows[2].w,
                            rows.rows[0].w * object.rows[2].x + rows.rows[1].w * object.rows[2].y +
                                rows.rows[2].w * object.rows[2].z +
                                rows.rows[3].w * object.rows[2].w,
                            rows.rows[0].x * object.rows[3].x + rows.rows[1].x * object.rows[3].y +
                                rows.rows[2].x * object.rows[3].z +
                                rows.rows[3].x * object.rows[3].w,
                            rows.rows[0].y * object.rows[3].x + rows.rows[1].y * object.rows[3].y +
                                rows.rows[2].y * object.rows[3].z +
                                rows.rows[3].y * object.rows[3].w,
                            rows.rows[0].z * object.rows[3].x + rows.rows[1].z * object.rows[3].y +
                                rows.rows[2].z * object.rows[3].z +
                                rows.rows[3].z * object.rows[3].w,
                            rows.rows[0].w * object.rows[3].x + rows.rows[1].w * object.rows[3].y +
                                rows.rows[2].w * object.rows[3].z +
                                rows.rows[3].w * object.rows[3].w);
                        const Matrix01343ce0 back = inverseOfFrame(turned);
                        motion.position = Float4A(
                            motion.linear.x * back.rows[0].x + motion.linear.y * back.rows[1].x +
                                motion.linear.z * back.rows[2].x + back.rows[3].x,
                            motion.linear.x * back.rows[0].y + motion.linear.y * back.rows[1].y +
                                motion.linear.z * back.rows[2].y + back.rows[3].y,
                            motion.linear.x * back.rows[0].z + motion.linear.y * back.rows[1].z +
                                motion.linear.z * back.rows[2].z + back.rows[3].z,
                            1.0f);
                        motion.angular = body->unknown140;
                    }
                    /* the two lengths: a square root by its estimate with one
             * refinement and 0 for 0 (`vrsqrtss`, the constants at 0x14da104
             * and 0x14da100, `vcmpeqss` and `vandnps`: 0xeb8746 to 0xeb879b,
             * 0xeb87a9 to 0xeb87f9), stored at the emitter's +0xfc and +0x100
             * (0xeb879f, 0xeb87fd) */
                    emitter->speed = sqrtf(motion.linear.x * motion.linear.x +
                                           motion.linear.y * motion.linear.y +
                                           motion.linear.z * motion.linear.z);
                    emitter->ang_speed = sqrtf(motion.angular.x * motion.angular.x +
                                               motion.angular.y * motion.angular.y +
                                               motion.angular.z * motion.angular.z);
                    /* the speed times the float at +0x19c of D_5938c40 (0xeb880b,
             * 0xeb8812); above 0 (`vucomiss xmm1, xmm0; jbe` at 0xeb881a) the
             * way from the emitter's +0x110 to the node's +0x120 (0xeb8824 to
             * 0xeb889e) over it, 1.0 at most (`vdivss`, `vminss` with
             * 0x14da0fc: 0xeb88a2, 0xeb88a6), else 0 (0xeb8807), is the
             * emitter's +0x120 (0xeb88ae). The node's floats are read by
             * subscript, as positionOf (node_place.cpp) reads them: INFERRED
             * from the third one's address, which the base forms at each of its
             * two reads (0xeb8836, 0xeb88d4) and does not share */
                    /* the place the emitter had, its address taken once, ahead of the test
             * (`lea rax, [r12+0x110]` at 0xeb875e, stored through at 0xeb88c9) */
                    Float4A &last = emitter->unknown110; /* derived name */
                    const float step = emitter->speed * D_5938c40->unknown19c;
                    float factor = 0.0f;
                    if (step > 0.0f) {
                        const float x = node->unknown120[0] - last.x;
                        const float y = node->unknown120[1] - last.y;
                        const float z = node->unknown120[2] - last.z;
                        const float ratio = sqrtf(x * x + y * y + z * z) / step;
                        factor = ratio < 1.0f ? ratio : 1.0f;
                    }
                    emitter->move_factor = factor;
                    /* the node's +0x120 copied whole to the emitter's +0x110
             * (`vmovaps xmm1, [r13+0x120]; vmovaps [rax], xmm1` at 0xeb88c0
             * and 0xeb88c9, rax the address formed at 0xeb875e) */
                    last = node->unknown120;
                    /* the way from the listener's frame's offset to the node's
                 * +0x120 (its three floats read again at 0xeb88cd and
                 * 0xeb88d4, the differences at 0xeb88df to 0xeb8908), its
                 * length by a square root (0xeb8915 to 0xeb8952) */
                    point.x = node->unknown120.x;
                    point.y = node->unknown120.y;
                    point.z = node->unknown120.z;
                    const Float4 &from = frame->offset;
                    /* the differences taken from the node's own floats: the third
                 * is loaded as a word and moved to the vector register
                 * (`mov ecx, [r13+0x128]; vmovd xmm3, ecx` at 0xeb88d4 and
                 * 0xeb88e4) and kept as a word (0xeb88f8) */
                    const float wx = node->unknown120.x - from.x;
                    const float wy = node->unknown120.y - from.y;
                    const float wz = node->unknown120.z - from.z;
                    distance = sqrtf(wx * wx + wy * wy + wz * wz);
                } else {
                    /* with bit 3 the emitter's own points: their count at +0x12c,
                 * compared unsigned (`cmp edx, 1; ja` at 0xeb83d2, `cmp edx, 2;
                 * ja` at 0xeb895b), their block at +0x130, four floats each
                 * (0xeb83db, 0xeb8964 to 0xeb897c, 0xeb8a29, 0xebbacd) */
                    const unsigned count = emitter->unknown12c;
                    const Float4 *points = emitter->unknown130;
                    /* the nearest of them is a local of this arm: its slot at
                 * [rsp+0x270] is written and read from 0xeb83db to 0xeb8b08
                 * and nowhere behind, and the rows of 0xeb7a30 and 0xeb93ae
                 * stand in it; the later statements read the three words
                 * kept at 0xeb8b28, 0xeb8b30 and 0xeb8b44 (0xeb8c06, 0xeb8f9b,
                 * 0xeb9043, 0xeb91bb, 0xeb9774), which the other arm sets at
                 * 0xeb88f0 to 0xeb890d */
                    Float4A nearest; /* derived name */
                    if (count < 2) {
                        /* one: copied whole (0xeb83db, 0xeb83df), the join reading
                     * its lanes from the local again (0xeb8b00, 0xeb8b08) */
                        nearest.unaligned() = points[0];
                    } else if (count < 3) {
                        /* two: the first when both are one place (0xeb8981 to
                     * 0xeb8993, 0xeb8a0e to 0xeb8a2c); else the place on the
                     * way from the first to the second nearest the listener's
                     * frame's offset: the share of the way (0xeb8995 to
                     * 0xeb89fc) below 0 gives the first (`vucomiss xmm7, xmm4;
                     * jae 0xebbaa8` at 0xeb8a04), above 1.0 the second
                     * (0xebbaa8 to 0xebbad0), else the place between (its
                     * three sums at 0xebbb21 to 0xebbb4b) with 1.0 as its
                     * fourth float (`mov dword [rsp+0x27c], 0x3f800000` at
                     * 0xebbb54), where the two ends keep their own (0xeb8a29,
                     * 0xebbacd) */
                        /* the body is the runtime's FUN_00f0de80, which FUN_00f0df90 calls for
                     * each pair: its six loads ahead of the first test (0xf0de80 to
                     * 0xf0de97, here 0xeb8964 to 0xeb897c), its one copy of the first point
                     * for both ways to it, its three sums; it comes in line here */
                        FUN_00f0de80(reinterpret_cast<const Point00f0df90 *>(&frame->offset),
                                     reinterpret_cast<const Point00f0df90 *>(&points[0]),
                                     reinterpret_cast<const Point00f0df90 *>(&points[1]),
                                     reinterpret_cast<Point00f0df90 *>(&nearest));
                    } else {
                        /* more than two go through the runtime's FUN_00f0df90 with
                     * the frame's offset, the block, the count and the point
                     * (`lea rcx, [rsp+0x270]` at 0xeb8ae7, `lea rdi, [rax+0x60]`
                     * at 0xeb8aef, the call at 0xeb8af3): the runtime is a C
                     * library with a point of its own, four floats (it reads
                     * +0, +4, +8 and +0xc of each), so each vector is handed
                     * over by a cast at the call */
                        FUN_00f0df90(reinterpret_cast<const Point00f0df90 *>(&frame->offset),
                                     reinterpret_cast<const Point00f0df90 *>(points), count,
                                     reinterpret_cast<Point00f0df90 *>(&nearest));
                    }
                    point = nearest;
                    /* the way from the point to the frame's offset (0xeb8b10 to
                 * 0xeb8b55, 0xeb8b99), its length the same way (0xeb8b91 to
                 * 0xeb8bd6) */
                    const Float4 &to = frame->offset;
                    const float wx = to.x - point.x;
                    const float wy = to.y - point.y;
                    const float wz = to.z - point.z;
                    distance = sqrtf(wx * wx + wy * wy + wz * wz);
                    /* the point kept by the emitter, with 1 at +0x150 and 1.0 as
                 * the move factor (0xeb8b59 to 0xeb8b85): its four floats one
                 * by one (four dword stores, 0xeb8b65 to 0xeb8b7d, out of the
                 * two words read at 0xeb8b00 and 0xeb8b08), behind the
                 * distance: the frame's offset is loaded ahead of them
                 * (0xeb8b10, 0xeb8b18, 0xeb8b50), and again for the pitch
                 * (0xeb8c0e on) */
                    emitter->unknown150 = 1;
                    emitter->unknown160.x = nearest.x;
                    emitter->unknown160.y = nearest.y;
                    emitter->unknown160.z = nearest.z;
                    emitter->unknown160.w = nearest.w;
                    emitter->move_factor = 1.0f;
                }
                /* the emitter's additional_distance added (0xeb8bda), the sum kept
             * (`vmovss [rsp+0x1e0], xmm0` at 0xeb8bed) */
                distance += emitter->additional_distance;
                /* the pitch: the emitter's own (`vmovss xmm0, [r12+0xdc]` at 0xeb8bf6) and, with
             * bit 5 of its flags (`test byte [r12+0xd4], 0x20` at 0xeb8be4), the share of the
             * sound's speed (343.2 at 0x14da10c) in that speed with the way the distance grows
             * in one step: the point's distance from the frame's offset now (0xeb8c5b to
             * 0xeb8cd9) and with the frame's +0x70 and the motion's linear part added (0xeb8c52
             * to 0xeb8d15), times the manager's doppler value (0xeb8d29); held between 0 and
             * 4.0 (0xeb8d32 to 0xeb8d47, 4.0 at 0x14da110) and set (FUN_00ed7550 at 0xeb8d4b) */
                float pitch = emitter->pitch;
                if (emitter->flags & 0x20) {
                    const Float4 &from = frame->offset;
                    const Float4 &step = frame->unknown70;
                    /* the second distance's two places are each made whole, the frame's
                 * (0xeb8c52, 0xeb8c65, 0xeb8c6a) and the point's (0xeb8c73, 0xeb8c7c,
                 * 0xeb8cd0), before the one is taken from the other (0xeb8c99, 0xeb8c9d,
                 * 0xeb8cdd). The present way is made first (0xeb8c5b, 0xeb8c60, 0xeb8c6f);
                 * the lengths are terms of the sum (0xeb8d19, 0xeb8d1d) */
                    const Float4A now = from - point;
                    const float later = pointDistance(from + step, point + motion.linear);
                    /* the present way's squares are summed y and z first, then x (0xeb8c91,
                     * 0xeb8c95), as dotProduct()'s are */
                    pitch = 343.2f / (later + 343.2f - sqrtf(dotProduct(now, now))) * pitch *
                            doppler2e8;
                }
                FUN_00ed7550(entry->handle(), pitch < 0.0f ? 0.0f : pitch < 4.0f ? pitch : 4.0f);
                /* the owner's id at +0x80 (`cmp dword
             * [rax+0x80], 0; js` at 0xeb8d58): the emitter's darkness_distance,
             * read ahead of the state's call (`vmovss xmm0, [r12+0x178]` at
             * 0xeb8d65, kept at [rsp+0x1d0] over the call of 0xeb8d7c), set
             * as the other values are (0xeb8d7c to 0xeb8dcd; from 0xeb8dcd
             * NOT READ) */
                if (owner->variables20[24] >= 0) {
                    const float darkness = emitter->darkness_distance;
                    SET_VARIABLE(24, darkness);
                }
                /* the owner's id at +0x20 (`cmp dword [rax+0x20], 0; js` at
             * 0xeb8e05): the emitter's maxDistance times its distanceMultiplier
             * (0xeb8e0f, 0xeb8e20) and slot 12's answer (0xeb8e33, kept at
             * 0xeb8e3a) are taken ahead of the state's call; behind it the
             * distance over their product (0xeb8e72, 0xeb8e81), held between 0
             * and 1.0 (0xeb8e85 to 0xeb8e92), is set as the other values are
             * (0xeb8e96 to 0xeb8eeb) */
                if (owner->variables20[0] >= 0) {
                    const float range = emitter->maxDistance * emitter->distanceMultiplier;
                    const float radius = emitter->FUN_013b9b70();
                    const float share = distance / (radius * range);
                    SET_VARIABLE(0, share < 0.0f ? 0.0f : share < 1.0f ? share : 1.0f);
                }
                /* with bit 19 of the emitter's flags, read again (0xeb8ef0), the
             * distance is kept by the manager at +0x2f8 (`test ebx, 0x80000`
             * at 0xeb8f00, `vmovss [r15+0x2f8], xmm0` at 0xeb8f11) */
                if (emitter->flags & 0x80000)
                    unknown2f8 = distance;
                /* THE TURN. The emitter's flags are read once more and held over
             * slot 13's call (`mov ebx, [r12+0xd4]` at 0xeb8ef0 and 0xeb8f1a,
             * `test bl, 2` at 0xeb8f34, `test ebx, 0x20000` at 0xeb8f5c behind
             * the call of 0xeb8f55). Without bit 1 the point goes through the
             * listener's frame's rows, the first and third float of each
             * (0xeb8fab to 0xeb900f, 0xeb905c to 0xeb90c0), and atan2f gives
             * the angle (0xeb901f, 0xeb90d9). Slot 13 is asked, and asked again
             * when its answer is not below 0 (0xeb8f89, 0xeb9031); with bit 17
             * neither answer is read; without it the second, or the frame's
             * +0x80 (0xeb8f76), is the radius: above 0 and the way's square
             * under its square (0xeb90f3, 0xeb911b) the width is the way's
             * length over it (0xeb9121 to 0xeb9152), else 1.0 (0x14da0fc).
             * The two arms are one body's (soundlistenerframe.cpp) */
                const int mode = emitter->flags;
                /* the arm's volume: the emitter's gain times the float at +0x84 of
             * the listener's frame (0xeb8f2a, 0xeb8f37), kept at [rsp+0x1b0]
             * (0xeb8f3f): the earlier arm's product (0xeb8542). Its readers
             * stand from 0xeb9ae2 on (round 2556E) */
                float volume = frame->unknown84 * emitter->gain;
                if (!(mode & 2)) {
                    float angle;
                    float width = 1.0f;
                    if (mode & 0x20000)
                        angle = emitter->angleIn(frame, point, 0);
                    else
                        angle = emitter->angleIn(frame, point, &width);
                    /* the angle in turns (0x14da114, 1 over 2 pi) and the width to
                 * the entry's handle (0xeb916c to 0xeb917f); with bit 19 of the
                 * flags, read again (`test byte [r12+0xd6], 8` at 0xeb9184),
                 * the angle in degrees (0x14da118) is the manager's +0x2f4
                 * (0xeb91a0) */
                    FUN_00ed73d0(entry->handle(), angle * 0.15915494f, width);
                    if (emitter->flags & 0x80000)
                        unknown2f4 = angle * 57.29578f;
                }
                /* the owner's id at +0x24 (`cmp dword [rax+0x24], 0; js` at
             * 0xeb91b1): the point through the listener's frame's rows, all
             * three floats of each (0xeb91bb to 0xeb9236); the third over the
             * three's length (0xeb923b to 0xeb9297, 0xeb92cf), 0 where the
             * squared length less the constant at 0x14da11c is not above 0
             * (0xeb925c to 0xeb9275; its bytes fe e6 db ae are the product of
             * two 0.00001f, negated: that the text spells it as that product
             * is INFERRED); the sign by the listener's direction, read ahead
             * of the state's call (`mov ebx, [rax+0x58]` at 0xeb92a8, `cmp
             * ebx, 1` at 0xeb92cc, the sign's mask 0x1548e90 at 0xeb92da); set
             * as the other values are (0xeb92ab to 0xeb935a) */
                if (owner->variables20[1] >= 0) {
                    const float x = point.x * frame->rows[0].x + point.y * frame->rows[1].x +
                                    point.z * frame->rows[2].x + frame->rows[3].x;
                    const float y = point.x * frame->rows[0].y + point.y * frame->rows[1].y +
                                    point.z * frame->rows[2].y + frame->rows[3].y;
                    const float z = point.x * frame->rows[0].z + point.y * frame->rows[1].z +
                                    point.z * frame->rows[2].z + frame->rows[3].z;
                    const float square = x * x + y * y + z * z;
                    float inverse = 0.0f;
                    if (square - 0.00001f * 0.00001f > 0.0f)
                        inverse = 1.0f / sqrtf(square);
                    const int direction = listener->direction;
                    SET_VARIABLE(1, direction == 1 ? inverse * z : -(inverse * z));
                }
                /* THE DIRECTION'S LEVEL, with bit 7 of the emitter's flags, read
             * again (`mov eax, [r12+0xd4]; test al, 0x80` at 0xeb935f). The
             * direction is the emitter's own (one unaligned move of +0x140 at
             * 0xeb937d) or, with bit 9 (`test ah, 2` at 0xeb9378), the node's
             * worldRotation's rows (FUN_0134b9f0 at 0xeb93e6, `add r13, 0x140`
             * at 0xeb93a7) each times one of VECTOR_Z's four floats,
             * summed (0xeb93eb to 0xeb943b); it is kept whole and aligned
             * (`vmovaps [rsp+0x140]` at 0xeb9448). The emitter's named values
             * give four floats that have no first value (their slots are
             * filled from xmm0 at 0xeb9451 to 0xeb946c and 0xeb947e to
             * 0xeb9499): the value's pointer is read ahead of each guard
             * (0xeb94ad, 0xeb953e, 0xeb95e6, 0xeb968e) and the element is read
             * again for its value (0xeb9544, 0xeb95ec, 0xeb9694, 0xeb9730).
             * dirLevel0 held between 0 and 1.0 is the level (0xeb975b to
             * 0xeb979a) where the listener's frame's offset is the point
             * (0xeb97b8 to 0xeb97c8) or the angle between the direction and
             * the way to the listener (0xeb97d7 to 0xeb98aa, acosf at
             * 0xeb98aa), as a part of a whole turn, is below dirAngle0's
             * (0xeb9918); above dirAngle1's it is dirLevel1 (0xeb9990,
             * 0xeb999a); between them it goes from the one to the other
             * (0xeb9a9b to 0xeb9ab8). The volume is multiplied by it
             * (0xeb9ac4 to 0xeb9ad9). NOT SETTLED: the rows' sum as
             * written, the two lengths' form and the order of the operands
             * (the volume's readers stand from 0xeb9ae2, round 2556E) */
                if (emitter->flags & 0x80) {
                    Float4A heading; /* derived name */
                    if (emitter->flags & 0x200) {
                        const Float4A axis(VECTOR_Z);
                        Rows0134b9f0 rows;
                        FUN_0134b9f0(&rows, node->unknown140.xyzw);
                        heading = Float4A(rows.rows[0].x * axis.x + rows.rows[1].x * axis.y +
                                              rows.rows[2].x * axis.z + rows.rows[3].x * axis.w,
                                          rows.rows[0].y * axis.x + rows.rows[1].y * axis.y +
                                              rows.rows[2].y * axis.z + rows.rows[3].y * axis.w,
                                          rows.rows[0].z * axis.x + rows.rows[1].z * axis.y +
                                              rows.rows[2].z * axis.z + rows.rows[3].z * axis.w,
                                          rows.rows[0].w * axis.x + rows.rows[1].w * axis.y +
                                              rows.rows[2].w * axis.z + rows.rows[3].w * axis.w);
                    } else {
                        heading = Float4A(emitter->direction);
                    }
                    float dirLevel0;
                    float dirLevel1;
                    float dirAngle0;
                    float dirAngle1;
                    for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                        Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                        static Name D_5a8dda8("dirLevel0", false);
                        if (param->name == D_5a8dda8) {
                            dirLevel0 = emitter->arrayA0.at(i).get()->value;
                            continue;
                        }
                        param = emitter->arrayA0.at(i).get();
                        static Name D_5a8ddb8("dirLevel1", false);
                        if (param->name == D_5a8ddb8) {
                            dirLevel1 = emitter->arrayA0.at(i).get()->value;
                            continue;
                        }
                        param = emitter->arrayA0.at(i).get();
                        static Name D_5a8ddc8("dirAngle0", false);
                        if (param->name == D_5a8ddc8) {
                            dirAngle0 = emitter->arrayA0.at(i).get()->value;
                            continue;
                        }
                        param = emitter->arrayA0.at(i).get();
                        static Name D_5a8ddd8("dirAngle1", false);
                        if (param->name == D_5a8ddd8)
                            dirAngle1 = emitter->arrayA0.at(i).get()->value;
                    }
                    float level = dirLevel0 < 0.0f ? 0.0f : (dirLevel0 > 1.0f ? 1.0f : dirLevel0);
                    const float level1 =
                        dirLevel1 < 0.0f ? 0.0f : (dirLevel1 > 1.0f ? 1.0f : dirLevel1);
                    const float angle0 =
                        dirAngle0 < 0.0f ? 0.0f : (dirAngle0 > 3.1415927f ? 3.1415927f : dirAngle0);
                    const float angle1 =
                        dirAngle1 < 0.0f ? 0.0f : (dirAngle1 > 3.1415927f ? 3.1415927f : dirAngle1);
                    if (point.x != frame->offset.x || frame->offset.y != point.y ||
                        frame->offset.z != point.z) {
                        const Float4A away = frame->offset - point; /* derived name */
                        const float dot = dotProduct(away, heading);
                        const float way = dotProduct(away, away);
                        const float length = dotProduct(heading, heading);
                        const float turn =
                            fraction(acosf(dot * (1.0f / sqrtf(way)) * (1.0f / sqrtf(length))) *
                                     0.15915494f);
                        const float turn0 = fraction(angle0 * 0.15915494f);
                        /* ahead of the first test: its zero, its 1.0 and its factor are the
                         * registers the other two were made with (0xeb9968, 0xeb9981,
                         * 0xeb9986; made at 0xeb98af to 0xeb98bf) */
                        const float turn1 = fraction(angle1 * 0.15915494f);
                        if (turn >= turn0) {
                            if (turn1 >= turn)
                                level = level + (level1 - level) * (turn - turn0) / (turn1 - turn0);
                            else
                                level = level1;
                        }
                    }
                    volume *= level;
                }
                /* THE ARM'S VOLUME, its own copy of the other arm's (0xeb84b1 to
             * 0xeb8adf) in another order. With bit 10 of the emitter's flags
             * (`test ah, 4` at 0xeb9ae2) the volume is multiplied by 1.0 less
             * the emitter's level at +0x8c (0xeb9ae7 to 0xeb9b06). The
             * category flags are read again (0xeb9b0f to 0xeb9b25); the
             * manager's factor comes first here (slot 16 at 0xeb9b30, slot 15
             * at 0xeb9b62, +0x2f0 at 0xeb9b88), then the listener's
             * gamespeed_script under the mask 0x3ffd50 (0xeb9b94 to 0xeb9bfc;
             * the other arm's mask is 0x3ffd70), the listener's three volumes
             * (0xeb9c0a to 0xeb9c54), the mute and the set (0xeb9c6d to
             * 0xeb9cd9). The two ways out, 0xebba5d and 0xebbadc, were NOT
             * READ: they are written as the other arm's */
                if (emitter->flags & 0x400)
                    volume = (1.0f - emitter->level8c) * volume;
                u32 categories = 0;
                FUN_00ed7980(entry->handle(), &categories);
                if (FUN_013ba1f0()) {
                    if (categories & 0x3fffc4)
                        volume *= unknown2f0;
                } else if ((categories & 0x3ffff4) ||
                           (FUN_013ba1e0() && (categories & 0x2c00000))) {
                    volume *= unknown2f0;
                }
                int slowed = 0;
                if (unknown140 == 0 && (categories & 0x3ffd50) && !(emitter->flags & 0x100)) {
                    const float speed = listener->gamespeed_script;
                    FUN_00ed7550(entry->handle(), speed);
                    slowed = speed < 0.99f;
                    FUN_00ed76a0(entry->handle(), speed);
                }
                if (categories & 0x3ff7d6)
                    volume *= listener->volume_se;
                else if (categories & 0x2c00000)
                    volume *= listener->volume_bgm;
                else if (categories & 0x5000828)
                    volume *= listener->volume_voice;
                if (emitter->mute != 0) {
                    FUN_00ed7280(entry->handle(), 0.0f);
                } else if (unknown131 || unknown130) {
                    /* as at the first place: two tests, two jumps (0xeb9c99,
                 * 0xeb9ca4); the clamp on the volume as it came (0xeb9cc1) and
                 * on the product (0xebbb07) */
                    if (emitter->flags & 0x100000) {
                        volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                        FUN_00ed7280(entry->handle(), volume);
                    } else if (categories & 2) {
                        volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                        FUN_00ed7280(entry->handle(), volume);
                    } else if (categories & 0x20000) {
                        if (unknown140 != 0) {
                            volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                            FUN_00ed7280(entry->handle(), volume);
                        } else {
                            volume = (unknown134 * -5.0f + 1.0f) * volume;
                            if (slowed)
                                volume *= unknown2ec;
                            volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                            FUN_00ed7280(entry->handle(), volume);
                        }
                    }
                } else {
                    /* as at the first place (0xebba66, 0xebba6d) */
                    const int held = unknown140; /* derived name */
                    if (slowed && held == 0) {
                        volume *= unknown2ec;
                        volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                        FUN_00ed7280(entry->handle(), volume);
                    } else {
                        volume = volume < 0.0f ? 0.0f : volume < 1.0f ? volume : 1.0f;
                        FUN_00ed7280(entry->handle(), volume);
                    }
                }
                /* the owner's id at +0x30 (`cmp dword [r13+0x30], 0; js 0xeba14e`
             * at 0xeb9ce9): the emitter's speed as a share of its "velocity"
             * value. The named values are searched for "impulse" first
             * (0xeb9cf4 to 0xeb9d9c: the guard 0x5a8dde0 tested in every turn,
             * the static 0x5a8dde8); the one so named is read through the
             * array again (0xeb9dbf to 0xeb9dd8). Once the emitter's +0xf0 is
             * set its value is the speed as it stands (0xeb9dde); before that
             * the speed is the emitter's, times the move factor unless the
             * value's flags hold bit 4 (0xeb9dee to 0xeb9e1a), stored in the
             * value with bit 0 of the root's flags (0xeb9e2c, 0xeb9e31), and
             * the emitter's +0xf0 becomes 1 (0xeb9e35). Whether one was found
             * is kept (`mov dword [rsp+0x1d0], 1` at 0xeb9e49, 0 at 0xeb9da6).
             * Then the search for "velocity" (0xeb9e5c to 0xeb9ef5: the guard
             * 0x5a8ddf0, the static 0x5a8ddf8). With none the value 0 is set
             * (0xeb9efb to 0xeb9f78). With one and no "impulse" the speed is
             * the length of the motion's position, or with bit 3 of the
             * value's flags of its linear part (three `cmov` of the members'
             * addresses, 0xeb9f9b to 0xeb9ff1), each float taken under bit 0,
             * 1 or 2 (0xeb9ff5 to 0xeba014), times the move factor
             * (0xeba059), and the emitter's speed becomes it (0xeba06c). The
             * speed over the value, 1.0 at most (0xeba093, 0xeba098), is the
             * motion's velocity (0xeba0a0) and is set as the other values are
             * (0xeba0b2 to 0xeba143) */
                if (owner->variables20[4] >= 0) {
                    /* four bytes in the base, as `slowed` is: 0 at 0xeb9da6, 1 at
                     * 0xeb9e49, tested by `cmp dword` at 0xeb9f85 */
                    int pushed = 0;
                    float speed = 0.0f;
                    for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                        Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                        static Name D_5a8dde8("impulse", false);
                        if (param->name == D_5a8dde8) {
                            param = emitter->arrayA0.at(i).get();
                            if (emitter->unknownf0 != 0) {
                                speed = param->value;
                            } else {
                                speed = emitter->speed;
                                if (!(param->flags & 0x10))
                                    speed *= emitter->move_factor;
                                param->value = speed;
                                param->Object016b9108::flags |= 1;
                                emitter->unknownf0 = 1;
                            }
                            pushed = 1;
                            break;
                        }
                    }
                    bool found = false;
                    unsigned i;
                    for (i = 0; i < emitter->arrayA0.size(); ++i) {
                        Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                        static Name D_5a8ddf8("velocity", false);
                        if (param->name == D_5a8ddf8) {
                            found = true;
                            break;
                        }
                    }
                    if (found) {
                        if (!pushed) {
                            const int axes = emitter->arrayA0.at(i).get()->flags;
                            float x = (axes & 8) == 0 ? motion.position.x : motion.linear.x;
                            float y = (axes & 8) == 0 ? motion.position.y : motion.linear.y;
                            float z = (axes & 8) == 0 ? motion.position.z : motion.linear.z;
                            if (!(axes & 1))
                                x = 0.0f;
                            if (!(axes & 2))
                                y = 0.0f;
                            if (!(axes & 4))
                                z = 0.0f;
                            speed = sqrtf(x * x + y * y + z * z) * emitter->move_factor;
                            emitter->speed = speed;
                        }
                        const float ratio = speed / emitter->arrayA0.at(i).get()->value;
                        const float share = ratio < 1.0f ? ratio : 1.0f;
                        motion.velocity = share;
                        SET_VARIABLE(4, share);
                    } else {
                        SET_VARIABLE(4, 0.0f);
                    }
                }
                /* the owner's id at +0x34 (`cmp dword [r13+0x34], 0; js 0xeba40d`
             * at 0xeba14e): the named values searched for "ang_velocity"
             * (0xeba159 to 0xeba209: the guard 0x5a8de00, the static
             * 0x5a8de08). With none the value 0 is set (0xeba20f to 0xeba28c).
             * With one, each float of the motion's angular part is cleared
             * where the value's flags lack bit 0, 1 or 2 (0xeba2a8 to
             * 0xeba2d1); its length (0xeba2e7 to 0xeba34e) over the value, 1.0
             * at most (0xeba352, 0xeba357), is the motion's angularVelocity
             * (0xeba35f) and is set as the other values are (0xeba371 to
             * 0xeba402) */
                if (owner->variables20[5] >= 0) {
                    bool found = false;
                    unsigned i;
                    for (i = 0; i < emitter->arrayA0.size(); ++i) {
                        Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                        static Name D_5a8de08("ang_velocity", false);
                        if (param->name == D_5a8de08) {
                            found = true;
                            break;
                        }
                    }
                    if (found) {
                        const int axes = emitter->arrayA0.at(i).get()->flags;
                        if (!(axes & 1))
                            motion.angular.x = 0.0f;
                        if (!(axes & 2))
                            motion.angular.y = 0.0f;
                        if (!(axes & 4))
                            motion.angular.z = 0.0f;
                        const float ratio = sqrtf(motion.angular.x * motion.angular.x +
                                                  motion.angular.y * motion.angular.y +
                                                  motion.angular.z * motion.angular.z) /
                                            emitter->arrayA0.at(i).get()->value;
                        const float share = ratio < 1.0f ? ratio : 1.0f;
                        motion.angularVelocity = share;
                        SET_VARIABLE(5, share);
                    } else {
                        SET_VARIABLE(5, 0.0f);
                    }
                }
                /* the owner's id at +0x54 (`cmp dword [r13+0x54], 0; js 0xeba573`
             * at 0xeba40d): the manager's slot 21 answers its value (`call
             * [rax+0xa8]` at 0xeba44c, behind the state's test and the loads
             * of the two handles and the id, 0xeba429 to 0xeba445), and the
             * id at +0x50 is then given slot 23's answer with no test of its
             * own (`call [rax+0xb8]` at 0xeba508). Without the first id, the
             * id at +0x50 (`cmp dword [r13+0x50], 0; js 0xeba706` at 0xeba573)
             * takes the named value "ragdoll_slide" (0xeba57e to 0xeba659: the
             * guard 0x5a8de10 tested in every turn, the static 0x5a8de18; the
             * value read through the array again), 0 when none is so named
             * (0xeba587, 0xeba593). 0xeba6c0 to 0xeba706, the last prints,
             * were NOT listed */
                if (owner->variables20[13] >= 0) {
                    SET_VARIABLE(13, FUN_013ba230());
                    SET_VARIABLE(12, FUN_013ba250());
                } else if (owner->variables20[12] >= 0) {
                    float value = 0.0f;
                    for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                        Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                        static Name D_5a8de18("ragdoll_slide", false);
                        if (param->name == D_5a8de18) {
                            value = emitter->arrayA0.at(i).get()->value;
                            break;
                        }
                    }
                    SET_VARIABLE(12, value);
                }
                /* the owner's id at +0x5c (`cmp dword [r13+0x5c], 0; js 0xeba899`
             * at 0xeba706) takes the named value "ragdoll_hit" (0xeba711 to
             * 0xeba7ec: the guard 0x5a8de20 tested in every turn, the static
             * 0x5a8de28; the value read through the array again), 0 when none
             * is so named (0xeba71a, 0xeba71e). The id at +0x48 (`cmp dword
             * [r13+0x48], 0; js 0xeba9d4` at 0xeba899) takes the listener's
             * depth_boy with bit 13 of the emitter's flags (`test ah, 0x20`
             * at 0xeba8ac; `vmovss xmm0, [rax+0x94]` at 0xeba95e) or its
             * depth_condor with bit 14 (`test ah, 0x40` at 0xeba8b5;
             * `[rax+0x98]` at 0xeba8e3) */
                if (owner->variables20[15] >= 0) {
                    float value = 0.0f;
                    for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                        Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                        static Name D_5a8de28("ragdoll_hit", false);
                        if (param->name == D_5a8de28) {
                            value = emitter->arrayA0.at(i).get()->value;
                            break;
                        }
                    }
                    SET_VARIABLE(15, value);
                }
                if (owner->variables20[10] >= 0) {
                    if (emitter->flags & 0x2000) {
                        SET_VARIABLE(10, listener->depth_boy);
                    } else if (emitter->flags & 0x4000) {
                        SET_VARIABLE(10, listener->depth_condor);
                    }
                }
            }
        }
        if (owner->variables20[6] >= 0) {
            bool found = false;
            for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                /* its guard (0x5a8de30) is tested in every turn of the loop
                 * (0xebaa26): the static stands in the loop's body */
                static Name D_5a8de38("footcontact_speed", false);
                if (param->name == D_5a8de38) {
                    /* the found one's value is set from inside the loop (the
                     * state asked at 0xebab31, reached by `je 0xebab25`) and
                     * read behind the state's test (0xebab46 to 0xebab64) */
                    found = true;
                    SET_VARIABLE(6, emitter->arrayA0.at(i).get()->value);
                    break;
                }
            }
            /* 0 when none is found (the state asked at 0xebaab1, the value at
             * 0xebaad0) */
            if (!found)
                SET_VARIABLE(6, 0.0f);
        }
        if (owner->variables20[7] >= 0) {
            SoundListenerExt *source = unknown160;
            if (!source)
                source = D_5938c40->world->camera2d8.get();
            /* with a listener and without, the tail stands whole (0xebac24,
             * 0xebac96) */
            if (source)
                SET_VARIABLE(7, source->spell_rate);
            else
                SET_VARIABLE(7, 0.0f);
        }
        /* the owner's id at +0x74 (`cmp dword [rbx+0x74], 0; js` at 0xebad17):
         * the emitter's scale (0xebad47) */
        if (owner->variables20[21] >= 0)
            SET_VARIABLE(21, emitter->scale);
        /* the named values searched for "no_buss" (0xebadb9 to 0xebae5f: the
         * guard 0x5a8de40 tested in every turn, the static 0x5a8de48); with one
         * so named nothing below is done (`je 0xebb596` at 0xebae4b) */
        bool noBuss = false;
        for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
            Counted00d5d040 *param = emitter->arrayA0.at(i).get();
            static Name D_5a8de48("no_buss", false);
            if (param->name == D_5a8de48) {
                noBuss = true;
                break;
            }
        }
        if (!noBuss) {
            /* the emitter's category_id is read ahead of the manager's +0x13c
             * (0xebae65, 0xebae6d) */
            const int category = emitter->category_id;
            if (unknown13c != 0) {
                /* 2: the volume 0 (0xebaf9e to 0xebafb6); 3: the sends 1 to 3 at
                 * level 0 (0xebae80 to 0xebaeb6). The 3 is tested first
                 * (`cmp ecx, 3` at 0xebae77) */
                if (category == 2) {
                    FUN_00ed7280(entry->handle(), 0.0f);
                } else if (category == 3) {
                    FUN_00ed77f0(entry->handle(), 1, 0.0f);
                    FUN_00ed77f0(entry->handle(), 2, 0.0f);
                    FUN_00ed77f0(entry->handle(), 3, 0.0f);
                }
            } else {
                /* 1: the volume 0 (0xebaec8 to 0xebaed4) */
                if (category == 1)
                    FUN_00ed7280(entry->handle(), 0.0f);
                /* the named value "rev_send" (0xebaef9 to 0xebafd9: the guard
                 * 0x5a8de50 tested in every turn, the static 0x5a8de58), 0
                 * when none is so named (`vxorps xmm0` at 0xebaf8f), times
                 * the named value "rev_send_ratio" (0xebaff2 to 0xebb0c8: the
                 * guard 0x5a8de60, the static 0x5a8de68), 1.0 when none
                 * (0xebb08e: the float at 0x14da0fc); the product (`vmulss
                 * xmm1, xmm0, xmm1` at 0xebb0d6) held between 0 and 1.0
                 * (0xebb0de to 0xebb0f2) is the send 1's level (FUN_00ed77f0
                 * at 0xebb0fe). The join (0xebb596) stands below */
                float revSend = 0.0f; /* derived name */
                for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                    Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                    static Name D_5a8de58("rev_send", false);
                    if (param->name == D_5a8de58) {
                        revSend = emitter->arrayA0.at(i).get()->value;
                        break;
                    }
                }
                float revSendRatio = 1.0f; /* derived name */
                for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                    Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                    static Name D_5a8de68("rev_send_ratio", false);
                    if (param->name == D_5a8de68) {
                        revSendRatio = emitter->arrayA0.at(i).get()->value;
                        break;
                    }
                }
                /* held between 0 and 1.0 by two branches (0xebb0de to 0xebb0f2) */
                float rev = revSendRatio * revSend; /* derived name */
                if (rev > 1.0f)
                    rev = 1.0f;
                else if (rev < 0.0f)
                    rev = 0.0f;
                FUN_00ed77f0(entry->handle(), 1, rev);
                /* the same with "del_send" (0xebb122 to 0xebb1f0: the guard
                 * 0x5a8de70, the static 0x5a8de78; 0 when none: `vxorps xmm1`
                 * at 0xebb1c8) and "del_send_ratio" (0xebb209 to 0xebb2cf: the
                 * guard 0x5a8de80, the static 0x5a8de88; 1.0 when none:
                 * 0xebb2b5): their product (`vmulss xmm2, xmm1, xmm2` at
                 * 0xebb2e5) held between 0 and 1.0 is the send 2's level
                 * (`mov esi, 2`, FUN_00ed77f0 at 0xebb309) */
                float delSend = 0.0f; /* derived name */
                for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                    Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                    static Name D_5a8de78("del_send", false);
                    if (param->name == D_5a8de78) {
                        delSend = emitter->arrayA0.at(i).get()->value;
                        break;
                    }
                }
                float delSendRatio = 1.0f; /* derived name */
                for (unsigned i = 0; i < emitter->arrayA0.size(); ++i) {
                    Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                    static Name D_5a8de88("del_send_ratio", false);
                    if (param->name == D_5a8de88) {
                        delSendRatio = emitter->arrayA0.at(i).get()->value;
                        break;
                    }
                }
                /* the same two branches (0xebb2e9 to 0xebb2fd) */
                float del = delSendRatio * delSend; /* derived name */
                if (del > 1.0f)
                    del = 1.0f;
                else if (del < 0.0f)
                    del = 0.0f;
                FUN_00ed77f0(entry->handle(), 2, del);
                /* "room_send_sub" (0xebb320 to 0xebb3b3: the guard 0x5a8de90
                 * tested in every turn, the static 0x5a8de98) is the send 3's
                 * level as it stands: no ratio, no product and no bounds
                 * (`vmovss xmm0, [rax+0x2c]` at 0xebb3f3 goes to FUN_00ed77f0
                 * at 0xebb3f8). Found or not, the handle and the send's
                 * number are loaded in each arm (`mov esi, 3` at 0xebb3c1 and
                 * at 0xebb3e7; `mov edi, [rbx+0xc]` at 0xebb3ca and 0xebb3f0)
                 * and only the call is shared: two calls, 0 given with none
                 * (`vxorps xmm0` at 0xebb3c6). The three sends are not one
                 * body: this one has one search, the other two have two */
                bool found = false;
                unsigned i;
                for (i = 0; i < emitter->arrayA0.size(); ++i) {
                    Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                    static Name D_5a8de98("room_send_sub", false);
                    if (param->name == D_5a8de98) {
                        found = true;
                        break;
                    }
                }
                if (found)
                    FUN_00ed77f0(entry->handle(), 3, emitter->arrayA0.at(i).get()->value);
                else
                    FUN_00ed77f0(entry->handle(), 3, 0.0f);
                /* the filter (0xebb3fd to 0xebb596): the emitter's level at
                 * +0x98 times 0.01 (`vmulss xmm0, xmm0, [0x14da12c]` at
                 * 0xebb413) is the third float of sceSndxInstanceSetFilter,
                 * in line here with 7 (0xebb485), 0x10 (0xebb4ce) and zeros;
                 * its trace at 0xebb530 to 0xebb591 */
                sceSndxInstanceSetFilter(entry->handle(), 7, 0, 0, 0.0f, 0.0f,
                                         emitter->level98 * 0.01f, 0x10);
            }
        }
        /* the join of every way above (0xebb596): the instance's flags read
         * again (the word cleared at 0xebb59e, FUN_00ed7980 at 0xebb5b5).
         * With neither bit 1 nor bit 17 (`test dword [rsp+0x270], 0x20002`
         * at 0xebb5ba): where +0x138 differs from whether +0x131 or +0x130
         * is set (0xebb5c7 to 0xebb5ec) and neither is (0xebb5ee to
         * 0xebb5fa), FUN_00ed6ef0 with 0 (0xebb602); the two are read again
         * behind that call (0xebb607 to 0xebb61a) and, with one set and the
         * emitter's flags lacking bit 20 (`test byte [r12+0xd6], 0x10` at
         * 0xebb61c), FUN_00ed6ef0 with 1 (0xebb630) */
        u32 instanceFlags = 0; /* derived name */
        FUN_00ed7980(entry->handle(), &instanceFlags);
        if (!(instanceFlags & 0x20002)) {
            if (unknown138 != (unknown131 || unknown130) && !(unknown131 || unknown130))
                FUN_00ed6ef0(entry->handle(), false);
            if ((unknown131 || unknown130) && !(emitter->flags & 0x100000))
                FUN_00ed6ef0(entry->handle(), true);
        }
        /* the arm's last statement: the motion handed to the emitter's slot
         * 14 (0xebb635 to 0xebb644) */
        emitter->slot14(&motion);
    }
    /* every way that goes on meets here (0xebb64f: from 0xeb7778, 0xeb7783,
     * 0xeb778e and the arm's end). An entry whose +0x2c is 4 is left as it
     * is (`cmp eax, 4; je 0xebba51` at 0xebb653); for the others the request
     * taken at the start (kept at [rsp+0x1c8], loaded at 0xebb647) is
     * switched on: 1 to 8 through the table at 0x155b1b0 (`dec ecx; cmp ecx,
     * 7; jbe` at 0xebb65c, the jump at 0xebb67f).
     * 1 (0xebb681): the instance started (FUN_00ed6df0), +0x2c becomes 2.
     * 2 (0xebb697): started unless its state has bit 1 (FUN_00ed8100, `test
     * al, 2` at 0xebb6a0), then released (sceSndxInstanceDoRelease in line,
     * 0xebb6ad to 0xebb79d), +0x2c becomes 2.
     * 3 (0xebb7aa): the fade (FUN_00ed7010) over the emitter's fadeTime,
     * read ahead of the handle (0xebb7aa, 0xebb7b4), or over 0.2 where
     * that is not above 0.00001 (`vucomiss xmm1, xmm0; jae` at 0xebb7c0: the
     * floats at 0x14da108 and 0x14da130); +0x2c becomes 1.
     * 4 (0xebb7cf): paused (FUN_00ed6ef0 with 1), +0x2c becomes 3.
     * 5 (0xebb7ea): the state asked first (kept in r15d across the call at
     * 0xebb7f9), resumed (FUN_00ed6ef0 with 0), started unless the state
     * had bit 1 (0xebb801), +0x2c becomes 2.
     * 6 (0xebb81d): paused, the emitter's request becomes 7 (0xebb82b),
     * +0x2c becomes 3. 7 (0xebb844): the request becomes 5, +0x2c becomes 3.
     * 8 (0xebb85d): the fade over 0.2, +0x2c becomes 1 */
    if (entry->unknown2c == 4)
        return;
    switch (request) {
    case 1:
        FUN_00ed6df0(entry->handle());
        entry->unknown2c = 2;
        break;
    case 2:
        if (!(FUN_00ed8100(entry->handle()) & 2))
            FUN_00ed6df0(entry->handle());
        sceSndxInstanceDoRelease(entry->handle());
        entry->unknown2c = 2;
        break;
    case 3:
        /* two calls, each with its +0x2c = 1: the base's compare is a
         * branch into case 8's block (`jae 0xebb861` at 0xebb7c4: the
         * 0.2's arm is the one jumped to), the fade's arm its fall (`jmp
         * 0xebb869` at 0xebb7ca), not a choice of the seconds ahead of one
         * call */
        if (emitter->fadeTime > 0.00001f) {
            FUN_00ed7010(entry->handle(), emitter->fadeTime);
            entry->unknown2c = 1;
            break;
        }
        FUN_00ed7010(entry->handle(), 0.2f);
        entry->unknown2c = 1;
        break;
    case 4:
        FUN_00ed6ef0(entry->handle(), true);
        entry->unknown2c = 3;
        break;
    case 5: {
        const int state = FUN_00ed8100(entry->handle()); /* derived name */
        FUN_00ed6ef0(entry->handle(), false);
        if (!(state & 2))
            FUN_00ed6df0(entry->handle());
        entry->unknown2c = 2;
        break;
    }
    case 6:
        FUN_00ed6ef0(entry->handle(), true);
        emitter->unknownD0 = 7;
        entry->unknown2c = 3;
        break;
    case 7:
        emitter->unknownD0 = 5;
        entry->unknown2c = 3;
        break;
    case 8:
        FUN_00ed7010(entry->handle(), 0.2f);
        entry->unknown2c = 1;
        break;
    }
    /* behind the switch an entry whose +0x2c is 1 (`cmp eax, 1; jne
     * 0xebba51` at 0xebb663 on the default's way; cases 3 and 8 fall in at
     * 0xebb876) asks how far the instance's fade has come (the library's
     * GetFadeInfo in line, 0xebb876 to 0xebba3f) and, past 0.99999
     * (`vucomiss xmm0, [0x14da134]; jbe` at 0xebba3f), has its +0x2c cleared
     * (0xebba49). 0xebba51 is the one way out of every case (the guard's
     * word read again, the jump to the common return at 0xeb6c9f) */
    if (entry->unknown2c == 1) {
        float progress; /* derived name */
        sceSndxInstanceGetFadeInfo(entry->handle(), &progress);
        if (progress > 0.99999f)
            entry->unknown2c = 0;
    }
}
