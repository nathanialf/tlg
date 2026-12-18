/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_record00385c30.h"

/* derived names: the array of 64-byte records FUN_003806f0 appends to and
 * inserts into: at the count the record is appended (push, out of line:
 * the tail jump to FUN_00385c30 at 0x134e4b7); elsewhere the bytes to move
 * worked out first (`sub r12d, r15d; jne`, `shl r12d, 6`), the count raised
 * and the block grown, the records from the index moved up one (memmove)
 * and the copy put in the freed slot (Entries0035adf0's insertion) */
class Records0134e480 : public Array05943280<Record00385c30> /* derived name */
{
  public:
    void insert(const Record00385c30 &record, unsigned index); /* derived name */
};

/* FUN_0134e480, called by FUN_003806f0 */
void Records0134e480::insert(const Record00385c30 &record, unsigned index)
{
    const unsigned moved = count - index;
    if (moved == 0) {
        push(record);
        return;
    }
    const unsigned bytes = moved * unsigned(sizeof(Record00385c30));
    append();
    memmove(&data[index] + 1, &data[index], bytes);
    new (&data[index]) Record00385c30(record);
}
