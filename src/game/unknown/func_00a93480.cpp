/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a93480 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt). Then, in declaration order, 11 names
 * from strings, each registered with Name's destructor (0x1331800), and 5
 * lists, each destroyed by the array destructor the compiler writes for it
 * (0xa948e0, 0xa94ac0, 0xa94ca0, 0xa94da0, 0xa94e10). What reads them is not
 * traced. */

// NONMATCHING: the file's initializer (FUN_00a93480) is equal in bytes, but it
// registers the 10-name list's destructor (0xa94da0), a loop in the base that
// the build unrolls (596 bytes against 99), so no row places it.

extern const char D_15a6457[10];
extern const char D_15a6461[28];
extern const char D_15a647d[39];
extern const char D_15a64a4[27];
extern const char D_15a64bf[27];
extern const char D_15a64da[27];
extern const char D_15a64f5[27];
extern const char D_15a6510[19];
extern const char D_15a6523[6];
extern const char D_15a6529[14];
extern const char D_15a6537[14];
extern const char D_15a6545[25];
extern const char D_15a655e[25];
extern const char D_15a6577[25];
extern const char D_15a6590[25];
extern const char D_15a65a9[25];
extern const char D_15a65c2[25];
extern const char D_15a65db[13];
extern const char D_15a66a8[15];
extern const char D_15a66d2[15];
extern const char D_15a66e1[27];
extern const char D_15a66fc[15];
extern const char D_15a670b[27];
extern const char D_15a6726[15];
extern const char D_15a6751[12];
extern const char D_15a675d[21];
extern const char D_15a6782[22];
extern const char D_15a67a8[21];
extern const char D_15a67cd[22];
extern const char D_15c8db4[7];
extern const char D_15ca367[8];
extern const char D_15cafd4[11];
extern const char D_15cb026[11];
extern const char D_15cb078[11];
extern const char D_15cb0c5[11];
extern const char D_15cb216[9];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5829880(D_15cb5dd, false);
Name D_5829884(D_15cb5e6, false);
Name D_58296fc;
Name D_58296f8(D_15ca367, false);
Name D_58296c0(D_15a6457, false);
Name D_5829888(D_15a6461, false);
Name D_582988c(D_15a647d, false);

static Name D_5829730[] = {Name(D_15a675d, false), Name(D_15a64a4, false), Name(D_15a6782, false),
                           Name(D_15a64bf, false), Name(D_15a67a8, false), Name(D_15a64da, false),
                           Name(D_15a67cd, false), Name(D_15a64f5, false)};

/* a vector whose address FUN_00a927d0 and FUN_00a92990 hand on (0xa927ea,
 * 0xa929c4); external until those functions are in this file */
Vector4 D_5829700(0.0f, 0.0f, 0.0f, 0.0f);

Name D_58296c4(D_15a6510, false);
Name D_5829694(D_15c8db4, false);
Name D_5829698(D_15a6523, false);

static Name D_58296a0[] = {Name(D_15a6529, false), Name(D_15a6537, false), Name(D_15a6545, false),
                           Name(D_15a655e, false), Name(D_15a6577, false), Name(D_15a6590, false),
                           Name(D_15a65a9, false), Name(D_15a65c2, false)};

/* pairs: an attack volume's name and its foot's (FUN_00a92c30 indexes the
 * pair, `lea rax, [rcx+rax*8+4]` at 0xa92cae) */
static Name D_5829710[][2] = {{Name(D_15a66e1, false), Name(D_15a66fc, false)},
                              {Name(D_15a670b, false), Name(D_15a6726, false)}};

Name D_5829720;

static Name D_58296d0[] = {Name(D_15cb026, false), Name(D_15a66fc, false), Name(D_15cafd4, false),
                           Name(D_15a6726, false), Name(D_15cb0c5, false), Name(D_15a66a8, false),
                           Name(D_15cb078, false), Name(D_15a66d2, false), Name(D_15a65db, false),
                           Name(D_15a6751, false)};

static Name D_5829724[] = {Name(D_15cb216, false), Name(D_15ca367, false), Name(D_15cb078, false)};

/* derived names: a soldier excluded from the kick judge's test of one foot:
 * the soldier's name and the foot's (the second of a pair of D_5829710) */
struct KickExclusion00a92c30 { /* derived name */

    KickExclusion00a92c30(const Name &soldier_, const Name &foot_) : soldier(soldier_), foot(foot_)
    {
    }

    Name soldier; /* +0x0 */
    Name foot;    /* +0x4 */
};

/* derived name: the kick judge at +0x908 of the game's world (the script
 * functions Soldier_ExcludeJudgeKick_Enter and _Leave, FUN_0046fb90 and
 * FUN_0046fcd0, hand it here); its exclusions under their own lock */
class KickJudge00a92c30 /* derived name */
{
  public:
    u8 unknown0[0x20];
    Array01343a80<KickExclusion00a92c30> exclusions; /* +0x20 */
};

/* derived name: the foot an attack volume of the hand belongs to, from the
 * pairs of D_5829710 ("JudgeVol_jt_attack_Hand_Rt" to "Rd_FootBase_FR",
 * "JudgeVol_jt_attack_Hand_Lf" to "Rd_FootBase_FL"); the empty name
 * D_5829720 for any other */
static Name footOfVolume(Name volume)
{
    for (int i = 0; i < 2; ++i)
        if (D_5829710[i][0] == volume)
            return D_5829710[i][1];
    return D_5829720;
}

/* derived name: the soldier excluded from the judge's test of the foot the
 * volume names (enter) or the exclusion taken away again, the last one
 * equal to it replaced by the list's last; nothing for a volume of no foot */
// NONMATCHING: 219/314 in common (1243 bytes against 1281); the calls, their order and the
// table lookup are the base's. Left: pushfq/popfq after both lock cmpxchg of the lock's wait
// (the pool's wall class); the growth's reallocation looks the block's owner up without the
// base's null default (`cmp byte [rsi-0x10], 0xa`, tlg_game_block.h's open split); the thread's
// queue a __tls_get_addr call single-unit; the volume's foot kept in rsi across the releases
// in the base, the judge in the build.
void FUN_00a92c30(KickJudge00a92c30 *judge, const Name *soldier, const Name *volume,
                  bool enter) /* derived name */
{
    Name foot = footOfVolume(*volume);
    if (foot.index == 0)
        return;
    Array01343a80<KickExclusion00a92c30> &exclusions = judge->exclusions;
    exclusions.lock.lock();
    if (enter) {
        exclusions.push(KickExclusion00a92c30(*soldier, foot));
    } else {
        const int count = exclusions.size();
        for (s64 i = count; i > 0; --i) {
            const KickExclusion00a92c30 &exclusion = exclusions.begin()[i - 1];
            if (exclusion.soldier == *soldier && exclusion.foot == foot) {
                exclusions.removeSwap(i - 1);
                break;
            }
        }
    }
    exclusions.lock.unlock();
}
