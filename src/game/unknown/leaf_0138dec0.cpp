/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: the accessor of the table of 2 named values: the guarded
 * static array at 0x5828810 (guard 0x5828808; its destructor
 * FUN_00a662b0 registered with __cxa_atexit) and the guarded static table
 * over it at 0x5828830 (guard 0x5828828, vtable 0x16ce640). Called by the
 * three slots below; static, as DECISIONS.md D50's addendum rules: the
 * base drops its constant return, which IPSCCP does for local linkage only. */
extern const char D_15cc29a[6]; /* "FALSE" */
extern const char D_15a56cb[5]; /* "TRUE" */

// NONMATCHING: equal but for one store pair: the base stores the values pointer
// (+0x18) before the count (+0x10), which NamedValueTable's constructor gives when
// the count is assigned in its body (measured round 1228D: equal); the header is
// included by 1184 units, so that change waits for a ruling.
static Object016ce640 &FUN_00a658f0()
{
    static NamedValue D_5828810[] = {
        {D_15cc29a, {0x7f, 0x7f, 0x7f}, 0},
        {D_15a56cb, {0x00, 0x00, 0xff}, 1},
    };
    static Object016ce640 D_5828830(D_5828810);
    return D_5828830;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce868 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a658f0 returns. The accessor's return is the
 * constant address of its static (IPSCCP), so the call is
 * kept and the table is reached at 0x5828830 directly. */
class Object016ce868 /* derived name */
{
  public:
    virtual ~Object016ce868() {}

    virtual const Name *FUN_0138dec0(int index) const;
    virtual int FUN_0138def0(int index) const;
    virtual const char *FUN_0138df20(int index, const char *fallback) const;
};

const Name *Object016ce868::FUN_0138dec0(int index) const
{
    return FUN_00a658f0().entry(index);
}

int Object016ce868::FUN_0138def0(int index) const
{
    return FUN_00a658f0().value(index);
}

const char *Object016ce868::FUN_0138df20(int index, const char *fallback) const
{
    return FUN_00a658f0().name(index, fallback);
}
