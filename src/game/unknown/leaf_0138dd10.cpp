/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: the accessor of the table of 2 named values: the guarded
 * static array at 0x5828720 (guard 0x5828718; its destructor
 * FUN_00a66130 registered with __cxa_atexit) and the guarded static table
 * over it at 0x5828740 (guard 0x5828738, vtable 0x16ce568). Called by the
 * three slots below; static, as DECISIONS.md D50's addendum rules: the
 * base drops its constant return, which IPSCCP does for local linkage only. */
extern const char D_15cc29a[6]; /* "FALSE" */
extern const char D_15a56cb[5]; /* "TRUE" */

// NONMATCHING: equal but for one store pair: the base stores the values pointer
// (+0x18) before the count (+0x10), which NamedValueTable's constructor gives when
// the count is assigned in its body (measured round 1228D: equal); the header is
// included by 1184 units, so that change waits for a ruling.
static Object016ce568 &FUN_00a65500()
{
    static NamedValue D_5828720[] = {
        {D_15cc29a, {0x7f, 0x7f, 0x7f}, 0},
        {D_15a56cb, {0xff, 0x00, 0x00}, 1},
    };
    static Object016ce568 D_5828740(D_5828720);
    return D_5828740;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce7c0 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a65500 returns. The accessor's return is the
 * constant address of its static (IPSCCP), so the call is
 * kept and the table is reached at 0x5828740 directly. */
class Object016ce7c0 /* derived name */
{
  public:
    virtual ~Object016ce7c0() {}

    virtual const Name *FUN_0138dd10(int index) const;
    virtual int FUN_0138dd40(int index) const;
    virtual const char *FUN_0138dd70(int index, const char *fallback) const;
};

const Name *Object016ce7c0::FUN_0138dd10(int index) const
{
    return FUN_00a65500().entry(index);
}

int Object016ce7c0::FUN_0138dd40(int index) const
{
    return FUN_00a65500().value(index);
}

const char *Object016ce7c0::FUN_0138dd70(int index, const char *fallback) const
{
    return FUN_00a65500().name(index, fallback);
}
