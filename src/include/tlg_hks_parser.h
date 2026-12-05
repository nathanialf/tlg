/* src/include/tlg_hks_parser.h: Havok Script's parser as Lua 5.1's
 * lparser.c, which drives the code generator through the slots of its
 * interface (the vtable at 0x16bb0c0, Object016bb0c0 of leaf_00da4250.cpp,
 * whose slots are the FUN_ rows of tlg_game_scriptcode.h) instead of
 * handing it expression records. Every name here is derived. */
#ifndef TLG_HKS_PARSER_H
#define TLG_HKS_PARSER_H

#include "tlg_game_scriptcode.h"
#include "tlg_hks_lex.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the code generator as the parser calls it, 149 slots */
class CodeGenerator016bb0c0 /* derived name */
{
  public:
    virtual ~CodeGenerator016bb0c0();       /* slots 0 and 1: FUN_00da4250, FUN_00da4530 */
    virtual void slot2();                   /* derived name; not traced */
    virtual void slot3();                   /* derived name; not traced */
    virtual void enterBlock(int loop);      /* derived name: FUN_00db1990 */
    virtual void leaveBlock();              /* derived name: FUN_00db1a90 */
    virtual void beginTestThen();           /* derived name: FUN_00daff00 */
    virtual void beginThen();               /* derived name: FUN_00daff10 */
    virtual void endTestThen();             /* derived name: FUN_00daff30 */
    virtual void slot9();                   /* derived name; not traced */
    virtual void slot10();                  /* derived name; not traced */
    virtual void slot11();                  /* derived name; not traced */
    virtual void slot12();                  /* derived name; not traced */
    virtual void slot13();                  /* derived name; not traced */
    virtual void slot14();                  /* derived name; not traced */
    virtual void slot15();                  /* derived name; not traced */
    virtual void slot16();                  /* derived name; not traced */
    virtual void slot17();                  /* derived name; not traced */
    virtual void slot18();                  /* derived name; not traced */
    virtual void slot19();                  /* derived name; not traced */
    virtual void slot20();                  /* derived name; not traced */
    virtual void slot21();                  /* derived name; not traced */
    virtual void beginForBody();            /* derived name: before the for loop's "do" */
    virtual void prepareForBody();          /* derived name: after the for loop's "do" */
    virtual void endForBody();              /* derived name */
    virtual void beginNumericFor(int line); /* derived name */
    virtual void endNumericFor();           /* derived name */
    virtual void forVariable(ScriptString016bb0c0 *name);      /* derived name */
    virtual void beginForStart();                              /* derived name */
    virtual void endForStart();                                /* derived name */
    virtual void beginForLimit();                              /* derived name */
    virtual void endForLimit();                                /* derived name */
    virtual void beginForStep();                               /* derived name */
    virtual void endForStep();                                 /* derived name */
    virtual void defaultForStep();                             /* derived name: no step given */
    virtual void beginGenericFor();                            /* derived name */
    virtual void endGenericFor();                              /* derived name */
    virtual void beginListVariables();                         /* derived name */
    virtual void endListVariables();                           /* derived name */
    virtual void listVariable(ScriptString016bb0c0 *name);     /* derived name */
    virtual void beginListValues();                            /* derived name */
    virtual void endListValues(int count);                     /* derived name */
    virtual void slot42();                                     /* derived name; not traced */
    virtual void slot43();                                     /* derived name; not traced */
    virtual void slot44();                                     /* derived name; not traced */
    virtual void slot45();                                     /* derived name; not traced */
    virtual void slot46();                                     /* derived name; not traced */
    virtual void slot47();                                     /* derived name; not traced */
    virtual void slot48();                                     /* derived name; not traced */
    virtual void slot49();                                     /* derived name; not traced */
    virtual void slot50();                                     /* derived name; not traced */
    virtual void slot51();                                     /* derived name; not traced */
    virtual void slot52();                                     /* derived name; not traced */
    virtual void beginParameters();                            /* derived name */
    virtual void endParameters();                              /* derived name */
    virtual void parameter(ScriptString016bb0c0 *name);        /* derived name */
    virtual void varargParameter();                            /* derived name */
    virtual void noParameters();                               /* derived name */
    virtual void beginFunctionBlock();                         /* derived name */
    virtual void endFunctionBlock();                           /* derived name */
    virtual void beginCall();                                  /* derived name */
    virtual void slot61();                                     /* derived name; not traced */
    virtual void slot62();                                     /* derived name; not traced */
    virtual void slot63();                                     /* derived name; not traced */
    virtual void slot64();                                     /* derived name; not traced */
    virtual void slot65();                                     /* derived name; not traced */
    virtual void slot66();                                     /* derived name; not traced */
    virtual void slot67();                                     /* derived name; not traced */
    virtual void slot68();                                     /* derived name; not traced */
    virtual void slot69();                                     /* derived name; not traced */
    virtual void slot70();                                     /* derived name; not traced */
    virtual void slot71();                                     /* derived name; not traced */
    virtual void slot72();                                     /* derived name; not traced */
    virtual void slot73();                                     /* derived name; not traced */
    virtual void beginParenthesized();                         /* derived name */
    virtual void endParenthesized();                           /* derived name */
    virtual void variable(ScriptString016bb0c0 *name);         /* derived name */
    virtual void beginField();                                 /* derived name */
    virtual void fieldName(ScriptString016bb0c0 *name);        /* derived name */
    virtual void beginIndex();                                 /* derived name: FUN_00daaab0 */
    virtual void endIndex();                                   /* derived name: FUN_00daaac0 */
    virtual void beginArguments();                             /* derived name: FUN_00dab940 */
    virtual void endArguments(int line);                       /* derived name: FUN_00dac2d0 */
    virtual void noArguments();                                /* derived name: FUN_00dac790 */
    virtual void tableArgument();                              /* derived name: FUN_00dac0d0 */
    virtual void stringArgument(ScriptString016bb0c0 *string); /* derived name: FUN_00dac0e0 */
    virtual void beginArgumentList();                          /* derived name: FUN_00dac7b0 */
    virtual void endArgumentList();                            /* derived name: FUN_00dac910 */
    virtual void beginFunctionBody();                          /* derived name */
    virtual void endFunctionBody();                            /* derived name */
    virtual void slot90();                                     /* derived name; not traced */
    virtual void beginConstructor();                           /* derived name: FUN_00da9a30 */
    virtual void endConstructor();                             /* derived name: FUN_00daa080 */
    virtual void closeListField();                             /* derived name: FUN_00da9ea0 */
    virtual void beginListField();                             /* derived name: FUN_00daa5b0 */
    virtual void endListField();                               /* derived name: FUN_00daa6f0 */
    virtual void beginRecordField();                           /* derived name: FUN_00daa830 */
    virtual void endRecordField();                             /* derived name: FUN_00dab140 */
    virtual void nameKey(ScriptString016bb0c0 *name);          /* derived name: FUN_00daa910 */
    virtual void beginFieldValue();                            /* derived name: FUN_00daac00 */
    virtual void beginExpression();                            /* derived name: FUN_00da4fc0 */
    virtual void endExpression();                              /* derived name: FUN_00da4fd0 */
    virtual void numberConstant(float value);                  /* derived name: FUN_00da8f40 */
    virtual void stringConstant(ScriptString016bb0c0 *string); /* derived name: FUN_00da8f90 */
    virtual void integerConstant(u64 value, int token);        /* derived name: FUN_00da9020 */
    virtual void nilConstant();                                /* derived name: FUN_00da92f0 */
    virtual void trueConstant();                               /* derived name: FUN_00da9340 */
    virtual void falseConstant();                              /* derived name: FUN_00da9390 */
    virtual void varargs();                                    /* derived name: FUN_00da93e0 */
    virtual void toNextRegister();                             /* derived name: FUN_00da9600 */
    virtual void beginExp1();                                  /* derived name: Lua's exp1 */
    virtual void endExp1();                                    /* derived name */
    virtual void beginSubexpression();                         /* derived name: FUN_00da4fe0 */
    virtual void beginUnary(int op);                           /* derived name: FUN_00da4ff0 */
    virtual void endUnary(int op);                             /* derived name: FUN_00da5000 */
    virtual void infix(int op);                                /* derived name: FUN_00da53f0 */
    virtual void posfix(int op);                               /* derived name: FUN_00da56c0 */
    virtual void endSubexpression();                           /* derived name: FUN_00da5b10 */
    virtual void beginIndexed();                               /* derived name */
    virtual void endIndexed();                                 /* derived name */
    virtual void beginPrimary();                               /* derived name */
    virtual void endPrimary();                                 /* derived name */
    virtual void methodName(ScriptString016bb0c0 *name);       /* derived name */
    virtual void beginAssignment(int variables);               /* derived name: FUN_00da5cb0 */
    virtual void endAssignment(int variables);                 /* derived name: FUN_00da5ee0 */
    virtual void beginTarget();                                /* derived name: FUN_00da6b50 */
    virtual void endTarget();                                  /* derived name: FUN_00da6c10 */
    virtual void beginValues();                                /* derived name: FUN_00da6eb0 */
    virtual void endValues(int count);                         /* derived name: FUN_00da7010 */
    virtual void slot129();                                    /* derived name; not traced */
    virtual void slot130();                                    /* derived name; not traced */
    virtual void slot131();                                    /* derived name; not traced */
    virtual void slot132();                                    /* derived name; not traced */
    virtual void slot133();                                    /* derived name; not traced */
    virtual void beginCondition();                             /* derived name: FUN_00da7940 */
    virtual void endCondition();                               /* derived name: FUN_00da7a00 */
    virtual void typedForVariable(ScriptString016bb0c0 *name,
                                  ScriptString016bb0c0 *type); /* derived name */
    virtual void typedListVariable(ScriptString016bb0c0 *name,
                                   ScriptString016bb0c0 *type); /* derived name */
    virtual void typedParameter(ScriptString016bb0c0 *name,
                                ScriptString016bb0c0 *type); /* derived name */
    virtual void slot139();                                  /* derived name; not traced */
    virtual void slot140();                                  /* derived name; not traced */
    virtual void slot141();                                  /* derived name; not traced */
    virtual void slot142();                                  /* derived name; not traced */
    virtual void slot143();                                  /* derived name; not traced */
    virtual void slot144();                                  /* derived name; not traced */
    virtual void beginMake(ScriptString016bb0c0 *name);      /* derived name: FUN_00db31d0 */
    virtual void endMake();                                  /* derived name: FUN_00db32f0 */
    virtual void slot147();                                  /* derived name; not traced */
    virtual void slot148();                                  /* derived name; not traced */
};

