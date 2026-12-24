/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The words for the new size; the bits gained, from the old size to the
 * new one, set to the value; then the bits of the last word past the size
 * set to it too. */
void hkBitField::FUN_00047b30(int startBit, int numBits, int fillValue) /* derived name */
{
    const int oldNumBits = storage.numBits;
    storage.numBits = numBits;
    storage.words.setSize((numBits + 31) >> 5);
    if (oldNumBits < numBits) {
        const u32 fill = u32(-fillValue);
        const u32 startMask = ~0u << (oldNumBits & 31);
        const u32 endMask = ~(~0u << (numBits & 31));
        u32 *words = storage.words.data;
        const int startWord = oldNumBits >> 5;
        const int endWord = numBits >> 5;
        if (startWord == endWord) {
            const u32 mask = startMask & endMask;
            if (mask) {
                words[startWord] = (words[startWord] & ~mask) | (fill & mask);
            }
        } else {
            words[startWord] = (words[startWord] & ~startMask) | (fill & startMask);
            if (endMask) {
                words[endWord] = (words[endWord] & ~endMask) | (fill & endMask);
            }
            u32 *middle = &words[startWord + 1];
            for (int n = endWord - startWord - 1; n > 0; n--) {
                *middle++ = fill;
            }
        }
    }
    if (numBits) {
        const int lastBit = storage.numBits - 1;
        const int numBitsInLastWord = storage.numBits - (lastBit & ~31);
        if (numBitsInLastWord < 32) {
            u32 &lastWord = storage.words.data[lastBit >> 5];
            // The mask is written in each arm: the base sets it up behind the word's address and
            // directly ahead of the test (0x47c4f, 0x47c54, 0x47c56), where 3.3 lifts what both
            // arms begin with after the registers are given. It is not lifted in the IR, so one
            // arm reads the word first; that it is the clearing one is inferred (its form is the
            // one of the words above).
            if (fillValue) {
                lastWord |= ~0u << numBitsInLastWord;
            } else {
                lastWord = lastWord & ~(~0u << numBitsInLastWord);
            }
        }
    }
}
