/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's priority table (from its values, Lua 5.1's): each
 * binary operator's left and right priority */
static const OperatorPriority00da2eb0 D_151f010[15] = {
#include "gen/D_151f010.inc"
};

/* derived name: Lua's getunopr */
static inline UnaryOperator00da2eb0 unaryOperator(int token)
{
    switch (token) {
    case 0x40000e:
        return OPR_NOT;
    case '-':
        return OPR_MINUS;
    case '#':
        return OPR_LEN;
    default:
        return OPR_NOUNOPR;
    }
}

/* derived name: Lua's getbinopr */
static inline BinaryOperator00da2eb0 binaryOperator(int token)
{
    switch (token) {
    case '+':
        return OPR_ADD;
    case '-':
        return OPR_SUB;
    case '*':
        return OPR_MUL;
    case '/':
        return OPR_DIV;
    case '%':
        return OPR_MOD;
    case '^':
        return OPR_POW;
    case 0x400019:
        return OPR_CONCAT;
    case 0x40001e:
        return OPR_NE;
    case 0x40001b:
        return OPR_EQ;
    case '<':
        return OPR_LT;
    case 0x40001d:
        return OPR_LE;
    case '>':
        return OPR_GT;
    case 0x40001c:
        return OPR_GE;
    case 0x400001:
        return OPR_AND;
    case 0x40000f:
        return OPR_OR;
    default:
        return OPR_NOBINOPR;
    }
}

/* derived name: Lua's simpleexp: a constant, varargs, a constructor, a
 * function, else a primary expression */
static inline void simpleExpression(Parser00d9f400 *parser)
{
    const Token00d9eb40 &token = parser->lex->currentToken();
    switch (token.token) {
    case 0x40001f:
        parser->code->numberConstant(token.number);
        break;
    case 0x400020:
    case 0x400021:
        parser->code->integerConstant(token.integer, token.token);
        break;
    case 0x400023:
        parser->code->stringConstant(token.string);
        break;
    case 0x40000d:
        parser->code->nilConstant();
        break;
    case 0x400013:
        parser->code->trueConstant();
        break;
    case 0x400007:
        parser->code->falseConstant();
        break;
    case 0x40001a:
        parser->code->varargs();
        break;
    case '{':
        FUN_00da2410(parser);
        return;
    case 0x400017:
        FUN_00da22b0(parser);
        return;
    case 0x400009:
        nextToken(parser->lex);
        FUN_00da1b80(parser, 0, parser->lex->lineNumber);
        return;
    default: {
        int call = 0;
        FUN_00da29b0(parser, &call);
        return;
    }
    }
    nextToken(parser->lex);
}

/* derived name: Lua's subexpr: a unary operator's operand or a simple
 * expression, then the binary operators that bind tighter than the limit;
 * returns the first operator that does not (15 none) */
// NONMATCHING: equal instruction for instruction with --module, but no row: the layout check refuses
// its jump tables (in the base three tables of this function overlap in .rodata: 0x1559ec0, 0x1559f04,
// 0x1559f30); a tools item (tools/layout_link.py), found at the landing of round 719D.
BinaryOperator00da2eb0 FUN_00da2eb0(Parser00d9f400 *parser, int limit) /* derived name */
{
    if (parser->depth >= 128)
        parser->reporter->error("chunk has too many syntax levels");
    ++parser->depth;
    parser->code->beginSubexpression();
    const UnaryOperator00da2eb0 unary = unaryOperator(parser->lex->currentToken().token);
    if (unary != OPR_NOUNOPR) {
        parser->code->beginUnary(unary);
        nextToken(parser->lex);
        FUN_00da2eb0(parser, 8);
        parser->code->endUnary(unary);
    } else {
        simpleExpression(parser);
    }
    BinaryOperator00da2eb0 op = binaryOperator(parser->lex->currentToken().token);
    while (op != OPR_NOBINOPR && D_151f010[op].left > limit) {
        nextToken(parser->lex);
        parser->code->infix(op);
        const BinaryOperator00da2eb0 next = FUN_00da2eb0(parser, D_151f010[op].right);
        parser->code->posfix(op);
        op = next;
    }
    parser->code->endSubexpression();
    --parser->depth;
    return op;
}
