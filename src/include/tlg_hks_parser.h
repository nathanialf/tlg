/* src/include/tlg_hks_parser.h: Havok Script's parser as Lua 5.1's
 * lparser.c, which drives the code generator through the slots of its
 * interface (the vtable at 0x16bb0c0, Object016bb0c0 of tlg_game_scriptcode.h,
 * whose slots are the FUN_ rows of tlg_game_scriptcode.h) instead of
 * handing it expression records. Every name here is derived. */
#ifndef TLG_HKS_PARSER_H
#define TLG_HKS_PARSER_H

#include "tlg_game_scriptcode.h"
#include "tlg_hks_lex.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the parser's state: the reporter of its errors at +0x8
 * (slot 3), the lexer, the code generator and the depth of nested
 * expressions (Lua's nCcalls, at most 128) */
struct Parser00d9f400 { /* derived name */
    u8 unknown0[8];
    Lexer016bb0c0 *reporter; /* +0x8 */
    LexState00d9eb40 *lex;   /* +0x10 */
    Object016bb0c0 *code;    /* +0x18 */
    u32 depth;               /* +0x20 */
};

/* derived names: Lua's priority table, each binary operator's left and
 * right priority (D_151f010, defined in leaf_00da2eb0.cpp) */
struct OperatorPriority00da2eb0 { /* derived name */
    u8 left;
    u8 right;
};

/* derived names: Lua's UnOpr and BinOpr (lcode.h) */
enum UnaryOperator00da2eb0 { OPR_MINUS, OPR_NOT, OPR_LEN, OPR_NOUNOPR };

enum BinaryOperator00da2eb0 {
    OPR_ADD,
    OPR_SUB,
    OPR_MUL,
    OPR_DIV,
    OPR_MOD,
    OPR_POW,
    OPR_CONCAT,
    OPR_NE,
    OPR_EQ,
    OPR_LT,
    OPR_LE,
    OPR_GT,
    OPR_GE,
    OPR_AND,
    OPR_OR,
    OPR_NOBINOPR
};

/* derived names: the callees, not written */
BinaryOperator00da2eb0 FUN_00da2eb0(Parser00d9f400 *parser,
                                    int limit); /* derived name: Lua's subexpr */
void FUN_00d9f400(Parser00d9f400 *parser, int who, int what,
                  int where);                                  /* derived name: Lua's check_match */
void FUN_00da2060(Parser00d9f400 *parser);                     /* derived name: Lua's recfield */
void FUN_00da2410(Parser00d9f400 *parser);                     /* derived name: Lua's constructor */
void FUN_00da29b0(Parser00d9f400 *parser, int *call);          /* derived name: Lua's primaryexp */
int FUN_00da1a60(Parser00d9f400 *parser);                      /* derived name: Lua's explist1 */
void FUN_00da27b0(Parser00d9f400 *parser, int variables);      /* derived name: Lua's restassign */
void FUN_00da1b80(Parser00d9f400 *parser, int self, int line); /* derived name: Lua's body */
void FUN_00da2600(Parser00d9f400 *parser);                     /* derived name: Lua's funcargs */
void FUN_00d9f6f0(Parser00d9f400 *parser);                     /* derived name: Lua's chunk */
void FUN_00da0ee0(Parser00d9f400 *parser); /* derived name: Lua's test_then_block */
void FUN_00da1080(Parser00d9f400 *parser, ScriptString016bb0c0 *name, ScriptString016bb0c0 *type,
                  int line); /* derived name: Lua's fornum */
void FUN_00da14c0(Parser00d9f400 *parser, ScriptString016bb0c0 *name,
                  ScriptString016bb0c0 *type); /* derived name: Lua's forlist */
void FUN_00da22b0(
    Parser00d9f400 *parser); /* derived name: the expression of reserved word 0x400017 */

/* derived name: the reserved words' names from token 0x400001 ("and",
 * "break", "do", ...: Lua's luaX_tokens) */
extern const char *const D_16baf70[];

/* derived name: Lua's luaX_token2str into a buffer of 128 bytes, as
 * FUN_00db37f0 writes it: a control character "char(%u)", another
 * character itself, a reserved word its name (at most 128 bytes of it, the
 * last cleared) */
static inline void tokenToString(int token, char *text)
{
    if (token < 0x400001) {
        const char c = char(token);
        if (_Getpctype()[u8(c)] & 0x80)
            FUN_00d95b60(text, 128, "char(%u)", token);
        else
            FUN_00d95b60(text, 128, "%c", c);
    } else {
        const char *name = D_16baf70[token - 0x400001];
        const size_t size = strlen(name) + 1;
        memcpy(text, name, size > 128 ? 128 : size);
        text[127] = 0;
    }
}

/* derived name: Lua's error_expected */
static inline void errorExpected(Parser00d9f400 *parser, int token)
{
    char text[128];
    tokenToString(token, text);
    char message[128];
    FUN_00d95b60(message, sizeof(message), "%s expected", text);
    parser->reporter->error(message);
}

/* derived name: Lua's check */
static inline void check(Parser00d9f400 *parser, int token)
{
    if (parser->lex->currentToken().token != token)
        errorExpected(parser, token);
}

/* derived name: Lua's checknext */
static inline void checkNext(Parser00d9f400 *parser, int token)
{
    check(parser, token);
    nextToken(parser->lex);
}

/* derived name: Lua's testnext */
static inline bool testNext(Parser00d9f400 *parser, int token)
{
    if (parser->lex->currentToken().token == token) {
        nextToken(parser->lex);
        return true;
    }
    return false;
}

/* derived name: Lua's expr */
static inline void expression(Parser00d9f400 *parser)
{
    parser->code->beginExpression();
    FUN_00da2eb0(parser, 0);
    parser->code->endExpression();
}

/* derived name: Lua's exp1 */
static inline void exp1(Parser00d9f400 *parser)
{
    parser->code->beginExp1();
    expression(parser);
    parser->code->endExp1();
}

/* derived name: Lua's block: a chunk in a scope of the code generator */
static inline void block(Parser00d9f400 *parser)
{
    parser->code->enterBlock(0);
    FUN_00d9f6f0(parser);
    parser->code->leaveBlock();
}

/* derived name: Lua's cond */
static inline void condition(Parser00d9f400 *parser)
{
    parser->code->beginCondition();
    expression(parser);
    parser->code->endCondition();
}

/* derived name: Lua's forbody: "do", then the loop's block */
static inline void forBody(Parser00d9f400 *parser)
{
    parser->code->beginForBody();
    checkNext(parser, 0x400003);
    parser->code->prepareForBody();
    block(parser);
    parser->code->endForBody();
}

#endif
