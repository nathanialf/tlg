/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_parser.h"

/* derived names: what the protected call hands FUN_00df01c0: the parser
 * and the code generator it drives */
struct Compile00df01c0 {    /* derived name */
    Parser00d9f400 *parser; /* +0x0 */
    Object016bb0c0 *code;   /* +0x8 */
};

HksClosure *FUN_00dbc360(lua_State *s, HksProto *proto, void *environment); /* derived name */

/* derived names: the first token when the input begins with a byte order
 * mark: UTF-8's, else one of the encodings the lexer refuses, else an
 * invalid start */
enum Encoding00df01c0 { /* derived names */
                        ENCODING_INVALID =
                            0x400025, /* a mark's first byte, not followed by the rest */
                        ENCODING_UTF8 = 0x400026,    /* EF BB BF */
                        ENCODING_UTF16LE = 0x400027, /* FF FE */
                        ENCODING_UTF16BE = 0x400028, /* FE FF */
                        ENCODING_UTF32 = 0x400029,   /* FE FF 00 00 */
                        ENCODING_UTF32BE = 0x40002a  /* 00 00 FE FF */
};

/* derived name: the current character taken and the stream moved on (Lua's
 * `c = ls->current; next(ls)`) */
static inline char readChar(LexState00d9eb40 *lex)
{
    const char c = lex->current;
    advance(lex);
    return c;
}

/* derived name: the byte order mark at the input's start read */
static inline int readEncoding(LexState00d9eb40 *lex)
{
    switch (readChar(lex)) {
    case '\xEF':
        if (readChar(lex) == '\xBB' && readChar(lex) == '\xBF')
            return ENCODING_UTF8;
        break;
    case '\xFF':
        if (readChar(lex) == '\xFE')
            return ENCODING_UTF16LE;
        break;
    case '\xFE':
        if (readChar(lex) == '\xFF') {
            if (*lex->next != 0)
                return ENCODING_UTF16BE;
            advance(lex);
            if (*lex->next == 0)
                return ENCODING_UTF32;
        }
        break;
    case 0:
        if (readChar(lex) == 0 && readChar(lex) == '\xFE' && readChar(lex) == '\xFF')
            return ENCODING_UTF32BE;
        break;
    }
    return ENCODING_INVALID;
}

/* derived name: the lexer's read of the input's first token (where Lua's
 * luaY_parser calls luaX_next): the end of the input, a byte order mark's
 * token when the character the lookahead (peek) shows is one of a mark's
 * first bytes, else the token the lexer reads */
static inline void readFirstToken(LexState00d9eb40 *lex)
{
    lex->buffer.size = 0;
    if (lex->ended) {
        lex->token = Token00d9eb40(0x400024);
        return;
    }
    switch (peek(lex)) {
    case '\xEF':
    case '\xFE':
    case '\xFF':
    case 0:
        lex->token.token = readEncoding(lex);
        break;
    default:
        lex->token = FUN_00d9d470(lex);
        break;
    }
}

/* derived names: the protected part of a load from text (Lua's f_parser
 * with luaY_parser inlined): the first token read, a byte order mark
 * recognised (UTF-8's skipped, any other refused), the main chunk parsed
 * up to the end of the input, its function made a closure over the
 * globals' table and pushed */
// NONMATCHING: 476/478 in a mini with leaf_00db37f0.cpp (the token names, so "<eof>" folds) and
// leaf_00dd2820.cpp (the size argument dropped, as the matched parser rows), 1936 bytes as the base; 397/491
// single-unit (round 1394E, 4 compiles). One branch: after FF, the base tests the second byte with `je`
// to the token's store and `jmp` to the invalid start, here `jne`/`jmp` (the other way round, as the
// base's own EF and 00 cases are); the cases' order (FF before or after FE) does not move it, nor the
// test's sense (round 1399E: `!= 0xFE` then break gives the same bytes: InstCombine turns a branch on
// icmp ne into icmp eq with the successors swapped, InstructionCombining.cpp:2089-2100). Next:
// which block follows the FF case's compare in the IR order at instruction selection (SelectionDAGBuilder
// inverts a branch whose true successor is the next block).
// Refuted (round 3006F, two links): the FF case returning ENCODING_INVALID itself in place of its
// break: 1938 bytes, 195 of 478 instructions
void FUN_00df01c0(lua_State *s, Compile00df01c0 *compile) /* derived name */
{
    Parser00d9f400 *parser = compile->parser;
    readFirstToken(parser->lex);

    switch (parser->lex->token.token) {
    case ENCODING_UTF8:
        parser->lex->utf8 = 1;
        nextToken(parser->lex);
        break;
    case ENCODING_INVALID:
    case ENCODING_UTF16LE:
    case ENCODING_UTF16BE:
    case ENCODING_UTF32:
    case ENCODING_UTF32BE:
        parser->reporter->error(
            "Invalid or unsupported file encoding. Only ASCII and UTF-8 are supported");
        break;
    }

    parser->code->slot2();
    FUN_00d9f6f0(parser);
    parser->code->slot3();
    checkNext(parser, 0x400024);

    HksClosure *closure = FUN_00dbc360(s, compile->code->slot147(), s->globalTable.value.pointer);
    HksObject *top = s->top;
    top->type = 9;
    top->value.pointer = closure;
    s->top = top + 1;
}
