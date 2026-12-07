/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <functional>

#include "tlg_libc.h"

#include "tlg_game_object016c7d80.h"

namespace std
{
[[noreturn]] void _Xlength_error(const char *message); /* the import _ZSt14_Xlength_errorPKc */
}

/* the library's copy of a range of block pointers: moved by memmove, the
 * count taken as the pointers' difference, the end of the copy returned */
static inline int **copyBlocks(int **first, int **last, int **dest) /* derived name */
{
    long count = last - first;
    memmove(dest, first, count * sizeof(int *));
    return dest + count;
}

/* the library's fill of new block pointers with null */
static inline void clearBlocks(int **dest, u64 count) /* derived name */
{
    for (; 0 < count; --count, ++dest)
        *dest = 0;
}

/* derived names: the queue's map grown for one more block (the library's
 * deque growth with its count folded to 1, called by push_back alone): the
 * new size doubled from the old one (or 1) until it holds one more block and
 * at least eight, "deque<T> too long" past the largest; the new map
 * allocated (_Xbad_alloc past the largest count or on null), the blocks
 * from the first one's slot to the end copied to the same slot, the blocks
 * before it after them or wrapped to the front, the rest cleared; the old
 * map given back and the size raised. */
void Deque016c7d80::FUN_00923b80()
{
    u64 newSize = 0 < mapSize ? mapSize : 1;
    while (newSize - mapSize < 1 || newSize < 8) {
        if (0x0fffffffffffffffULL - newSize < newSize)
            std::_Xlength_error("deque<T> too long");
        newSize *= 2;
    }
    u64 added = newSize - mapSize;

    u64 first = offset / 4;
    u64 total = mapSize + added;
    int **newMap = 0;
    if (total != 0) {
        if (~0ULL / sizeof(int *) < total ||
            (newMap = static_cast<int **>(operator new(total * sizeof(int *)))) == 0)
            std::_Xbad_alloc();
    }
    int **cursor = newMap + first;

    cursor = copyBlocks(map + first, map + mapSize, cursor);
    if (first <= added) {
        cursor = copyBlocks(map, map + first, cursor);
        clearBlocks(cursor, added - first);
        clearBlocks(newMap, first);
    } else {
        copyBlocks(map, map + added, cursor);
        cursor = copyBlocks(map + added, map + first, newMap);
        clearBlocks(cursor, added);
    }

    if (map)
        operator delete(map);
    map = newMap;
    mapSize += added;
}
