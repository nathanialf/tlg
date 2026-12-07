/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the 0x20-byte element FUN_00352860 puts into its array:
 * a 16-byte aligned point copied lane by lane, then 8 bytes copied as one
 * (`mov rdx, [r14+0x10]`); the block asked for with alignment 16 */
struct Entry0035adf0 { /* derived name */
    Float4A point;     /* +0x0 */
    void *unknown10;   /* +0x10: not traced */
};

/* derived names: an array of those entries with an insertion at an index:
 * at the count the entry is appended, the block grown through the owner
 * its header names (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx,
 * 0xa; jne` at 0x35ae71); elsewhere the count raised, the block grown
 * through the plain growth (append(): the count raised and the block
 * grown, its slot left unused; the bytes moved worked out before it,
 * `shl r13d, 5` at 0x35ae9e), the entries from the index moved up one
 * (memmove) and the copy put in the freed slot */
class Entries0035adf0 : public Array05943280<Entry0035adf0> /* derived name */
{
  public:
    void insert(const Entry0035adf0 &entry, unsigned index); /* derived name */
};

/* FUN_0035adf0, called twice by FUN_00352860 */
void Entries0035adf0::insert(const Entry0035adf0 &entry, unsigned index)
{
    const unsigned moved = count - index;
    if (moved == 0) {
        pushOwned(entry);
        return;
    }
    const unsigned bytes = moved * unsigned(sizeof(Entry0035adf0));
    append();
    memmove(&data[index] + 1, &data[index], bytes);
    new (&data[index]) Entry0035adf0(entry);
}
