/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_arith.h"
#include "tlg_hks_lex.h"
#include "tlg_libc.h"
#include "tlg_types.h"

extern "C" {
/* The C library's locale record: the decimal point's text at +0x48 (the
 * NID of localeconv verified, tools/nid_names.py); the fields before it
 * not read here */
struct lconv {
    u8 unknown0[0x48];
    char *decimal_point; /* +0x48 */
};

struct lconv *localeconv(void);
/* the NID verified as "strtoumax" (tools/nid_names.py) */
u64 strtoumax(const char *s, char **end, int base);
}

/* the C library's isalnum as the units inline it: the class table's entry
 * tested against the digit, letter and extra letter classes (0xd9ef28:
 * `call _Getpctype; movzx ecx, word [rax+rbx*2]; test cx, 0x232`) */
inline int isalnum(int c)
{
    return _Getpctype()[c] & 0x232;
}

extern const char D_15ba339[22]; /* "malformed int literal" */
extern const char D_15ba34f[44]; /* "60-bit literal must have lowest 4 bits zero" */
extern const char D_15ba328[17]; /* "malformed number" */

/* derived name: Lua's buffreplace over the token's buffer, from the
 * start */
static inline void replace(Buffer00d9e3b0 *buffer, char from, char to)
{
    for (size_t i = 0; i < buffer->size; ++i)
        if (buffer->data[i] == from)
            buffer->data[i] = to;
}

/* derived name: Lua's read_numeral: the numeral's characters saved after
 * `c` (digits and points, an exponent with its sign, then letters, digits
 * and underscores), the points made the lexer's decimal point; an integer
 * literal ("0x" hex digits and the suffix "hi" or "hl", the latter's lowest
 * four bits zero) read as one, anything else converted as a number, the
 * locale's decimal point tried when that fails */
// NONMATCHING: 1638 bytes for 1745 (round 1459E, 2 compiles). Left: (1) the token's value: the base keeps
// the low four bytes as a float phi and the high ones as value & ~0xffffffff (0 on the number paths), so the
// returned union reaches the merge as float plus high half (0xd9f1a5, 0xd9f254); here an i64; (2) the
// alnum loop's save is tail-merged with the sign's (the base keeps its own copy, &token in r13); (3) the
// exits on `ended` go through one reloaded test instead of straight to the final save (0xd9ec65); (4) the
// 'e' test's OR is 8-bit in the base (or cl, 0x20; movzx).
Token00d9eb40 FUN_00d9ec30(LexState00d9eb40 *lex, char c)
{
    FUN_00d9e3b0(&lex->buffer, c);
    while (!lex->ended && (*lex->next == '.' || static_cast<unsigned>(*lex->next - '0') < 10))
        saveAndNext(lex);
    if (!lex->ended && (*lex->next | 0x20) == 'e') {
        saveAndNext(lex);
        if (!lex->ended && (*lex->next == '-' || *lex->next == '+'))
            saveAndNext(lex);
    }
    while (!lex->ended && (isalnum(*lex->next) || *lex->next == '_'))
        saveAndNext(lex);
    FUN_00d9e3b0(&lex->buffer, 0);
    replace(&lex->buffer, '.', lex->decpoint);

    Token00d9eb40 result(0x40001f);
    const size_t size = lex->buffer.size;
    const char *data = lex->buffer.data;
    int token = 0;
    /* the test of the 'x' is the base's (0xd9f07a: the comparison's result
     * indexes the table) */
    if (size >= 6 && data[0] == '0' && !tolower(data[1] != 'x') && tolower(data[size - 3]) == 'h') {
        if (tolower(data[size - 2]) == 'i')
            token = 0x400020;
        else if (tolower(data[size - 2]) == 'l')
            token = 0x400021;
    }
    if (token) {
        const char *digits = lex->buffer.data + 2;
        char *end;
        const u64 value = strtoumax(digits, &end, 16);
        if (end == digits || end != digits + (lex->buffer.size - 5)) {
            --lex->buffer.size;
            lex->reporter->slot2(D_15ba339, Token00d9eb40(token));
        }
        if (token == 0x400021 && (value & 0xf)) {
            --lex->buffer.size;
            lex->reporter->slot2(D_15ba34f, Token00d9eb40(token));
        }
        result.token = token;
        result.integer = value;
        return result;
    }

    float number;
    if (!FUN_00d9f310(lex->buffer.data, lex->buffer.size - 1, &number)) {
        struct lconv *locale = localeconv();
        const char old = lex->decpoint;
        lex->decpoint = locale ? locale->decimal_point[0] : '.';
        replace(&lex->buffer, old, lex->decpoint);
        if (!FUN_00d9f310(lex->buffer.data, lex->buffer.size - 1, &number)) {
            replace(&lex->buffer, lex->decpoint, '.');
            --lex->buffer.size;
            lex->reporter->slot2(D_15ba328, Token00d9eb40(0x40001f));
            result.token = 0x400024;
            return result;
        }
    }
    result.number = number;
    return result;
}
