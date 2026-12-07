/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The row a request of a small size (up to MAX_SMALL_ROW_SIZE) is served
 * from, rows 1 to 11 (the constructor's small table, 0x144e0 to 0x14555).
 * derived name. */
static inline int smallRow(int size)
{
    if (size <= 32) {
        return 1;
    }
    if (size <= 48) {
        return 2;
    }
    if (size <= 64) {
        return 3;
    }
    if (size <= 96) {
        return 4;
    }
    if (size <= 128) {
        return 5;
    }
    if (size <= 160) {
        return 6;
    }
    if (size <= 192) {
        return 7;
    }
    if (size <= 256) {
        return 8;
    }
    if (size <= 320) {
        return 9;
    }
    if (size <= 512) {
        return 10;
    }
    return 11;
}

/* The row of a larger size (up to MAX_ROW_SIZE), rows 12 to 15 (the large
 * table, 0x1457b to 0x145e9). derived name. */
static inline int largeRow(int size)
{
    if (size <= 1024) {
        return 12;
    }
    if (size <= 2048) {
        return 13;
    }
    if (size <= 4096) {
        return 14;
    }
    return 15;
}

ThreadMemory::ThreadMemory()
{
    for (int i = 0; i < 16; i++) {
        freeLists[i].head = HK_NULL;
        freeLists[i].numElem = 0;
    }
    for (int i = 0; i <= MAX_SMALL_ROW_SIZE >> 5; i++) {
        const int size = i << 5;
        const int row = smallRow(size);
        smallSizeToRow[i] = s8(row);
        rowToSize[row] = size;
    }
    for (int i = 0; i < MAX_ROW_SIZE >> 10; i++) {
        const int size = (i + 1) << 10;
        const int row = largeRow(size);
        largeSizeToRow[i] = row;
        rowToSize[row] = size;
    }
    memory = HK_NULL;
}
