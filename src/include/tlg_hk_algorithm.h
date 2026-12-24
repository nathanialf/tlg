/* Havok's sorting helpers (hkAlgorithm, derived names: no string names them;
 * the shape is the public SDK's quick sort). The executable holds the
 * recursive sort once per element type (0x1770 for pointers, 0x15b600 for
 * 32-bit words), each comparing with the default less-than. */
#ifndef TLG_HK_ALGORITHM_H
#define TLG_HK_ALGORITHM_H

namespace hkAlgorithm /* derived name */
{

/* The default order: a before b when a < b. derived name. */
template <typename T> struct less {
    bool operator()(const T &a, const T &b) const
    {
        return a < b;
    }
};

/* The temporary built, then assigned: a record whose constructor sets a
 * field keeps that field apart from the rest of the copy (the record sort
 * 0x62130, whose exchange is written the same way, moves its first twelve
 * bytes through the stack and the count through a register); the same for
 * every type with a trivial constructor. The temporary on a 16-byte
 * boundary, as the pivot (the locked elements' sort, 0x24c00, keeps its
 * 7-byte one at rbp-0x40 under the guard at -0x30, the pivot at -0x50).
 * derived name. */
template <typename T> inline void swap(T &x, T &y)
{
    T t __attribute__((aligned(16)));
    t = x;
    x = y;
    y = t;
}

/* The elements from d to h sorted in place: the middle one the pivot, the
 * lower part sorted by a recursive call and the upper by going round again.
 * The bytes test the scans' meeting as j against i and store the element at
 * j first (both instantiations hold `cmp j, i; jl` and the store to [j]
 * before the store to [i]); the two are told apart as j against i too, which
 * orders LSR's two counters of the second scan as the base has them (0x72980).
 * The exchange is written in the loop, as in the overload below: the sort of
 * the collide task's cells (0x15e0c0) takes the temporary's weight from the
 * scan's own load (0x15e150) and its two cells as a word (0x15e185), where an
 * exchange in a function of its own reads the eight bytes at once. Its
 * temporary stands beside the pivot: with it in the loop the sorts of bytes
 * (0x402f0, 0x18f360) step their two indices in the other order. derived
 * name. */
template <typename T, typename L> void quickSortRecursive(T *pArr, int d, int h, L cmpLess)
{
    /* The pivot on a 16-byte boundary, as Havok aligns it: the vertex
     * format's 8-byte elements (0x26f20) keep it at rbp-0x40 under the guard
     * at -0x30, the eight bytes between unused. */
    T str __attribute__((aligned(16)));
    T t __attribute__((aligned(16)));
    int i, j;

begin:
    i = d;
    j = h;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[i], str)) {
            i++;
        }
        while (cmpLess(str, pArr[j])) {
            j--;
        }
        if (j >= i) {
            if (j != i) {
                t = pArr[j];
                pArr[j] = pArr[i];
                pArr[i] = t;
            }
            i++;
            j--;
        }
    } while (i <= j);

    if (d < j) {
        quickSortRecursive(pArr, d, j, cmpLess);
    }
    if (i < h) {
        d = i;
        goto begin;
    }
}

/* The same sort through an order function (Havok's overload for a
 * comparison function): the exchange written in the loop, its temporary a
 * local of the sort declared after the pivot, so the pivot, passed to the
 * function, takes the stack protector's first address-taken slot under the
 * guard (the skinned mesh's parts, 0xad970: the pivot at rbp-0x60 under the
 * guard at -0x30, the temporary's counts below it; through hkAlgorithm::swap
 * the inlined temporary comes first). The executable's four sorts through a
 * function (0x24c00, 0x26f20, 0x62130, 0xad970) are each this one. derived
 * name. */
template <typename T>
void quickSortRecursive(T *pArr, int d, int h, bool (*cmpLess)(const T &, const T &))
{
    int i, j;
    T str __attribute__((aligned(16)));

begin:
    i = d;
    j = h;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[i], str)) {
            i++;
        }
        while (cmpLess(str, pArr[j])) {
            j--;
        }
        if (j >= i) {
            if (j != i) {
                T t __attribute__((aligned(16)));
                t = pArr[j];
                pArr[j] = pArr[i];
                pArr[i] = t;
            }
            i++;
            j--;
        }
    } while (i <= j);

    if (d < j) {
        quickSortRecursive(pArr, d, j, cmpLess);
    }
    if (i < h) {
        d = i;
        goto begin;
    }
}

/* The numElem elements sorted, when there are two at least (the clean
 * step 0x657b0 tests `cmp size, 2; jl` before the call, its sort block
 * next). derived name. */
template <typename T, typename L> inline void quickSort(T *pArr, int numElem, L cmpLess)
{
    if (numElem > 1) {
        quickSortRecursive(pArr, 0, numElem - 1, cmpLess);
    }
}

/* The numElem elements sorted without recursion (derived name, after
 * Havok's explicitStackQuickSort): ranges kept on two stacks of 64
 * bounds, the larger part of each split pushed and the smaller one sorted
 * next; the middle element the pivot (inline in the shape's key query
 * 0x172f60; out of line for the gathered constraints' entries, 0xc4990).
 * The pivot is assigned, as quickSortRecursive's is: an element whose
 * member has its own assignment (the constraint id) is then copied field
 * by field and the pivot's unused key is never loaded; the meeting tested
 * as j against i, then i against j for the exchange (`cmp j, i; jb` then
 * `cmp i, j; je`, 0xc4990). */
template <typename T, typename L>
inline void explicitStackQuickSort(T *pArr, int numElem, L cmpLess)
{
    if (numElem <= 1) {
        return;
    }
    T *lowerStack[64];
    T *upperStack[64];
    lowerStack[0] = pArr;
    upperStack[0] = pArr + (numElem - 1);
    int stackIndex = 0;
    do {
        T *low = lowerStack[stackIndex];
        T *high = upperStack[stackIndex];
        for (;;) {
            T *i = low;
            T *j = high;
            T pivot;
            pivot = low[(high - low) >> 1];
            do {
                while (cmpLess(*i, pivot)) {
                    i++;
                }
                while (cmpLess(pivot, *j)) {
                    j--;
                }
                if (j >= i) {
                    if (i != j) {
                        swap(*j, *i);
                    }
                    i++;
                    j--;
                }
            } while (i <= j);
            if (low < j) {
                if (i < high) {
                    if (high - i > j - low) {
                        lowerStack[stackIndex] = i;
                        upperStack[stackIndex] = high;
                        stackIndex++;
                        high = j;
                    } else {
                        lowerStack[stackIndex] = low;
                        upperStack[stackIndex] = j;
                        stackIndex++;
                        low = i;
                    }
                } else {
                    high = j;
                }
            } else if (i < high) {
                low = i;
            } else {
                break;
            }
        }
    } while (--stackIndex >= 0);
}

} // namespace hkAlgorithm

#endif
