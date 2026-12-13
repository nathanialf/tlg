/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016ce308.h"
#include "tlg_game_text01342f30.h"

/* derived names: "PerpetualData"'s table at +0x118 written out to its
 * array "objectStatesSerialize" under the lock at +0x348: the array emptied
 * to the table's count (FUN_01344d90), then each entry, bucket by bucket,
 * appended as the name of "<key>\t<value>" (the key's name kept across the
 * entries and assigned each time, `cmp edi, eax; je` at 0x138b7d5; the
 * value's copied in each). The first argument is not read. */
// NONMATCHING: 1026 bytes against 1048 single-unit (round 1850C, 3 compiles). (1) The key's name
// is given back in the base inside the lock (0x138b9ce to 0x138b9e9, before the unlock's
// `lock cmpxchg` at 0x138b9fc); declared here at the function's scope it goes after the unlock.
// The key is carried across the entries (Name::operator='s self test `cmp edi, eax; je` at
// 0x138b7d5), so it is not a temporary of one statement. (2) FUN_008edad0's residual
// (leaf_008edad0.cpp, leaf_008192d0.cpp): the iterator's first search of the buckets walks them
// with a pointer in the base (`lea rax, [rbx+0x118]`, `mov r15, [rax]; add rax, 8`, 0x138b740
// to 0x138b768), the build indexes the table and threads the end; the frame's slots follow
void FUN_0138b610(void *unused, Object016ce308 *data) /* derived name */
{
    data->lock348.lock();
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
    data->lock348.unlock();
}
