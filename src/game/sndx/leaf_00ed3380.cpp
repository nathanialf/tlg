/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a setting of a list read by FUN_00ec4540: linked at +0x0,
 * its key at +0x8, its value at +0x10 and how often it was read at +0x18 */
struct Setting00ed3380 {   /* derived name */
    Setting00ed3380 *next; /* +0x0 */
    const char *key;       /* +0x8 */
    const char *value;     /* +0x10 */
    int reads;             /* +0x18 */
};

struct Settings00ed3380 {   /* derived name */
    Setting00ed3380 *first; /* +0x0 */
};

/* derived name: whether two strings are the same */
static inline bool sameString(const char *a, const char *b) /* derived name */
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

/* derived name: the setting of the key, counted as read; null when there
 * is none */
static inline Setting00ed3380 *findSetting(Settings00ed3380 *settings,
                                           const char *key) /* derived name */
{
    if (!settings)
        return 0;
    for (Setting00ed3380 *setting = settings->first; setting; setting = setting->next) {
        if (sameString(setting->key, key)) {
            ++setting->reads;
            return setting;
        }
    }
    return 0;
}

// NONMATCHING: FUN_00ed3380 (the search equal, 35 of 87): the base copies the name with a loop (`cmp rdi, 6` after
// each store) in each of the two arms (found, default); the build has one copy, completely unrolled (7 iterations,
// -Rpass=loop-unroll). Lead: a copy form whose exit count the unroller cannot compute.
/* derived name: the value of a key (the default when the list has none)
 * copied as a name of at most seven characters */
void FUN_00ed3380(Settings00ed3380 *settings, const char *key, const char *fallback,
                  char *name) /* derived name */
{
    Setting00ed3380 *setting = findSetting(settings, key);
    const char *value = setting ? setting->value : fallback;
    if (name)
        name[7] = 0;
    unsigned long length = 0;
    while (value[length]) {
        name[length] = value[length];
        if (++length == 7)
            break;
    }
    if (length != 7)
        name[length] = 0;
}
