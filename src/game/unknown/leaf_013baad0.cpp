/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_namebuckets.h"
#include "tlg_libc.h"

/* derived names: the index of a string's entry in the name table, made when
 * there is none (0 for a null or empty string). Under the bucket's lock
 * (the low 16 bits of the hash) the chain is walked from the bucket's first
 * index for an entry of the same hash whose string starts with the length's
 * bytes of this one; found, its count is raised (and its hold, when the
 * count was 0: an entry whose last reference is being dropped) and its
 * index returned. Otherwise a 32-byte entry is taken from the arena, the
 * string kept as it is (literal: the caller's array lives as long as the
 * program) or copied into a block of its own with its terminator, the
 * entry made the chain's first and the count of entries made raised. The
 * count compared is the length as 32 bits (`mov eax, eax` before the walk),
 * and the copy's terminator is stored through strncpy's result (`mov byte
 * [rax+r14], 0`). */
unsigned FUN_013baad0(const char *string, unsigned hash, size_t length,
                      bool literal) /* derived name */
{
    if (string == 0 || *string == 0)
        return 0;
    int *bucket = &D_5949980[hash & 0xffff];
    unsigned first = lockBucket(bucket);
    unsigned index;
    for (index = *bucket & 0x7fffffff; index != 0; index = D_17ac870[index].nextc) {
        const NameTableEntry017ac870 &entry = D_17ac870[index];
        if (entry.hash8 == hash && strncmp(entry.string0, string, unsigned(length)) == 0)
            break;
    }
    if (index != 0) {
        if (__sync_fetch_and_add(&D_17ac870[index].references10, 1) == 0)
            __sync_fetch_and_add(&D_17ac870[index].holds16, 1);
    } else {
        NameTableEntry017ac870 *entry =
            static_cast<NameTableEntry017ac870 *>(FUN_00d67350(sizeof(NameTableEntry017ac870)));
        if (literal) {
            entry->string0 = string;
        } else {
            char *copy = static_cast<char *>(FUN_00d67350(length + 1));
            entry->string0 = copy;
            strncpy(copy, string, length)[length] = 0;
        }
        entry->nextc = first;
        entry->hash8 = hash;
        entry->references10 = 1;
        entry->length14 = length;
        entry->holds16 = 1;
        entry->record18 = 0;
        index = entry - D_17ac870;
        __sync_fetch_and_add(&D_5989980, 1);
        first = index;
    }
    unlockBucket(bucket, first);
    return index;
}

/* A C string's name (tlg_game_name.h). The base holds no copy of its own: the
 * link takes it in line at each of its calls. That it was not in line in the
 * callers' own files is read from FUN_00c2edd0 and its twin FUN_00d87fd0,
 * whose loop is not split on `string &&` (0xc2ee9c). */
unsigned Name::intern(const char *string)
{
    return string && *string ? FUN_013baad0(string, FUN_013bad90(string), strlen(string), false)
                             : 0;
}
