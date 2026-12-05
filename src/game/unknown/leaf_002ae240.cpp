/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7ea8.h"

/* derived names: the handler of Object016a7ea8's type, a constant object
 * at 0x179f788 whose vtable is at 0x16a7e60 (slots 0, 2 and 5 the empty
 * body 0x1af750, slot 1 0x2ae230, slot 3 0x58a0, slot 4 0x57e840, slot 6
 * FUN_002ae240). FUN_002aa7b0 passes it to the type registry FUN_00cbb0e0
 * (lea at 0x2ae032) with the size 0x420 and the factory FUN_002aa650. Only
 * slot 6 is written; its second argument is not read. */
class Handler016a7e60 /* derived name */
{
  public:
    virtual void slot0(); /* derived name: 0x1af750 */
    virtual void slot1(); /* derived name: 0x2ae230 */
    virtual void slot2(); /* derived name: 0x1af750 */
    virtual int slot3();  /* derived name: 0x58a0 */
    virtual void slot4(); /* derived name: 0x57e840, not traced */
    virtual void slot5(); /* derived name: 0x1af750 */
    virtual void FUN_002ae240(void *unknown, Object016a7ea8 *object);
};

/* derived name: empties the object's arrays: the int at +0x288 cleared,
 * the Names emptied (clear(0), a call) and the entries emptied and their
 * block given back (clear(), in line) */
// NONMATCHING: 62/91 single-file, 359 bytes against 370 (round 803E): the base keeps the
// reallocation's owner lookup with its null arm (`movzx ecx, byte [rsi-0x10]; xor edi, edi; cmp
// ecx, 0xa; jne`), the open split of docs/NOTES.md round 334C; everything before it is equal.
void Handler016a7e60::FUN_002ae240(void *, Object016a7ea8 *object)
{
    object->flags288 = 0;
    object->names250.clear(0);
    object->entries268.clear();
}
