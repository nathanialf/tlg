/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016ce308.h"
#include "tlg_game_text01342f30.h"

/* derived names: "PerpetualData"'s table at +0x118 written out to its
 * array "objectStatesSerialize": the array emptied to the table's count
 * (FUN_01344d90), then each entry, bucket by bucket, appended as the name
 * of "<key>\t<value>" (the key's name kept across the entries and assigned
 * each time, `cmp edi, eax; je` at 0x138b7d5; the value's copied in each).
 * A function of its own, in line in its one caller: the key's name is
 * given back before the caller's unlock (0x138b9ce, 0x138b9fc) */
inline void writeObjectStates(Object016ce308 *data)
{
    data->objectStatesSerialize.clear(data->table118.size());
    Name key;
    NameTable<Entry00a18f00, 64>::Iterator entries(data->table118);
    while (Entry00a18f00 *entry = entries.next()) {
        key = entry->name;
        Name value = entry->value;
        Text01342f30 text;
        text.format("%s\t%s", key.string(), value.string());
        data->objectStatesSerialize.pushOwned(Name(Name::intern(text.text)));
    }
}

/* derived names: slot 2 of the vtable at 0x16ce2d0: the states written out
 * under the lock at +0x348. The first argument, the vtable's holder, is not
 * read; the object comes as a plain address (the count is read at one offset
 * from it, 0x138b727, and the table's address formed after the call,
 * 0x138b740). */
// NONMATCHING: 253 of 255 instructions, 1048 bytes for 1048 (round 2262C). Left: the second read of the value's
// index stands after the shift of the key's in the base (0x138b823, 0x138b827), before it here: the post-RA
// scheduler has the load ready one cycle after the `lock inc`, the base's order wants two (no row holds the pair)
void FUN_0138b610(void *unused, void *object) /* derived name */
{
    Object016ce308 *data = static_cast<Object016ce308 *>(object);
    data->lock348.lock();
    writeObjectStates(data);
    data->lock348.unlock();
}