/* derived names: the parser's state: the reporter of its errors at +0x8
 * (slot 3), the lexer, the code generator and the depth of nested
 * expressions (Lua's nCcalls, at most 128) */
struct Parser00d9f400 { /* derived name */
    u8 unknown0[8];
    Lexer016bb0c0 *reporter;     /* +0x8 */
    LexState00d9eb40 *lex;       /* +0x10 */
    CodeGenerator016bb0c0 *code; /* +0x18 */
    u32 depth;                   /* +0x20 */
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

/* derived name: Lua's explist1: expressions separated by commas, each but
 * the last put in the next register; returns their count (out of line as
 * FUN_00da1a60, inlined into forlist) */
static inline int expressionList(Parser00d9f400 *parser)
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

/* derived name: Lua's exp1 */
static inline void exp1(Parser00d9f400 *parser)
{
    parser->code->beginExp1();
    expression(parser);
    parser->code->endExp1();
}

/* derived name: Lua's forbody: "do", then the loop's block */
static inline void forBody(Parser00d9f400 *parser)
{
    parser->code->beginForBody();
    checkNext(parser, 0x400003);
    parser->code->prepareForBody();
    parser->code->enterBlock(0);
    FUN_00d9f6f0(parser);
    parser->code->leaveBlock();
    parser->code->endForBody();
}

#endif
