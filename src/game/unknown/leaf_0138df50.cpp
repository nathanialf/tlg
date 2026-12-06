/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: the accessor of the table of 3 named values: the guarded
 * static array at 0x5828860 (guard 0x5828858; its destructor
 * FUN_00a66330 registered with __cxa_atexit) and the guarded static table
 * over it at 0x5828890 (guard 0x5828888, vtable 0x16ce688). Called by the
 * three slots below; static, as DECISIONS.md D50's addendum rules: the
 * base drops its constant return, which IPSCCP does for local linkage only. */
extern const char D_15cc29a[6]; /* "FALSE" */
extern const char D_14cc6f5[3]; /* "IN" */
extern const char D_15a56d0[4]; /* "OUT" */

// NONMATCHING: equal but for one store pair: the base stores the values pointer
// (+0x18) before the count (+0x10), which NamedValueTable's constructor gives when
// the count is assigned in its body (measured round 1228D: equal); the header is
// included by 1184 units, so that change waits for a ruling.
static Object016ce688 &FUN_00a65a40()
{
    static NamedValue D_5828860[] = {
        {D_15cc29a, {0x7f, 0x7f, 0x7f}, 0},
        {D_14cc6f5, {0xff, 0x00, 0x00}, 1},
        {D_15a56d0, {0xff, 0x00, 0xff}, 2},
    };
    static Object016ce688 D_5828890(D_5828860);
    return D_5828890;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce8a0 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a65a40 returns. The accessor's return is the
 * constant address of its static (IPSCCP), so the call is
 * kept and the table is reached at 0x5828890 directly. */
class Object016ce8a0 /* derived name */
{
  public:
    virtual ~Object016ce8a0() {}

    virtual const Name *FUN_0138df50(int index) const;
    virtual int FUN_0138df80(int index) const;
    virtual const char *FUN_0138dfb0(int index, const char *fallback) const;
};

const Name *Object016ce8a0::FUN_0138df50(int index) const
{
    return FUN_00a65a40().entry(index);
}

int Object016ce8a0::FUN_0138df80(int index) const
{
    return FUN_00a65a40().value(index);
}

const char *Object016ce8a0::FUN_0138dfb0(int index, const char *fallback) const
{
    return FUN_00a65a40().name(index, fallback);
}
