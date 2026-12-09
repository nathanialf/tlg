/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"
#include "tlg_hks_memory.h"
#include "tlg_hks_string.h"

/* vm-core.cpp's by its assertions, in a unit of its own: hashString is
 * inlined into each of its units' callers (tlg_hks_string.h) */
extern const char D_15bea8d[99];  /* the assertion's format */
extern const char D_15b8c8e[10];  /* "s != NULL" */
extern const char D_15b92fc[16];  /* "hksi_lua_concat" */
extern const char D_15b8c98[44];  /* the state parameter's message */
extern const char D_15b906b[102]; /* vm-core.cpp's name, as its assertions pass it */
extern const char D_15251ec[1];   /* "" */
extern const char D_14b4210[3];   /* "..", the concatenation's operator */
extern const char D_15c1086[6];   /* "%0.8g", a number's text */

/* derived names: sprintf with its buffer's size (leaf_00dd2820.cpp) and a
 * new collected object of a size and a kind (FUN_013bd0a0, its body not
 * written) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);
void *FUN_013bd0a0(lua_State *s, size_t size, unsigned type);

/* derived name: a value's string (Lua's tostring): a number (3) replaced
 * in its slot by the string of its text, a string (4) as it is; null for
 * any other value */
static inline HksString *toString(lua_State *s, HksObject *value)
{
    const int type = value->type & 0xf;
    if (type == 3) {
        char buffer[256];
        const int length = FUN_00d95b60(buffer, sizeof(buffer), D_15c1086,
                                        static_cast<double>(value->value.number));
        value->value.pointer =
            FUN_00dd06f0(&s->global->strings, s, 0, buffer, length, hashString(buffer, length));
        value->type = 4;
    } else if (type != 4) {
        return 0;
    }
    return static_cast<HksString *>(value->value.pointer);
}

/* hksi_lua_concat (the name from its assertion message), Lua's lua_concat:
 * the top n values joined into one string left in the first one's place;
 * a pair that is not two strings or numbers by the concatenation's
 * metamethod, else as many strings and numbers from the top as there are
 * copied into one new string, given back when the VM's table holds the
 * same text already; nothing for one value, the empty string pushed for
 * none; timed as an API call */
// NONMATCHING: 1586 bytes for 2611, 140 of 664 by an aligned diff single-unit (round 1479E, 3 compiles):
// the frame (0x188, the number's text 256 bytes), the calls and their arguments the base's. Left: the
// base inlines hashString at both its calls here (the number's text and the joined text); with two
// callers in the unit neither is inlined (opt -O2 -pass-remarks-missed=inline: "will not be inlined"),
// tlg_hks_string.h's one-caller rule does not cover a function that hashes twice. A probe with the
// number's hash a second copy of the function (one caller each, not kept) inlines both: 642
// instructions for 664, 165 aligned, the metamethod's block then laid out after the strings' (base:
// before them). Also the number's float-to-double conversion from memory (FUN_00db6b20's class), and
// FUN_00d95b60's size argument is set single-unit (the link drops it).
void FUN_00d94bc0(lua_State *s, int n)
{
    if (!(s != 0)) {
        printf(D_15bea8d, 0xf001a276, D_15b8c8e, D_15b92fc, D_15b8c98, D_15b906b, 1341);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    if (n >= 2) {
        do {
            if (s->top + 3 > s->last)
                FUN_00dbb2e0(&s->callInfos, s, 3);
            HksObject *top = s->top;
            if (!(unsigned((top[-2].type & 0xf) - 3) <= 1 &&
                  unsigned((top[-1].type & 0xf) - 3) <= 1)) {
                FUN_00dbc140(s, top - 2, top - 1, 9, D_14b4210, 0);
                hksi_lua_insert(s, -3);
                s->top -= 2;
                --n;
            } else {
                size_t total = 0;
                int i;
                for (i = 1; i <= n; ++i) {
                    const HksString *string = toString(s, s->top - i);
                    if (!string)
                        break;
                    total += string->length();
                }
                const int count = i - 1;
                HksObject *first = s->top - count;
                HksString *made = static_cast<HksString *>(FUN_013bd0a0(s, total + 0x1b, 0x1c));
                char *text = made->data;
                for (const HksObject *value = first; value < s->top; ++value) {
                    const HksString *string = static_cast<const HksString *>(value->value.pointer);
                    const size_t length = string->length();
                    memcpy(text, string->data, length);
                    text += length;
                }
                *text = 0;
                const u32 hash = hashString(made->data, total);
                made->lengthAndFlags = total;
                made->hash = hash;
                HksString *string =
                    FUN_00dd06f0(&s->global->strings, s, made, made->data, total, hash);
                if (string != made)
                    freeBlock(s, made, made->length() + 0x1b, 0x1c);
                s->top = first + 1;
                first->value.pointer = string;
                first->type = 4;
                n -= count - 1;
            }
        } while (n > 1);
    } else if (n == 0) {
        /* the empty string's hash is the seed (tlg_hks_string.h) */
        HksString *string = FUN_00dd06f0(&s->global->strings, s, 0, D_15251ec, 0, 0x6b6f7265);
        s->top->value.pointer = string;
        s->top->type = 4;
        ++s->top;
    }
}
