/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_arena.h"
#include "tlg_types.h"

/* derived names: a setting of the list FUN_00ed3380 reads (leaf_00ed3380.cpp):
 * linked at +0x0, its key at +0x8, its value at +0x10 and how often it was
 * read at +0x18 */
struct Setting00ed3380 {   /* derived name */
    Setting00ed3380 *next; /* +0x0 */
    const char *key;       /* +0x8 */
    const char *value;     /* +0x10 */
    int reads;             /* +0x18 */
};

struct Settings00ed3380 {   /* derived name */
    Setting00ed3380 *first; /* +0x0 */
};

extern const char D_151f5e0[]; /* the runtime's default settings, "key = value" pairs */

const char *FUN_00ed47f0(const char *text, char *token, size_t size,
                         size_t *length); /* derived name: leaf_00ed47f0.cpp */

static const int kErrorSyntax = -8; /* derived name */

/* derived name: `bytes` of the arena at `align` as they are: null while it
 * only measures (sndxArenaTake without the zeroing) */
static inline void *takeBytes(SndxArena *arena, u64 bytes, u64 align) /* derived name */
{
    u64 at = 0;
    if (arena) {
        if (arena->cursor) {
            at = (arena->cursor + align - 1) & ~(align - 1);
            arena->cursor = at + bytes;
        }
        arena->size = ((arena->size + align - 1) & ~(align - 1)) + bytes;
        if (arena->alignment < align)
            arena->alignment = align;
    }
    return reinterpret_cast<void *>(at);
}

/* derived name: at most size - 1 characters of `from`, the copy ended by a
 * terminator (the last byte one in any case) */
static inline void copyString(char *to, const char *from, size_t size) /* derived name */
{
    if (size)
        to[size - 1] = 0;
    size_t n = size - 1;
    while (n && *from) {
        *to++ = *from++;
        --n;
    }
    if (n)
        *to = 0;
}

/* derived name: a copy of the text in the arena; null without one */
static inline char *arenaString(SndxArena *arena, const char *text) /* derived name */
{
    if (!arena)
        return 0;
    size_t length = 0;
    while (text[length])
        ++length;
    char *copy = static_cast<char *>(takeBytes(arena, length + 1, 1));
    if (copy)
        copyString(copy, text, length + 1);
    return copy;
}

/* derived name: the runtime's default settings read into the arena: a list
 * of key and value pairs, each pair put first; -8 for a key without an `=`
 * after it, else 0 with the list stored through `settings` when given */
// NONMATCHING: 792 bytes for 870 (3 compiles; the takes' alignment 8 for the list and its pairs, 1 for the
// strings, from the base's `cmp [align], 0; mov [align], 1`). The base keeps the arena's cursor and
// alignment addresses as values made on both paths of the list's take (`lea r14, [r12+8]` and `lea rax,
// [r12+0x18]` also where the arena is null, the second spilled to rbp-0x40): a GVN PRE of the loop's field
// addresses that this build does not make (it addresses [r13+8] in each take and keeps &length in r14
// instead). The base's strings: the length loop guarded by the first character (`mov al, [rbx]; test al,
// al`), the copy a pointer walk with a count from 1 - length; here one index serves both. Next: the CFG
// of the list's take (the null arena joining the null list) that gives the PRE its one missing predecessor
int FUN_00ed43a0(SndxArena *arena, Settings00ed3380 **settings) /* derived name */
{
    Settings00ed3380 *list =
        static_cast<Settings00ed3380 *>(takeBytes(arena, sizeof(Settings00ed3380), 8));
    if (list)
        list->first = 0;
    const char *text = D_151f5e0;
    do {
        size_t length;
        FUN_00ed47f0(text, 0, 0, &length);
        char *token = static_cast<char *>(alloca(length));
        text = FUN_00ed47f0(text, token, length, 0);
        const char *key = arenaString(arena, token);
        if (*text != '=')
            return kErrorSyntax;
        ++text;
        FUN_00ed47f0(text, 0, 0, &length);
        token = static_cast<char *>(alloca(length));
        text = FUN_00ed47f0(text, token, length, 0);
        if (arena) {
            const char *value = arenaString(arena, token);
            Setting00ed3380 *setting =
                static_cast<Setting00ed3380 *>(takeBytes(arena, sizeof(Setting00ed3380), 8));
            if (setting) {
                setting->key = key;
                setting->value = value;
                setting->reads = 0;
                setting->next = list->first;
                list->first = setting;
            }
        }
    } while (*text);
    if (settings)
        *settings = list;
    return 0;
}
