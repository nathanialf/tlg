/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: Lua's l_strcmp: two strings ordered by strcoll, piece by
 * piece past each embedded '\0' while both have one left; -1 or 1 (0 only
 * for the same string) */
int FUN_00db7490(const HksString *a, const HksString *b) /* derived name */
{
    if (a == b)
        return 0;
    const char *l = a->data;
    const char *r = b->data;
    int order = strcoll(l, r);
    if (order == 0) {
        size_t j = 0;
        size_t i = 0;
        while (i < a->length() && j < b->length()) {
            i += strlen(l) + 1;
            j += strlen(r) + 1;
            l = a->data + i;
            r = b->data + j;
            if (i < a->length() && j < b->length()) {
                order = strcoll(l, r);
                if (order != 0)
                    break;
            }
        }
        if (order == 0) {
            if (i == j)
                return a->length() < b->length() ? -1 : 1;
            if (i > j)
                return 1;
            return i < j ? -1 : 0;
        }
    }
    return order > 0 ? 1 : -1;
}
