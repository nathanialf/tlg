/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* The parser (Lua 5.1's lparser.c as Havok Script extends it), one unit,
 * in lparser.c's definition order: check_match, recfield, constructor (and
 * the hmake expression), body, explist1, funcargs, primaryexp, subexpr,
 * assignment, the statements and chunk. The whole parser is one call-graph
 * SCC, and the inliner (Inliner.cpp runOnSCC: the SCC's own call sites
 * last, in the order the scc_iterator gives the functions, which follows
 * the module's order) meets forlist's call of explist1 before explist1's
 * own calls of expr are inlined (cost 190, threshold 225: inlined) and the
 * calls of funcargs, restassign, localstat and retstat after them (300: a
 * call), as the base has them. In the base's address order instead
 * funcargs inlines explist1 and forlist calls it (rounds 744D, 748D: the
 * inliner's remarks). The base's address order is the order the
 * functions were first named, which this order gives too except for chunk
 * (named by body here). */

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

/* derived name: Lua's str_checkname */
static inline ScriptString016bb0c0 *checkName(Parser00d9f400 *parser)
{
    check(parser, 0x400022);
    ScriptString016bb0c0 *const name = parser->lex->currentToken().string;
    nextToken(parser->lex);
    return name;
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

/* derived name: Lua's body: the parameters in parentheses (each a name with
 * a type when a colon follows it, or "..." last), the block and "end" to
 * close the "function" of the line `line`; `self` is the code generator's
 * (its caller declares it) */
void FUN_00da1b80(Parser00d9f400 *parser, int self, int line) /* derived name */
{
    parser->code->beginFunctionBody(self, line);
    checkNext(parser, '(');
    if (parser->lex->currentToken().token != ')') {
        parser->code->beginParameters();
        bool varargs = false;
        do {
            const int token = parser->lex->currentToken().token;
            if (token == 0x400022) {
                LexState00d9eb40 *const lex = parser->lex;
                ScriptString016bb0c0 *const name = lex->currentToken().string;
                lookAhead(lex);
                if (lex->lookahead.token == ':') {
                    nextToken(parser->lex);
                    nextToken(parser->lex);
                    check(parser, 0x400022);
                    parser->code->typedParameter(name, parser->lex->currentToken().string);
                } else {
                    parser->code->parameter(name);
                }
                nextToken(parser->lex);
            } else if (token == 0x40001a) {
                parser->code->varargParameter();
                nextToken(parser->lex);
                varargs = true;
            } else {
                parser->reporter->error("<name> or \"...\" expected");
            }
        } while (!varargs && testNext(parser, ','));
        parser->code->endParameters();
    } else {
        parser->code->noParameters();
    }
    checkNext(parser, ')');
    parser->code->beginFunctionBlock();
    FUN_00d9f6f0(parser);
    parser->code->endFunctionBlock();
    FUN_00d9f400(parser, 0x400009, 0x400006, line);
    parser->code->endFunctionBody();
}

/* derived name: Lua's explist1: expressions separated by commas, each but
 * the last put in the next register; returns their count */
int FUN_00da1a60(Parser00d9f400 *parser) /* derived name */
{
    int n = 1;
    expression(parser);
    while (testNext(parser, ',')) {
        parser->code->toNextRegister();
        expression(parser);
        ++n;
    }
    return n;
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
// 0x1559f30); a tools item (tools/layout_link.py).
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

/* derived name: Lua's block_follow: the tokens that end a block (else,
 * elseif, end, until and the end of the input) */
static inline int blockFollow(int token)
{
    switch (token) {
    case 0x400004:
    case 0x400005:
    case 0x400006:
    case 0x400014:
    case 0x400024:
        return 1;
    default:
        return 0;
    }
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

/* derived name: Lua's whilestat */
static void whileStatement(Parser00d9f400 *parser, int line)
{
    parser->code->beginWhile();
    nextToken(parser->lex);
    parser->code->beginWhileCondition();
    condition(parser);
    parser->code->endWhileCondition();
    parser->code->beginWhileBody();
    checkNext(parser, 0x400003);
    block(parser);
    parser->code->endWhileBody();
    FUN_00d9f400(parser, 0x400015, 0x400006, line);
    parser->code->endWhile();
}

/* derived name: Lua's repeatstat */
static void repeatStatement(Parser00d9f400 *parser, int line)
{
    parser->code->beginRepeat();
    nextToken(parser->lex);
    parser->code->beginRepeatBody();
    FUN_00d9f6f0(parser);
    parser->code->endRepeatBody();
    FUN_00d9f400(parser, 0x400010, 0x400014, line);
    parser->code->beginUntil();
    condition(parser);
    parser->code->endUntil();
    parser->code->endRepeat();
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
    parser->code->endListValues(FUN_00da1a60(parser));
    forBody(parser);
    parser->code->endGenericFor();
}

/* derived name: Lua's forstat: the first variable, with its type when a
 * colon follows it, then a numeric or a generic loop */
static void forStatement(Parser00d9f400 *parser, int line)
{
    parser->code->beginFor();
    nextToken(parser->lex);
    ScriptString016bb0c0 *const name = checkName(parser);
    ScriptString016bb0c0 *type = 0;
    if (testNext(parser, ':'))
        type = checkName(parser);
    switch (parser->lex->currentToken().token) {
    case '=':
        FUN_00da1080(parser, name, type, line);
        break;
    case ',':
    case 0x40000b:
        FUN_00da14c0(parser, name, type);
        break;
    default:
        parser->reporter->error("\"=\" or \",\" expected");
        break;
    }
    FUN_00d9f400(parser, 0x400008, 0x400006, line);
    parser->code->endFor();
}

/* derived name: Lua's test_then_block: `if` or `elseif` skipped, the
 * condition, `then` and the block, each step announced to the code
 * generator */
void FUN_00da0ee0(Parser00d9f400 *parser) /* derived name */
{
    parser->code->beginTestThen();
    nextToken(parser->lex);
    condition(parser);
    checkNext(parser, 0x400012);
    parser->code->beginThen();
    block(parser);
    parser->code->endTestThen();
}

/* derived name: Lua's ifstat: the conditions and their blocks, an else
 * block when one follows, "end" to close the `if` of the line `line` */
static void ifStatement(Parser00d9f400 *parser, int line)
{
    parser->code->beginIf();
    FUN_00da0ee0(parser);
    while (parser->lex->currentToken().token == 0x400005) {
        parser->code->elseIf();
        FUN_00da0ee0(parser);
    }
    if (parser->lex->currentToken().token == 0x400004) {
        parser->code->beginElse();
        nextToken(parser->lex);
        block(parser);
        parser->code->endElse();
    } else {
        parser->code->noElse();
    }
    FUN_00d9f400(parser, 0x40000a, 0x400006, line);
}

/* derived name: Lua's localfunc */
static void localFunction(Parser00d9f400 *parser)
{
    check(parser, 0x400022);
    parser->code->beginLocalFunction();
    parser->code->localFunctionName(parser->lex->currentToken().string);
    nextToken(parser->lex);
    FUN_00da1b80(parser, 0, parser->lex->lineNumber);
    parser->code->endLocalFunction();
}

/* derived name: Lua's localstat: the names, each with a type when a colon
 * follows it, then "=" and the values when given */
static void localStatement(Parser00d9f400 *parser)
{
    parser->code->beginLocal();
    do {
        check(parser, 0x400022);
        LexState00d9eb40 *const lex = parser->lex;
        ScriptString016bb0c0 *const variable = lex->currentToken().string;
        lookAhead(lex);
        if (lex->lookahead.token == ':') {
            nextToken(parser->lex);
            nextToken(parser->lex);
            check(parser, 0x400022);
            parser->code->typedLocalVariable(variable, parser->lex->currentToken().string);
        } else {
            parser->code->localVariable(variable);
        }
        nextToken(parser->lex);
    } while (testNext(parser, ','));
    if (testNext(parser, '=')) {
        parser->code->beginLocalValues();
        const int count = FUN_00da1a60(parser);
        parser->code->endLocalValues(count);
    } else {
        parser->code->noLocalValues();
    }
    parser->code->endLocal();
}

/* derived name: Lua's funcstat with its funcname: the name, its fields
 * after dots and a method after a colon, then the body */
static void functionStatement(Parser00d9f400 *parser, int line)
{
    parser->code->beginFunctionStatement();
    nextToken(parser->lex);
    check(parser, 0x400022);
    parser->code->functionName(parser->lex->currentToken().string);
    nextToken(parser->lex);
    while (parser->lex->currentToken().token == '.') {
        nextToken(parser->lex);
        check(parser, 0x400022);
        parser->code->functionField(parser->lex->currentToken().string);
        nextToken(parser->lex);
    }
    int self = 0;
    if (parser->lex->currentToken().token == ':') {
        nextToken(parser->lex);
        check(parser, 0x400022);
        parser->code->functionMethod(parser->lex->currentToken().string);
        nextToken(parser->lex);
        self = 1;
    }
    parser->code->beginFunctionValue();
    FUN_00da1b80(parser, self, line);
    parser->code->endFunctionStatement(line);
}

/* derived name: Lua's exprstat: a call, else the first target of an
 * assignment */
static void expressionStatement(Parser00d9f400 *parser)
{
    parser->code->beginExpressionStatement();
    int call = 0;
    FUN_00da29b0(parser, &call);
    if (call)
        parser->code->callStatement();
    else
        FUN_00da27b0(parser, 1);
    parser->code->endExpressionStatement();
}

/* derived name: Lua's retstat */
static void returnStatement(Parser00d9f400 *parser)
{
    nextToken(parser->lex);
    if (blockFollow(parser->lex->currentToken().token) ||
        parser->lex->currentToken().token == ';') {
        parser->code->returnNothing();
    } else {
        parser->code->beginReturn();
        const int count = FUN_00da1a60(parser);
        parser->code->endReturn(count);
    }
}

/* derived name: Havok Script's hstructure: the structure's name, then its
 * members up to "end", each a name, a colon and its type, a proxytable or
 * a meta definition only before the first member */
static void structureStatement(Parser00d9f400 *parser)
{
    nextToken(parser->lex);
    check(parser, 0x400022);
    parser->code->beginStructure(parser->lex->currentToken().string);
    nextToken(parser->lex);
    int members = 0;
    while (parser->lex->currentToken().token != 0x400006) {
        ScriptString016bb0c0 *const name = checkName(parser);
        if (strcmp(name->chars, "proxytable") == 0) {
            if (members)
                parser->reporter->error(
                    "proxytable/meta definition must be at the start of the struct.");
            parser->code->proxyTable();
        } else if (strcmp(name->chars, "meta") == 0) {
            if (members)
                parser->reporter->error(
                    "proxytable/meta definition must be at the start of the struct.");
            checkNext(parser, ':');
            check(parser, 0x400022);
            parser->code->meta(parser->lex->currentToken().string);
            nextToken(parser->lex);
        } else {
            checkNext(parser, ':');
            check(parser, 0x400022);
            parser->code->member(name, parser->lex->currentToken().string);
            nextToken(parser->lex);
            members = 1;
        }
        testNext(parser, ';');
    }
    parser->code->endStructure();
    nextToken(parser->lex);
}

/* derived name: Lua's statement: 1 when it must be the block's last
 * (return and break) */
static int statement(Parser00d9f400 *parser)
{
    const int line = parser->lex->lineNumber;
    switch (parser->lex->currentToken().token) {
    case 0x40000a:
        ifStatement(parser, line);
        return 0;
    case 0x400015:
        whileStatement(parser, line);
        return 0;
    case 0x400003:
        nextToken(parser->lex);
        block(parser);
        FUN_00d9f400(parser, 0x400003, 0x400006, line);
        return 0;
    case 0x400008:
        forStatement(parser, line);
        return 0;
    case 0x400010:
        repeatStatement(parser, line);
        return 0;
    case 0x400009:
        functionStatement(parser, line);
        return 0;
    case 0x40000c:
        nextToken(parser->lex);
        if (testNext(parser, 0x400009))
            localFunction(parser);
        else
            localStatement(parser);
        return 0;
    case 0x400011:
        returnStatement(parser);
        return 1;
    case 0x400002:
        nextToken(parser->lex);
        parser->code->breakStatement();
        return 1;
    case 0x400016:
        structureStatement(parser);
        return 0;
    default:
        expressionStatement(parser);
        return 0;
    }
}

/* derived name: Lua's chunk: the statements up to the end of the block,
 * each with its optional semicolon, a return or a break last */
// NONMATCHING: equal in size, 1378 of 1388 instructions: the local function's nextToken (after
// testnext "function") copies the look-ahead to the token through its own lea (the base stores
// to [rbx+0x60]: its testnext compare does not share the token's address with the copy), and
// beginStructure's vtable load takes rcx where the base takes rax
void FUN_00d9f6f0(Parser00d9f400 *parser) /* derived name */
{
    if (parser->depth >= 128)
        parser->reporter->error("chunk has too many syntax levels");
    ++parser->depth;
    int last = 0;
    while (!last && !blockFollow(parser->lex->currentToken().token)) {
        parser->code->beginStatement();
        last = statement(parser);
        testNext(parser, ';');
        parser->code->endStatement();
    }
    --parser->depth;
}