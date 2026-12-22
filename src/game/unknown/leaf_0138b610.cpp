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

/* derived names: the states written out under the lock at +0x348. The
 * first argument is not read. */
// NONMATCHING: 1048 bytes for 1048, every instruction but the table's address (round 2154B): the base forms
// it after the call of FUN_01344d90 (0x138b740), the build before it (its node carries the order of the count's
// address, which goes through it: selection order; the base's count is one add, 0x138b727). A reference to the
// table taken before the lock gives the same object
void FUN_0138b610(void *unused, Object016ce308 *data) /* derived name */
{
    data->lock348.lock();
    writeObjectStates(data);
    data->lock348.unlock();
}
