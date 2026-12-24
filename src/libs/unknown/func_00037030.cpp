/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_freelist.h"
#include "tlg_lib_unknown.h"

/* derived name: whether two properties hold the same sixteen words. */
static inline bool sameWords(const hknpMotionProperties &a, const hknpMotionProperties &b)
{
    const u32 *wordsA = reinterpret_cast<const u32 *>(&a);
    const u32 *wordsB = reinterpret_cast<const u32 *>(&b);
    for (int j = 0; j < 16; j++) {
        if (wordsA[j] != wordsB[j]) {
            return false;
        }
    }
    return true;
}

/* derived name: the entry equal to the properties, -1 when none is. */
static inline int findEntry(const hkArray<hknpMotionProperties> &elements,
                            const hknpMotionProperties &properties)
{
    for (int i = 0; i < elements.getSize(); i++) {
        if (sameWords(elements[i], properties)) {
            return i;
        }
    }
    return -1;
}

/* An entry added (0x37030): a shared one equal to an entry already there gives
 * that entry's id, any other a new entry, its id fired. derived name. */
hknpMotionPropertiesId
hknpMotionPropertiesLibrary::FUN_00037030(const hknpMotionProperties &properties)
{
    if (!properties.isExclusive) {
        const int index = findEntry(entries.elements, properties);
        if (index != -1) {
            hknpMotionPropertiesId id;
            id.value = u16(index);
            return id;
        }
    }
    const hknpMotionPropertiesId id = entries.allocate(properties);
    entryAddedSignal.fire(id);
    return id;
}
