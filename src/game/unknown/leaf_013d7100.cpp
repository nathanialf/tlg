/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_simd.h"

class Object016b9108;

/* derived names: the 0x80-byte record FUN_013d7100 makes: a kind (2) and an
 * index (-1), three arrays with their locks and the words between them,
 * then the two words at +0x38 and the third array's count cleared in the
 * body. The arrays' elements are not traced. */
struct Record013d7100 { /* derived name */

    Record013d7100() : kind(2), index(-1), unknown38(0)
    {
        unknown38 = 0;
        unknown3c = 0.0f;
        values60.removeAll();
    }

    int kind;                    /* +0x0 */
    int index;                   /* +0x4 */
    Array01343a80<int> values8;  /* +0x8 */
    Array01343a80<int> values20; /* +0x20 */
    int unknown38;               /* +0x38 */
    float unknown3c;             /* +0x3c: its zero a store of its own beside +0x38's */
    u8 unknown40[0x20];
    Array01343a80<int> values60; /* +0x60 */
    u8 unknown78[0x8];
};

/* derived names: the member at +0x4b0 and +0x590 of the object FUN_00f71bc0
 * builds (0xe0 apart; FUN_00f71bc0 calls FUN_013d7100 on both). Only what
 * FUN_013d7100 sets is named. */
class Member013d7100 /* derived name */
{
  public:
    void FUN_013d7100();

  private:
    u8 unknown0[0x40];
    Vec4 unknown40; /* +0x40 */
    u8 unknown50[0x30];
    int unknown80; /* +0x80 */
    u8 unknown84[0x4];
    Ref00503fb0<Object016b9108> ref88; /* +0x88 */
    Ref00503fb0<Object016b9108> ref90; /* +0x90 */
    void *unknown98;                   /* +0x98 */
    u8 unknowna0[0x20];
    Record013d7100 *record; /* +0xc0: a new one from FUN_013d7100 */
    u8 unknownc8[0x8];
    int unknownd0; /* +0xd0 */
    int unknownd4; /* +0xd4 */
    u8 unknownd8[0x8];
};

/* FUN_013d7100: the member set back: the vector and the pointer cleared,
 * both references emptied, the three words cleared, then a new record */
void Member013d7100::FUN_013d7100()
{
    unknown40 = _mm_setzero_ps();
    unknown98 = 0;
    ref88.clear();
    ref90.clear();
    unknownd0 = 0;
    unknown80 = 0;
    unknownd4 = 0;
    record = new Record013d7100;
}
