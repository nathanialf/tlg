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
struct Buffer00d9e3b0 {      /* derived name */
    HksState00dd1740 *state; /* +0x0 */
    char *data;              /* +0x8 */
    size_t capacity;         /* +0x10 */
    size_t size;             /* +0x18 */
};

/* derived names: the code a message is reported with (0x400024 for the
 * line count's), 16 bytes on the frame (`sub rsp, 0x20` with the size's
 * word); the rest is not written here */
struct ReportCode00d9eb40 { /* derived name */

    explicit ReportCode00d9eb40(int code_) : code(code_) {}

    int code;
    int unknown4;   /* not written here */
    void *unknown8; /* not written here */
};

/* derived names: the reporter the script lexer holds at +0x88; slot 2
 * takes a message and its code */
class Reporter00d9eb40 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(const char *message, const ReportCode00d9eb40 &code); /* derived name */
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
    unsigned lineNumber; /* +0x58 */
    u8 unknown5c[0x2c];
    Reporter00d9eb40 *reporter; /* +0x88 */
};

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
        lex->reporter->slot2("lexical element too long", ReportCode00d9eb40(0));
}

#endif
