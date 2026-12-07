/* Havok Script's lexer: its state, the buffer a token's characters are
 * saved in and the reporter of its errors (moved here from
 * leaf_00d9e3b0.cpp and leaf_00d9eb40.cpp, shared with leaf_00d9e4d0.cpp) */
#ifndef TLG_HKS_LEX_H
#define TLG_HKS_LEX_H
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_game_object013c8500.h"

/* derived names: a growable byte buffer of the script VM: its state at
 * +0x0, the bytes at +0x8, their capacity at +0x10 and the count at
 * +0x18 */
struct Buffer00d9e3b0 { /* derived name */
    lua_State *state;   /* +0x0 */
    char *data;         /* +0x8 */
    size_t capacity;    /* +0x10 */
    size_t size;        /* +0x18 */
};

/* derived names: a token of the lexer as Lua's Token: its code (a
 * character, or a reserved word from 0x400001, 0x400022 a name, 0x400023 a
 * string, 0x400024 the end of the input) and its value (a name's or a
 * string's text, a number), 16 bytes; FUN_00d9d470 returns one in rax:rdx
 * (the word after the code is padding: `mov [rbx+0x60], eax`). The lexer's
 * reporter takes one with a message (0x400024 for the line count's) */
struct HksString;

struct Token00d9eb40 { /* derived name */

    explicit Token00d9eb40(int token_) : token(token_) {}

    int token;

    union {
        float number;      /* +0x8 */
        HksString *string; /* +0x8 */
        u64 integer;       /* +0x8: an integer literal's (FUN_00da2eb0) */
    };
};

/* derived names: the reporter the script lexer holds at +0x88; slot 2
 * takes a message and its code */
class Reporter00d9eb40 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(const char *message, const Token00d9eb40 &token); /* derived name */
};

/* derived names: the script lexer's state as Lua's LexState and its input
 * stream read here (FUN_00d9d470 and FUN_00d9e620): the reader called with
 * its state and data for the next block when the bytes left run out, the
 * end of the input, the current and the previous character, the line
 * number and the reporter; the token's characters saved in the buffer at
 * +0x8 (FUN_00d9e4d0) */
struct LexState00d9eb40 { /* derived name */
    u8 unknown0[0x8];
    Buffer00d9e3b0 buffer; /* +0x8: the token's characters */
    lua_State *state;      /* +0x28 */
    const u8 *(*reader)(lua_State *state, void *data, size_t *size); /* +0x30 */
    void *data;                                                      /* +0x38 */
    size_t left;                                                     /* +0x40 */
    const u8 *next;                                                  /* +0x48 */
    int ended;                                                       /* +0x50 */
    u8 current;                                                      /* +0x54 */
    u8 previous;                                                     /* +0x55 */
    u8 unknown56[0x2];
    unsigned lineNumber;     /* +0x58 */
    unsigned lastLine;       /* +0x5c: the line of the token before */
    Token00d9eb40 token;     /* +0x60: the current token */
    Token00d9eb40 lookahead; /* +0x70: 0x400024 when none */
    u8 unknown80[0x8];
    Reporter00d9eb40 *reporter; /* +0x88 */
    /* +0x90, derived name: the decimal point a numeral's '.' is replaced
     * by before it is converted, the locale's tried when the conversion
     * fails (FUN_00d9ec30) */
    char decpoint;
    u8 unknown91[0x3];
    int utf8; /* +0x94: set when the input began with UTF-8's byte order mark (FUN_00df01c0) */

    /* derived name: the current token */
    const Token00d9eb40 &currentToken() const
    {
        return token;
    }
};

static_assert(offsetof(LexState00d9eb40, decpoint) == 0x90 &&
                  offsetof(LexState00d9eb40, utf8) == 0x94,
              "LexState00d9eb40::decpoint");

/* derived name: appends a character to the buffer (leaf_00d9e3b0.cpp) */
int FUN_00d9e3b0(Buffer00d9e3b0 *buffer, char c);
/* derived name: Lua's inclinenumber, `old` the character that ended the
 * line (leaf_00d9eb40.cpp) */
void FUN_00d9eb40(LexState00d9eb40 *lex, int old);
/* derived name: Lua's skip_sep, the bracket `s` already saved
 * (leaf_00d9e4d0.cpp) */
int FUN_00d9e4d0(LexState00d9eb40 *lex, int s);

/* derived name: the character at the stream's next position (0 past its
 * end), read as a char */
static inline char peek(const LexState00d9eb40 *lex)
{
    return lex->ended ? 0 : static_cast<char>(*lex->next);
}

/* derived name: Lua's next over the stream: one position on, a new block
 * read when the bytes left run out (none or an empty one ends the input),
 * the current character kept as the previous one */
static inline void advance(LexState00d9eb40 *lex)
{
    ++lex->next;
    if (--lex->left == 0) {
        size_t size;
        const u8 *block = lex->reader(lex->state, lex->data, &size);
        if (block && size) {
            lex->left = size;
            lex->next = block;
            lex->previous = lex->current;
            lex->current = *block;
        } else {
            lex->ended = 1;
            lex->left = 0;
            lex->previous = lex->current;
            lex->current = 0;
        }
    } else {
        lex->previous = lex->current;
        lex->current = *lex->next;
    }
}

/* derived name: Lua's save_and_next: the current character saved in the
 * token's buffer after the step ("lexical element too long" reported when
 * the buffer cannot grow) */
static inline void saveAndNext(LexState00d9eb40 *lex)
{
    const char c = lex->current;
    advance(lex);
    if (!FUN_00d9e3b0(&lex->buffer, c))
        lex->reporter->slot2("lexical element too long", Token00d9eb40(0));
}

/* derived name: Lua's llex, the next token read from the input (not
 * written) */
Token00d9eb40 FUN_00d9d470(LexState00d9eb40 *lex);

/* derived name: Lua's luaX_next: the token looked ahead taken when there
 * is one, else the next one read */
static inline void nextToken(LexState00d9eb40 *lex)
{
    lex->lastLine = lex->lineNumber;
    if (lex->lookahead.token != 0x400024) {
        lex->token = lex->lookahead;
        lex->lookahead = Token00d9eb40(0x400024);
    } else {
        lex->token = FUN_00d9d470(lex);
    }
}

/* derived name: Lua's luaX_lookahead */
static inline void lookAhead(LexState00d9eb40 *lex)
{
    lex->lookahead = FUN_00d9d470(lex);
}

#endif
