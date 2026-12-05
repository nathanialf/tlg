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

/* derived name: a value copied as a name of at most seven characters, the
 * last byte always cleared */
static inline void copyName(char *name, const char *value) /* derived name */
{
    if (name)
        name[7] = 0;
    unsigned long length = 0;
    for (; *value; ++value) {
        name[length] = *value;
        if (length++ == 6)
            break;
    }
    if (length != 7)
        name[length] = 0;
}

// NONMATCHING: FUN_00ed3380 (40 of 81, 262 bytes against 245): the loops stay rolled as in the base (the
// pointer step makes the latch a separate block, LoopRotate rotates and the latch is the NUL test, so the unroller
// has no trip count) and the copy is made in both arms; left: LSR keeps the count after the step (`cmp rdx, 7`,
// the store at -1) where the base keeps the index before it (`cmp rdi, 6` in the loop and after it, the end
// address from `lea rdx, [rdi+1]`).
/* derived name: the value of a key (the default when the list has none)
 * copied as a name of at most seven characters */
void FUN_00ed3380(Settings00ed3380 *settings, const char *key, const char *fallback,
                  char *name) /* derived name */
{
    if (Setting00ed3380 *setting = findSetting(settings, key))
        copyName(name, setting->value);
    else
        copyName(name, fallback);
}
