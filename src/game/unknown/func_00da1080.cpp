/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* The parser's for loops, one unit: the base inlines every check and
 * checknext of both at its constant token, which a unit gives only where
 * check has callers of its own besides checknext (with check used once, it
 * is inlined into checknext, whose cost at a character token is then 325
 * against its threshold of 325, and checknext stays a call: the inliner's
 * remarks on fornum alone).
 *
 * The parser's other functions (check_match, test_then_block, explist1,
 * recfield, the hmake expression, constructor, funcargs, restassign,
 * primaryexp) joined it in the base's address order (Lua 5.1's lparser.c
 * order): every row among them stays equal in the whole module (round
 * 740D). subexpr (FUN_00da2eb0, leaf_00da2eb0.cpp) stays out: with it here
 * subexpr, primaryexp, funcargs, explist1 and expr form one call-graph SCC
 * without chunk (FUN_00d9f6f0, not written), and funcargs then inlines
 * explist1 (653 bytes against the base's 430, which calls FUN_00da1a60);
 * it joins with chunk. */

/* derived name: Lua's check_match: the token closing what `who` opened on
 * the line `where` read, else an error naming both when they are on
 * different lines */
// NONMATCHING: the stack guard's GOT address: the base keeps the entry's load live (rdx, copied
// to r14 around the read of the next token and on the "expected" path, reloaded only after the
// long message, with `where` in r14d there and self in r15); the build reloads it once at the
// check (self r14, where r15d). MachineCSE merges the loads in both (dump of the build); the
// difference is the allocator's split
void FUN_00d9f400(Parser00d9f400 *parser, int who, int what, int where) /* derived name */
{
    if (!testNext(parser, what)) {
        if (where == static_cast<int>(parser->lex->lineNumber)) {
            errorExpected(parser, what);
        } else {
            char whoText[128];
            tokenToString(who, whoText);
            char whatText[128];
            tokenToString(what, whatText);
            char message[256];
            FUN_00d95b60(message, sizeof(message), "%s expected (to close %s at line %i)", whatText,
                         whoText, where);
            parser->reporter->error(message);
        }
    }
}

/* derived name: Lua's test_then_block: `if` or `elseif` skipped, the
 * condition, `then` and the block, each step announced to the code
 * generator */
void FUN_00da0ee0(Parser00d9f400 *parser) /* derived name */
{
    parser->code->beginTestThen();
    nextToken(parser->lex);
    parser->code->beginCondition();
    expression(parser);
    parser->code->endCondition();
    checkNext(parser, 0x400012);
    parser->code->beginThen();
    parser->code->enterBlock(0);
    FUN_00d9f6f0(parser);
    parser->code->leaveBlock();
    parser->code->endTestThen();
}

/* derived name: Lua's fornum: the loop variable (with its type when one was
 * given), "=", the start and the limit, a step when a comma follows (the
 * default one otherwise), then the body */
void FUN_00da1080(Parser00d9f400 *parser, ScriptString016bb0c0 *name, ScriptString016bb0c0 *type,
                  int line) /* derived name */
{
    parser->code->beginNumericFor(line);
    if (type)
        parser->code->typedForVariable(name, type);
    else
        parser->code->forVariable(name);
    checkNext(parser, '=');
    parser->code->beginForStart();
    exp1(parser);
    parser->code->endForStart();
    checkNext(parser, ',');
    parser->code->beginForLimit();
    exp1(parser);
    parser->code->endForLimit();
    if (testNext(parser, ',')) {
        parser->code->beginForStep();
        exp1(parser);
        parser->code->endForStep();
    } else {
        parser->code->defaultForStep();
    }
    forBody(parser);
    parser->code->endNumericFor();
}

/* derived name: Lua's forlist: the first variable (its type given by the
 * caller), the others after commas, each a name with a type when a colon
 * follows it, "in" and the values, then the body */
void FUN_00da14c0(Parser00d9f400 *parser, ScriptString016bb0c0 *name,
                  ScriptString016bb0c0 *type) /* derived name */
{
    parser->code->beginGenericFor();
    parser->code->beginListVariables();
    if (type)
        parser->code->typedListVariable(name, type);
    else
        parser->code->listVariable(name);
    while (testNext(parser, ',')) {
        check(parser, 0x400022);
        LexState00d9eb40 *const lex = parser->lex;
        ScriptString016bb0c0 *const variable = lex->currentToken().string;
        lookAhead(lex);
        if (lex->lookahead.token == ':') {
            nextToken(parser->lex);
            nextToken(parser->lex);
            check(parser, 0x400022);
            parser->code->typedListVariable(variable, parser->lex->currentToken().string);
        } else {
            parser->code->listVariable(variable);
        }
        nextToken(parser->lex);
    }
    parser->code->endListVariables();
    checkNext(parser, 0x40000b);
    parser->code->beginListValues();
    parser->code->endListValues(expressionList(parser));
    forBody(parser);
    parser->code->endGenericFor();
}

/* derived name: Lua's explist1 out of line (tlg_hks_parser.h's
 * expressionList), as the statements, the arguments and restassign call it */
int FUN_00da1a60(Parser00d9f400 *parser) /* derived name */
{
    return expressionList(parser);
}

/* derived name: Lua's recfield: a record field of a table constructor, its
 * key a name or an expression in brackets (Lua's yindex, closed by
 * check_match at the line it opened), then '=' and its value */
void FUN_00da2060(Parser00d9f400 *parser) /* derived name */
{
    parser->code->beginRecordField();
    if (parser->lex->currentToken().token == 0x400022) {
        parser->code->nameKey(parser->lex->currentToken().string);
        nextToken(parser->lex);
    } else {
        const int line = parser->lex->lineNumber;
        nextToken(parser->lex);
        parser->code->beginIndex();
        expression(parser);
        parser->code->endIndex();
        FUN_00d9f400(parser, '[', ']', line);
    }
    checkNext(parser, '=');
    parser->code->beginFieldValue();
    expression(parser);
    parser->code->endRecordField();
}

/* derived name: Havok Script's `hmake <name> { ... }` (reserved word
 * 0x400017): the structure's name, then its fields as a table constructor,
 * between the code generator's beginMake and endMake */
void FUN_00da22b0(Parser00d9f400 *parser) /* derived name */
{
    nextToken(parser->lex);
    check(parser, 0x400022);
    ScriptString016bb0c0 *const name = parser->lex->currentToken().string;
    parser->code->beginMake(name);
    nextToken(parser->lex);
    FUN_00da2410(parser);
    parser->code->endMake();
}

/* derived name: Lua's listfield */
static inline void listField(Parser00d9f400 *parser)
{
    parser->code->beginListField();
    expression(parser);
    parser->code->endListField();
}

/* derived name: Lua's constructor: the fields between braces, a name
 * followed by '=' or a bracket a record field, else a list item; the token
 * after the opening brace and after each separator read at the loop's top */
// NONMATCHING: equal but the separators' test: the base tests ';' first, here the two compares of
// one load become a switch whose two cases (one target, equal weights) are lowered in value order,
// ',' first (SelectionDAGBuilder lowerWorkItem sorts by weight). With checknext and two testnexts
// the order is the base's but the separators' token copy keeps its own pointer and the three
// next() blocks do not merge into the base's one
void FUN_00da2410(Parser00d9f400 *parser) /* derived name */
{
    const int line = parser->lex->lineNumber;
    parser->code->beginConstructor();
    check(parser, '{');
    do {
        nextToken(parser->lex);
        if (parser->lex->currentToken().token == '}')
            break;
        parser->code->closeListField();
        switch (parser->lex->currentToken().token) {
        case 0x400022: {
            LexState00d9eb40 *lex = parser->lex;
            lookAhead(lex);
            if (lex->lookahead.token != '=')
                listField(parser);
            else
                FUN_00da2060(parser);
            break;
        }
        case '[':
            FUN_00da2060(parser);
            break;
        default:
            listField(parser);
            break;
        }
    } while (parser->lex->currentToken().token == ',' || parser->lex->currentToken().token == ';');
    FUN_00d9f400(parser, '{', '}', line);
    parser->code->endConstructor();
}

/* derived name: Lua's funcargs: the arguments of a call in parentheses, a
 * table constructor or a string, the call coded at the line it began */
void FUN_00da2600(Parser00d9f400 *parser) /* derived name */
{
    const int line = parser->lex->lineNumber;
    parser->code->beginArguments();
    switch (parser->lex->currentToken().token) {
    case '(':
        if (parser->lex->lineNumber != parser->lex->lastLine)
            parser->reporter->error("ambiguous syntax (function call x new statement)");
        nextToken(parser->lex);
        if (parser->lex->currentToken().token == ')') {
            parser->code->noArguments();
        } else {
            parser->code->beginArgumentList();
            FUN_00da1a60(parser);
            parser->code->endArgumentList();
        }
        FUN_00d9f400(parser, '(', ')', line);
        break;
    case '{':
        parser->code->tableArgument();
        FUN_00da2410(parser);
        break;
    case 0x400023:
        parser->code->stringArgument(parser->lex->currentToken().string);
        nextToken(parser->lex);
        break;
    default:
        parser->reporter->error("function arguments expected");
        break;
    }
    parser->code->endArguments(line);
}

/* derived name: Lua's restassign: the targets of an assignment after the
 * first, then the values (too many targets for the depth reported) */
void FUN_00da27b0(Parser00d9f400 *parser, int variables) /* derived name */
{
    parser->code->beginAssignment(variables);
    if (testNext(parser, ',')) {
        parser->code->beginTarget();
        int call = 0;
        FUN_00da29b0(parser, &call);
        if (parser->depth + variables > 128)
            parser->reporter->error("too many variables in an assignment");
        parser->code->endTarget();
        FUN_00da27b0(parser, variables + 1);
    } else {
        parser->code->beginValues();
        checkNext(parser, '=');
        const int count = FUN_00da1a60(parser);
        parser->code->endValues(count);
    }
    parser->code->endAssignment(variables);
}

/* derived name: Lua's primaryexp: a name or an expression in parentheses
 * (closed at the line it opened), then its fields, indexes, method calls
 * and calls; `call` ends 1 when the last of them was a call */
// NONMATCHING: equal but the method call's two reads of the next token (the case ':'): the base
// copies the token's unset tail from the frame (rbp-0xb0) there and from the register holding that
// address (r12) in the field and index cases; here all from the register. The base's ':' case has
// a temporary of its own (the inliner merges the array temporaries of the calls it inlines from
// this function, Inliner.cpp mergeInlinedArrayAllocas); a str_checkname helper for the name did
// not separate it
void FUN_00da29b0(Parser00d9f400 *parser, int *call) /* derived name */
{
    parser->code->beginPrimary();
    switch (parser->lex->currentToken().token) {
    case '(': {
        const int line = parser->lex->lineNumber;
        nextToken(parser->lex);
        parser->code->beginParenthesized();
        expression(parser);
        parser->code->endParenthesized();
        FUN_00d9f400(parser, '(', ')', line);
        break;
    }
    case 0x400022:
        parser->code->variable(parser->lex->currentToken().string);
        nextToken(parser->lex);
        break;
    default:
        parser->reporter->error("unexpected symbol");
        break;
    }
    for (;;) {
        switch (parser->lex->currentToken().token) {
        case '.':
            parser->code->beginField();
            nextToken(parser->lex);
            check(parser, 0x400022);
            parser->code->fieldName(parser->lex->currentToken().string);
            nextToken(parser->lex);
            *call = 0;
            break;
        case '[': {
            parser->code->beginIndexed();
            const int line = parser->lex->lineNumber;
            nextToken(parser->lex);
            parser->code->beginIndex();
            expression(parser);
            parser->code->endIndex();
            FUN_00d9f400(parser, '[', ']', line);
            parser->code->endIndexed();
            *call = 0;
            break;
        }
        case ':': {
            nextToken(parser->lex);
            check(parser, 0x400022);
            ScriptString016bb0c0 *const name = parser->lex->currentToken().string;
            nextToken(parser->lex);
            parser->code->methodName(name);
            FUN_00da2600(parser);
            *call = 1;
            break;
        }
        case '(':
        case 0x400023:
        case '{':
            parser->code->beginCall();
            FUN_00da2600(parser);
            *call = 1;
            break;
        default:
            parser->code->endPrimary();
            return;
        }
    }
}
