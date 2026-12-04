/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived name: the class of the objects the record is given, one over its
 * references' (each exchange compares the argument first: `cmp rsi, r14` at
 * 0x3ec134); not traced */
struct Value003ec0f0 : Object016b9108 {};

/* derived names: six counted references another thread may replace and a
 * float, made by FUN_003ec0f0 for FUN_003fd0a0, FUN_004021a0 and
 * FUN_00402fe0; their meaning is not traced */
class Record003ec0f0 /* derived name */
{
  public:
    Record003ec0f0(Value003ec0f0 *first, Value003ec0f0 *second, Value003ec0f0 *third,
                   Value003ec0f0 *fourth, Value003ec0f0 *fifth, Value003ec0f0 *sixth, float value);

  private:
    AtomicRef0045c470<Object016b9108> unknown0;  /* +0x0 */
    AtomicRef0045c470<Object016b9108> unknown8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> unknown10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> unknown18; /* +0x18 */
    AtomicRef0045c470<Object016b9108> unknown20; /* +0x20 */
    AtomicRef0045c470<Object016b9108> unknown28; /* +0x28 */
    float unknown30;                             /* +0x30 */
};

/* the references made empty (the six stores joined in one fill of 0x30
 * bytes at 0x3ec10d), then each set in turn, the float last */
Record003ec0f0::Record003ec0f0(Value003ec0f0 *first, Value003ec0f0 *second, Value003ec0f0 *third,
                               Value003ec0f0 *fourth, Value003ec0f0 *fifth, Value003ec0f0 *sixth,
                               float value)
{
    unknown0.set(first);
    unknown8.set(second);
    unknown10.set(third);
    unknown18.set(fourth);
    unknown20.set(fifth);
    unknown28.set(sixth);
    unknown30 = value;
}
