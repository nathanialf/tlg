/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016ce240.h"
#include "tlg_game_text01342f30.h"

/* derived names: "GameProgress"'s table at +0xa8 written out to its array
 * "objectStatesSerialize", as FUN_0138b610's writeObjectStates does
 * "PerpetualData"'s: the array emptied to the table's count (FUN_01344d90),
 * then each entry, bucket by bucket, appended as the name of
 * "<key>\t<value>". The key's name is given back before the caller's unlock
 * (0x138a82e, 0x138a85c) */
inline void writeObjectStates(Object016ce240 *data)
{
    data->objectStatesSerialize.clear(data->tablea8.size());
    Name key;
    NameTable<Entry00a18f00, 64>::Iterator entries(data->tablea8);
    while (Entry00a18f00 *entry = entries.next()) {
        key = entry->name;
        Name value = entry->value;
        Text01342f30 text;
        text.format("%s\t%s", key.string(), value.string());
        data->objectStatesSerialize.pushOwned(Name(Name::intern(text.text)));
    }
}

/* derived names: slot 2 of the vtable at 0x16ce288, FUN_0138b610's twin for
 * the other class: the states written out under the lock at +0x30c. The
 * first argument, the vtable's holder, is not read; the object comes as a
 * plain address (the count is read at one offset from it, 0x138a587, and the
 * table's address formed after the call, 0x138a5a0). */
// NONMATCHING: 253 of 255 instructions, 1048 bytes for 1048 (round 2264C), FUN_0138b610's one pair again: the second
// read of the value's index stands after the shift of the key's in the base (0x138a683, 0x138a687), before it here
void FUN_0138a470(void *unused, void *object) /* derived name */
{
    Object016ce240 *data = static_cast<Object016ce240 *>(object);
    data->lock30c.lock();
    writeObjectStates(data);
    data->lock30c.unlock();
}
