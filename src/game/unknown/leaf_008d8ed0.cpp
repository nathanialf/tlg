/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_libc.h"

extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived name: the objects of `list` filtered by one group's words (its
 * body is not written) */
void FUN_008db620(int count, char **words, Object016b02e0::List *list);

/* derived name: the spaces at both ends of a piece of a string cut off in
 * place (the same trim as FUN_008d6be0's and FUN_00a45980's) */
static inline void trimSpaces(char *text)
{
    int end = strlen(text);
    while (end > 0 && text[end - 1] == ' ')
        --end;
    text[end] = 0;
    int start = 0;
    while (text[start] == ' ')
        ++start;
    if (start != 0) {
        const size_t length = strlen(text + start);
        memmove(text, text + start, length);
        text[length] = 0;
    }
}

/* derived names: a record path ("F:<name> | EXT_REC:RigidBodyExt") read
 * into a list: the path cut at its '|'s (14 groups at most), each group cut
 * at its ':'s into words, the pieces trimmed; each group's words handed to
 * FUN_008db620 in turn, stopping when a group leaves the list empty, and the
 * list emptied when it holds more than one object before a group */
// NONMATCHING: 572 bytes for 564 single-unit (round 1342C, 3 compiles): every instruction but the list's
// live range is the base's: the base reloads the list into rbx at the second loop's entry and after each
// group's words (0x8d8fa6, 0x8d90a0) and reads its count through rbx; here each use reloads it from its
// slot. Next: what keeps the pointer's split (the count read twice per group: before the call and at the
// latch) in one value in the base
void FUN_008d8ed0(char *path, Object016b02e0::List *list) /* derived name */
{
    char *groups[16];
    char *words[8];
    int count = 0;
    char *next = path;
    for (; count < 14; ++count) {
        char *group = strtok(next, "|");
        groups[count] = group;
        if (!group)
            break;
        trimSpaces(group);
        next = 0;
    }
    if (count <= 0)
        return;
    int i = 0;
    do {
        if (list->size() >= 2) {
            list->clear(0);
            return;
        }
        int n = 0;
        char *word = strtok(groups[i], ":");
        words[0] = word;
        while (word) {
            trimSpaces(word);
            groups[i] = 0;
            word = strtok(groups[i], ":");
            words[++n] = word;
        }
        FUN_008db620(n, words, list);
        ++i;
    } while (i < count && list->size() != 0);
}
