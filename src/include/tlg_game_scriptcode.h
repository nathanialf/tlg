/* src/include/tlg_game_scriptcode.h: the script compiler's code generation
 * as the slots of the vtable at 0x16bb0c0 see it (game region;
 * docs/TARGETS.md): the function being compiled, its stacks in chunks
 * (tlg_game_chunkstack.h) and the expressions on top of them. The compiler
 * is Havok Script's (the message strings), a Lua 5.1 parser and code
 * generator; the fields are named for what the slots do with them, after
 * the Lua 5.1 fields they behave as. Every name here is derived. */
#ifndef TLG_GAME_SCRIPTCODE_H
#define TLG_GAME_SCRIPTCODE_H

#include "tlg_game_chunkstack.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* the element at an index (tlg_game_chunkstack.h) */
template <class T, int N, int Kept> T &ChunkStack<T, N, Kept>::at(u32 index)
{
    u32 chunkIndex = index / N;
    u32 slot = index % N;
    if (count / N == chunkIndex)
        return current->start[slot];
    Chunk *chunk = first;
    for (u32 i = 0; i < chunkIndex; ++i)
        chunk = chunk->next;
    return chunk->start[slot];
}

/* derived names: the compiler's reporter at +0x18: slot 3 reports an error
 * message, slot 6 returns the line the code is generated for (the other
 * slots are not traced) */
class Lexer016bb0c0 /* derived name */
{
  public:
    virtual void slot0();                    /* derived name; not traced */
    virtual void slot1();                    /* derived name; not traced */
    virtual void slot2();                    /* derived name; not traced */
    virtual void error(const char *message); /* derived name */
    virtual int slot4();                     /* derived name; not traced */
    virtual HksString *
    slot5();            /* derived name: the string a function keeps as its source (FUN_00da47f0) */
    virtual int line(); /* derived name */
};

/* derived names: the text an expression carries, up to 16 characters kept
 * inline: the characters, a pointer to them and one to the last of them
 * (the byte before them when empty); a copy keeps its own pointers (the
 * last one at the same distance from the start) and takes the characters */
struct ExpressionText016bb0c0 { /* derived name */
    char buffer[0x10];          /* +0x0 */
    char *start;                /* +0x10 */
    char *last;                 /* +0x18 */

    ExpressionText016bb0c0() : start(buffer), last(buffer - 1) {}

    ExpressionText016bb0c0 &operator=(const ExpressionText016bb0c0 &other)
    {
        if (this != &other) {
            last = other.last < other.start ? start - 1 : start + (other.last - other.start);
            memcpy(buffer, other.buffer, sizeof(buffer));
        }
        return *this;
    }

    /* derived name */
    void clear()
    {
        start = buffer;
        last = buffer - 1;
    }
};

struct HksStructurePrototype;

/* derived names: an expression of 0x70 bytes: its kind (13 a value in a
 * register, as Lua's VNONRELOC), its info (the register, constant or
 * instruction), the jump lists to patch when true and when false, its text
 * and its declared type at +0x60 (12 a structure, with its structure) */
struct Expression016bb0c0 { /* derived name */
    int kind;               /* +0x0 */
    u8 unknown4[4];

    union {
        int info;     /* +0x8 */
        float number; /* +0x8: of a number (kind 5) */
    };

    int aux; /* +0xc: the key of an indexed value (kind 10, FUN_00da6c10) */
    HksStructurePrototype *keyStructure; /* +0x10: of a structure's slot (kind 9), the structure */
    HksObject keyConstant;               /* +0x18: of kind 9, the key's constant (FUN_00da88a0) */
    int unknown28;                       /* +0x28: cleared when a name is resolved (FUN_00da7bc0) */
    u8 unknown2c[0xc];
    int trueJumps;               /* +0x38 */
    int falseJumps;              /* +0x3c */
    ExpressionText016bb0c0 text; /* +0x40 */
    int type;                    /* +0x60 */
    u8 unknown64[4];
    HksStructurePrototype *structure; /* +0x68: the structure of type 12 */

    Expression016bb0c0() {}

    ~Expression016bb0c0() {} /* the empty walks of its stacks: 0xda3a27, 0xda3b1d, 0xda43f7 */

    /* derived name: an expression of a kind, its info and its type with no
     * jumps pending, the structure of type 12 given (the info, in the union,
     * set in the body: FUN_00daac00's stores in this order, FUN_00da9a30's
     * table of a structure) */
    Expression016bb0c0(int kind_, int info_, int type_, HksStructurePrototype *structure_ = 0)
        : kind(kind_), trueJumps(-1), falseJumps(-1), type(type_), structure(structure_)
    {
        info = info_;
    }

    /* derived name: an expression of a kind and its info, of no type yet
     * (FUN_00da5ee0: the structure at 0xda5f5d, then the type at 0xda5f65) */
    Expression016bb0c0(int kind_, int info_) : kind(kind_), trueJumps(-1), falseJumps(-1)
    {
        structure = 0;
        type = -1;
        info = info_;
    }
};

/* derived name: the expression set to a kind, its info and its type with
 * no jumps pending, as Lua's init_exp (the stores in this order, as the
 * slots of 0x16bb0c0 from FUN_00da92f0 make them) */
static inline void initExpression(Expression016bb0c0 *e, int kind, int info, int type)
{
    e->kind = kind;
    e->trueJumps = -1;
    e->falseJumps = -1;
    e->text.clear();
    e->structure = 0;
    e->type = type;
    e->info = info;
}

/* derived names: the record of a block being compiled (Lua's BlockCnt):
 * its list of breaks, its upvalue flag, whether it can be broken out of
 * and the count of active locals when it began */
struct BlockScope016bb0c0 { /* derived name */
    int breaks;             /* +0x0 */
    int upvalues;           /* +0x4 */
    int breakable;          /* +0x8 */
    u16 activeLocals;       /* +0xc */
    u8 unknowne[2];

    BlockScope016bb0c0(int breakable, u16 activeLocals)
        : breaks(-1), upvalues(0), breakable(breakable), activeLocals(activeLocals)
    {
    }

    ~BlockScope016bb0c0() {} /* the empty walk at 0xda408d */
};

/* derived names: a local variable's record: its name, the pc it is live
 * from at +0x8 */
struct LocalVariable016bb0c0 { /* derived name */
    HksString *name;           /* +0x0 (FUN_00db1c80) */
    int startPc;               /* +0x8 */
    int endPc;                 /* +0xc: set when its block is left (FUN_00dae7e0) */

    ~LocalVariable016bb0c0() {} /* the empty walk at 0xda3e17 */
};

/* derived names: the 24-byte records of the stack at +0x1708 (the blocks of
 * tlg_game_compiler00da5b20.h's pushBlock): a kind, a line or a jump list by
 * the loop at +0x4, the loop's start, the base register at +0xc, the count
 * of its hidden variables at +0xe, whether it is a numeric loop at +0x10 */
struct Loop016bb0c0 { /* derived name */
    int kind;         /* +0x0 */
    int unknown4;     /* +0x4 */
    int start;        /* +0x8 */
    u16 unknownc;     /* +0xc */
    u16 hidden;       /* +0xe */
    int unknown10;    /* +0x10 */
    int unknown14;    /* +0x14 */

    ~Loop016bb0c0() {} /* the empty walk at 0xda392d */
};

/* derived names: the 24-byte records of a declared type: the type (-1 and 0
 * none, 12 a structure), the structure of type 12, and a word at +0x10 (the
 * stacks at +0xf70, the parameters, and at +0x1d68, the typed locals) */
struct HksStructurePrototype;

struct Slot016bb0c0 { /* derived name */
    int type;         /* +0x0 */
    u8 unknown4[4];
    HksStructurePrototype *structure; /* +0x8 */
    int unknown10;                    /* +0x10 */
    u8 unknown14[4];

    Slot016bb0c0(int type, HksStructurePrototype *structure, int unknown10)
        : type(type), structure(structure), unknown10(unknown10)
    {
    }
};

/* derived names: the 0x158-byte records of the stack at +0x17c0: two stacks
 * of declared types over the script state's heap (the first the types of
 * the values an expression list leaves) and an int between them; handed to
 * their destructor (implicit) is FUN_013be1a0, run on a record when it is
 * popped */
struct Pending016bb0c0 {                /* derived name */
    ChunkStack<Slot016bb0c0, 4> first;  /* +0x0 */
    int unknowna8;                      /* +0xa8 */
    ChunkStack<Slot016bb0c0, 4> second; /* +0xb0 */

    explicit Pending016bb0c0(lua_State *heap) : first(heap), unknowna8(0), second(heap) {}
};

/* derived names: an upvalue of the function being compiled (16 bytes, as
 * Lua's upvaldesc): whether it is a local of the enclosing function (else
 * an upvalue of it) and its index there; coded after the function's
 * closure as A 1 or 2 with the index (FUN_00dac4d0) */
struct Upvalue016bb0c0 { /* derived name */
    HksString *name;     /* +0x0: FUN_00da7bc0 */
    int index;           /* +0x8 */
    int local;           /* +0xc */

    ~Upvalue016bb0c0() {} /* the empty walks at 0xda3c9d, 0xda4e27 */
};

/* derived names: the function being compiled (0x1e10 bytes, as Lua's
 * FuncState): the stacks of block records, of code (256 instructions to a
 * chunk, the pc their count), of local variables and of the active locals'
 * indexes, the pending jumps to the next instruction, the free register
 * and the high mark of registers, the vararg flags, the last target of a
 * jump, the stacks of expressions, of loops and two more */
struct lua_State;

class Object016bb0c0;

struct ScriptFunction016bb0c0 { /* derived name */
    /* FUN_00da3370 (leaf_00da3370.cpp): an empty function of a compiler,
     * with its name */
    ScriptFunction016bb0c0(lua_State *s, Object016bb0c0 *self, HksString *functionName);
    /* FUN_00da3790 (leaf_00da3790.cpp) */
    ~ScriptFunction016bb0c0();

    lua_State *state; /* +0x0: the script state, a table pushed on it while compiling */
    void *unknown8;   /* +0x8 */
    void *unknown10;  /* +0x10: the table's object */
    ChunkStack<HksObject, 32> constants;       /* +0x18: its count Lua's nk (FUN_00da9130) */
    ChunkStack<BlockScope016bb0c0, 16> scopes; /* +0x260 */
    ChunkStack<u32, 256> code;                 /* +0x3a8: its count the pc */
    ChunkStack<int, 256> lines; /* +0x7f0: the line of each instruction (FUN_00db1aa0) */
    HksString *name;            /* +0xc38: the function's name, null for none (FUN_00da3370) */
    int pendingJumps;           /* +0xc40 */
    u32 freeRegister;           /* +0xc44 */
    u32 maxStack;               /* +0xc48 */
    u8 unknownc4c[4];
    ChunkStack<void *, 8>
        protos; /* +0xc50: the functions closed inside it (what each left at +0x8) */
    ChunkStack<LocalVariable016bb0c0, 16> locals; /* +0xcd8 */
    ChunkStack<u16, 16> activeIndexes;            /* +0xe20 */
    u32 activeCount;                              /* +0xe88 */
    u8 unknowne8c[4];
    ChunkStack<Upvalue016bb0c0, 8> upvalues; /* +0xe90 */
    u8 vararg; /* +0xf58: bit 0 an "arg" parameter, bit 2 the implicit "arg" needed */
    u8 unknownf59[3];
    int lineDefined;    /* +0xf5c: 0 for the main function */
    u32 parameterCount; /* +0xf60 */
    u32 unknownf64[2];  /* cleared with the two before them (one 16-byte store, 0xda34ea) */
    int lastTarget;     /* +0xf6c */
    ChunkStack<Slot016bb0c0, 16> parameterTypes;   /* +0xf70 */
    ChunkStack<Expression016bb0c0, 4> targets;     /* +0x1138: an assignment's variables */
    ChunkStack<Expression016bb0c0, 8> expressions; /* +0x1340 */
    ChunkStack<Loop016bb0c0, 4> loops;             /* +0x1708 */
    int unknown17b0;                               /* +0x17b0 */
    u8 unknown17b4[0x4];
    Object016bb0c0 *owner; /* +0x17b8: the compiler the function is made in (FUN_00da3370) */
    ChunkStack<Pending016bb0c0, 4> pending; /* +0x17c0 */
    ChunkStack<Slot016bb0c0, 4> slots;      /* +0x1d68 */
};

/* derived name: whether an expression is a variable: a local, an upvalue,
 * a global, an indexed value or a structure's slot (the kinds 6 to 10) */
static inline bool isVariable(const Expression016bb0c0 *e)
{
    return e->kind >= 6 && e->kind <= 10;
}

/* derived name: a name made in the global state's table of strings
 * (HksGlobal::strings, +0x1a8 of it, tlg_hks.h) */

/* derived name: a structure by its id, the first id 1, from the table of
 * the global state (FUN_00daaed0, FUN_00db0520) */
static inline HksStructurePrototype *structureById(lua_State *state, u32 id)
{
    return state->global->structuresById[id - 1];
}

/* derived name: resolves a type declaration's name (leaf_00db3300.cpp) */
class Object016bb0c0;
void FUN_00db3300(Object016bb0c0 *self, HksString *name, int *type,
                  HksStructurePrototype **structure);

/* derived name: whether a structure declares a slot of the name */
static inline bool hasSlot(const HksStructurePrototype *structure, const HksString *name)
{
    for (u64 i = 0; i < structure->slotCount; ++i)
        if (structure->slots[i].name == name)
            return true;
    return false;
}

/* derived name: a copy of the value under a string key, the nil object
 * when it is not there or the table has no hash part. Returned by value in
 * getKey's form (tlg_hks.h, the nodes read at the function's scope): the
 * copy's two words are then promoted inside this function, so that at its
 * join the type's phi comes before the value's and the two addresses are
 * formed value word first (0xdb3204 `lea rcx, D+8; lea r8, D`, as the rowed
 * FUN_00db8210's getKey at 0xdb8375) */
static inline HksObject findString(const HksTable *table, const HksString *key)
{
    HksNode *nodes = table->nodes;
    if (nodes) {
        u64 k = reinterpret_cast<u64>(key);
        HksNode *node = &nodes[table->mask & (k ^ (k >> 5) ^ (k >> 8))];
        do {
            if ((node->key.value.pointer == key) & ((node->key.type & 0xf) == 4))
                return node->value;
            node = reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}

/* derived names: the object a structure's value points to: the structure
 * after a header of 0x20 bytes */
struct StructureObject016bb0c0 { /* derived name */
    u8 unknown0[0x20];
    HksStructurePrototype structure; /* +0x20 */
};

/* derived names: the table constructor being compiled (Lua's ConsControl):
 * the last list item, the table's expression, the counts of hash and list
 * items, the list items waiting to be stored and the structure at +0x108
 * (0x110 bytes, the elements of the stack at +0x48) */
struct Constructor016bb0c0 {   /* derived name */
    Expression016bb0c0 item;   /* +0x0 */
    Expression016bb0c0 *table; /* +0x70 */
    int hashItems;             /* +0x78 */
    int listItems;             /* +0x7c */
    int toStore;               /* +0x80 */
    u32 freeRegister; /* +0x84: the free register when a keyed item began (FUN_00dab140 restores it) */
    int keyRK;        /* +0x88: a record field's key as a register or constant (FUN_00daac00) */
    u8 unknown8c[4];
    Expression016bb0c0 key; /* +0x90: a record field's key */
    int pc; /* +0x100: its table's instruction, sized when it closes (FUN_00daa080) */
    u8 unknown104[4];
    HksStructurePrototype *structure; /* +0x108 */
};

/* derived names: up to 15 records of 24 bytes kept inline as an
 * expression's characters are: a pointer to the first and one to the last
 * (the record before the first when empty) */
struct TypeRecord016bb0c0 {           /* derived name */
    HksStructurePrototype *structure; /* +0x0: the structure the slot is looked up in */
    HksStructSlot *slot;              /* +0x8: the slot the record names (its word at +0x11 read by
                                     FUN_00dab140); 0 for the structure itself (FUN_00db0520) */
    int isSlot; /* +0x10: 1 for a slot's record (FUN_00daaed0, FUN_00db0520) */
    u8 unknown14[4];
};

struct TypeRecords016bb0c0 {       /* derived name */
    TypeRecord016bb0c0 buffer[15]; /* +0x0 */
    TypeRecord016bb0c0 *start;     /* +0x168 */
    TypeRecord016bb0c0 *last;      /* +0x170 */

    TypeRecords016bb0c0() : start(buffer), last(buffer - 1) {}

    /* derived name: the records held */
    u32 size() const
    {
        return last - start + 1;
    }

    /* derived name: whether all 15 are held (the last at index 14) */
    bool full() const
    {
        return last >= start && (u32)(last - start) >= 14;
    }

    /* derived name: a record added after the last */
    void push(HksStructurePrototype *structure, HksStructSlot *slot, int isSlot)
    {
        TypeRecord016bb0c0 *record = ++last;
        record->structure = structure;
        record->slot = slot;
        record->isSlot = isSlot;
    }

    /* derived name: the last record dropped */
    void pop()
    {
        --last;
    }
};

/* derived names: the declared type a check of a value against a structure
 * gives back (FUN_00daaed0, FUN_00db1200): whether it holds one, the type
 * and the structure of type 12, and the records after them */
struct TypeResult016bb0c0 {           /* derived name */
    int valid;                        /* +0x0 */
    int type;                         /* +0x4 */
    HksStructurePrototype *structure; /* +0x8 */
    TypeRecords016bb0c0 records;      /* +0x10 */

    TypeResult016bb0c0() : valid(1), type(-1), structure(0) {}
};

/* derived names: the 16-byte entries of the compiler's stack at +0x4d0:
 * the names a function statement's name is made of (a string, FUN_00dab390),
 * each with the separator before it at +0x8 (1 '.', 2 ':') */
struct Entry016bb0c0 { /* derived name */
    void *value;       /* +0x0 */
    int unknown8;      /* +0x8 */
};

/* derived names: the code generator, the class whose vtable is at 0x16bb0c0
 * (its row in config/vtables.derived.base.txt names it; stored by FUN_00da4250
 * and FUN_00ddbb60): the parser calls it through its 149 slots
 * (tlg_hks_parser.h), each slot a FUN_ row taking the object as its first
 * argument; the script state at +0x8, the reporter at +0x18,
 * whether structures are enabled at +0x20, the options at +0x3c (bit 0 int
 * literals, bit 1 60-bit ones), the stacks of table constructors, of
 * entries and of the functions being compiled (one inside another) at +0x558 */
class Object016bb0c0 /* derived name */
{
  public:
    virtual ~Object016bb0c0();                       /* slots 0 and 1: FUN_00da4250, FUN_00da4530 */
    virtual void slot2();                            /* derived name; not traced */
    virtual void slot3();                            /* derived name; not traced */
    virtual void enterBlock(int loop);               /* derived name: FUN_00db1990 */
    virtual void leaveBlock();                       /* derived name: FUN_00db1a90 */
    virtual void beginTestThen();                    /* derived name: FUN_00daff00 */
    virtual void beginThen();                        /* derived name: FUN_00daff10 */
    virtual void endTestThen();                      /* derived name: FUN_00daff30 */
    virtual void beginIf();                          /* derived name */
    virtual void elseIf();                           /* derived name */
    virtual void beginElse();                        /* derived name */
    virtual void endElse();                          /* derived name */
    virtual void noElse();                           /* derived name */
    virtual void beginWhile();                       /* derived name */
    virtual void endWhile();                         /* derived name */
    virtual void beginWhileCondition();              /* derived name */
    virtual void endWhileCondition();                /* derived name */
    virtual void beginWhileBody();                   /* derived name: before "do" */
    virtual void endWhileBody();                     /* derived name */
    virtual void beginFor();                         /* derived name */
    virtual void endFor();                           /* derived name */
    virtual void beginForBody();                     /* derived name: before the for loop's "do" */
    virtual void prepareForBody();                   /* derived name: after the for loop's "do" */
    virtual void endForBody();                       /* derived name */
    virtual void beginNumericFor(int line);          /* derived name */
    virtual void endNumericFor();                    /* derived name */
    virtual void forVariable(HksString *name);       /* derived name */
    virtual void beginForStart();                    /* derived name */
    virtual void endForStart();                      /* derived name */
    virtual void beginForLimit();                    /* derived name */
    virtual void endForLimit();                      /* derived name */
    virtual void beginForStep();                     /* derived name */
    virtual void endForStep();                       /* derived name */
    virtual void defaultForStep();                   /* derived name: no step given */
    virtual void beginGenericFor();                  /* derived name */
    virtual void endGenericFor();                    /* derived name */
    virtual void beginListVariables();               /* derived name */
    virtual void endListVariables();                 /* derived name */
    virtual void listVariable(HksString *name);      /* derived name */
    virtual void beginListValues();                  /* derived name */
    virtual void endListValues(int count);           /* derived name */
    virtual void beginRepeat();                      /* derived name */
    virtual void endRepeat();                        /* derived name */
    virtual void beginRepeatBody();                  /* derived name */
    virtual void endRepeatBody();                    /* derived name */
    virtual void beginUntil();                       /* derived name */
    virtual void endUntil();                         /* derived name */
    virtual void beginFunctionStatement();           /* derived name */
    virtual void endFunctionStatement(int line);     /* derived name */
    virtual void functionName(HksString *name);      /* derived name */
    virtual void functionField(HksString *name);     /* derived name */
    virtual void functionMethod(HksString *name);    /* derived name */
    virtual void beginParameters();                  /* derived name */
    virtual void endParameters();                    /* derived name */
    virtual void parameter(HksString *name);         /* derived name */
    virtual void varargParameter();                  /* derived name */
    virtual void noParameters();                     /* derived name */
    virtual void beginFunctionBlock();               /* derived name */
    virtual void endFunctionBlock();                 /* derived name */
    virtual void beginCall();                        /* derived name */
    virtual void beginLocalFunction();               /* derived name */
    virtual void localFunctionName(HksString *name); /* derived name */
    virtual void endLocalFunction();                 /* derived name */
    virtual void beginLocal();                       /* derived name */
    virtual void endLocal();                         /* derived name */
    virtual void localVariable(HksString *name);     /* derived name */
    virtual void beginLocalValues();                 /* derived name */
    virtual void endLocalValues(int count);          /* derived name */
    virtual void noLocalValues();                    /* derived name */
    virtual void returnNothing();                    /* derived name */
    virtual void beginReturn();                      /* derived name */
    virtual void endReturn(int count);               /* derived name */
    virtual void breakStatement();                   /* derived name */
    virtual void beginParenthesized();               /* derived name */
    virtual void endParenthesized();                 /* derived name */
    virtual void variable(HksString *name);          /* derived name */
    virtual void beginField();                       /* derived name */
    virtual void fieldName(HksString *name);         /* derived name */
    virtual void beginIndex();                       /* derived name: FUN_00daaab0 */
    virtual void endIndex();                         /* derived name: FUN_00daaac0 */
    virtual void beginArguments();                   /* derived name: FUN_00dab940 */
    virtual void endArguments(int line);             /* derived name: FUN_00dac2d0 */
    virtual void noArguments();                      /* derived name: FUN_00dac790 */
    virtual void tableArgument();                    /* derived name: FUN_00dac0d0 */
    virtual void stringArgument(HksString *string);  /* derived name: FUN_00dac0e0 */
    virtual void beginArgumentList();                /* derived name: FUN_00dac7b0 */
    virtual void endArgumentList();                  /* derived name: FUN_00dac910 */
    virtual void beginFunctionBody(int self, int line); /* derived name: FUN_00dab390 */
    virtual void endFunctionBody();                     /* derived name */
    virtual void beginFunctionValue(); /* derived name: a function statement's, before its body */
    virtual void beginConstructor();   /* derived name: FUN_00da9a30 */
    virtual void endConstructor();     /* derived name: FUN_00daa080 */
    virtual void closeListField();     /* derived name: FUN_00da9ea0 */
    virtual void beginListField();     /* derived name: FUN_00daa5b0 */
    virtual void endListField();       /* derived name: FUN_00daa6f0 */
    virtual void beginRecordField();   /* derived name: FUN_00daa830 */
    virtual void endRecordField();     /* derived name: FUN_00dab140 */
    virtual void nameKey(HksString *name);              /* derived name: FUN_00daa910 */
    virtual void beginFieldValue();                     /* derived name: FUN_00daac00 */
    virtual void beginExpression();                     /* derived name: FUN_00da4fc0 */
    virtual void endExpression();                       /* derived name: FUN_00da4fd0 */
    virtual void numberConstant(float value);           /* derived name: FUN_00da8f40 */
    virtual void stringConstant(HksString *string);     /* derived name: FUN_00da8f90 */
    virtual void integerConstant(u64 value, int token); /* derived name: FUN_00da9020 */
    virtual void nilConstant();                         /* derived name: FUN_00da92f0 */
    virtual void trueConstant();                        /* derived name: FUN_00da9340 */
    virtual void falseConstant();                       /* derived name: FUN_00da9390 */
    virtual void varargs();                             /* derived name: FUN_00da93e0 */
    virtual void toNextRegister();                      /* derived name: FUN_00da9600 */
    virtual void beginExp1();                           /* derived name: Lua's exp1 */
    virtual void endExp1();                             /* derived name */
    virtual void beginSubexpression();                  /* derived name: FUN_00da4fe0 */
    virtual void beginUnary(int op);                    /* derived name: FUN_00da4ff0 */
    virtual void endUnary(int op);                      /* derived name: FUN_00da5000 */
    virtual void infix(int op);                         /* derived name: FUN_00da53f0 */
    virtual void posfix(int op);                        /* derived name: FUN_00da56c0 */
    virtual void endSubexpression();                    /* derived name: FUN_00da5b10 */
    virtual void beginIndexed();                        /* derived name */
    virtual void endIndexed();                          /* derived name */
    virtual void beginPrimary();                        /* derived name */
    virtual void endPrimary();                          /* derived name */
    virtual void methodName(HksString *name);           /* derived name */
    virtual void beginAssignment(int variables);        /* derived name: FUN_00da5cb0 */
    virtual void endAssignment(int variables);          /* derived name: FUN_00da5ee0 */
    virtual void beginTarget();                         /* derived name: FUN_00da6b50 */
    virtual void endTarget();                           /* derived name: FUN_00da6c10 */
    virtual void beginValues();                         /* derived name: FUN_00da6eb0 */
    virtual void endValues(int count);                  /* derived name: FUN_00da7010 */
    virtual void beginStatement();                      /* derived name */
    virtual void endStatement();                        /* derived name */
    virtual void beginExpressionStatement();            /* derived name */
    virtual void endExpressionStatement();              /* derived name */
    virtual void callStatement();  /* derived name: the expression statement a call */
    virtual void beginCondition(); /* derived name: FUN_00da7940 */
    virtual void endCondition();   /* derived name: FUN_00da7a00 */
    virtual void typedForVariable(HksString *name, HksString *type);   /* derived name */
    virtual void typedListVariable(HksString *name, HksString *type);  /* derived name */
    virtual void typedParameter(HksString *name, HksString *type);     /* derived name */
    virtual void typedLocalVariable(HksString *name, HksString *type); /* derived name */
    virtual void beginStructure(HksString *name); /* derived name: Havok Script's hstructure */
    virtual void proxyTable();                    /* derived name */
    virtual void meta(HksString *name);           /* derived name */
    virtual void member(HksString *name, HksString *type); /* derived name */
    virtual void endStructure();                           /* derived name */
    virtual void beginMake(HksString *name);               /* derived name: FUN_00db31d0 */
    virtual void endMake();                                /* derived name: FUN_00db32f0 */
    /* the main function's code once the chunk is parsed (FUN_00df01c0) */
    virtual struct HksProto *slot147(); /* derived name */
    virtual void slot148();             /* derived name; not traced */

    lua_State *state; /* +0x8 */
    void *saved; /* +0x10: given back to the state's global when it is destroyed (FUN_00da4250) */
    Lexer016bb0c0 *lexer; /* +0x18 */
    int structures;       /* +0x20 */
    u8 unknown24[0xc];
    int unknown30; /* +0x30: when set, a global is read with opcode 0x5b (FUN_00da7fc0) */
    int unknown34; /* +0x34: when set, a function's start and its typed parameters code 0x12020000 */
    u8 unknown38[4];
    u8 options; /* +0x3c */
    u8 unknown3d[0xb];
    ChunkStack<Constructor016bb0c0, 4> constructors; /* +0x48 */
    ChunkStack<Entry016bb0c0, 4> entries;            /* +0x4d0 */
    ChunkStack<ScriptFunction016bb0c0, 4, 4>
        functions; /* +0x558: the one compiled on top; four chunks kept when one is popped (FUN_013bdae0) */
    int unknown7de0; /* +0x7de0: when clear, closing an assignment's target first stores into it (FUN_00da5ee0) */
    int unknown7de4; /* +0x7de4: when set, closing a block pops the pending records (FUN_00dad6a0) */
    void *unknown7de8;                /* +0x7de8: what the function closed last left at +0x8 */
    HksStructurePrototype defining;   /* +0x7df0: the structure being defined, its first slot */
    HksStructSlot definingSlots[223]; /* +0x7e28: its other slots, 224 at most */
    HksStructurePrototype *structure; /* +0x9310: the structure referenced last */
};

/* derived names: the callees, not written */
void FUN_00da47f0(Object016bb0c0 *self); /* derived name: ends the function on top */
int FUN_00db1aa0(Object016bb0c0 *self, u32 instruction, int line); /* derived name: codes */
void FUN_00da7fc0(Object016bb0c0 *self, Expression016bb0c0 *e);    /* derived name */
void FUN_00da77f0(Object016bb0c0 *self,
                  Expression016bb0c0 *e); /* derived name: Lua's luaK_setoneret */
void FUN_00db01b0(Object016bb0c0 *self, Expression016bb0c0 *e, int reg); /* derived name */
int FUN_00da9130(Object016bb0c0 *self, const HksObject *constant);       /* derived name */
void FUN_00daa450(Object016bb0c0 *self, Expression016bb0c0 *e);          /* derived name */
void FUN_00da61c0(Object016bb0c0 *self, Expression016bb0c0 *top,
                  Expression016bb0c0 *popped); /* derived name */
void FUN_00da88a0(Object016bb0c0 *self, Expression016bb0c0 *top,
                  Expression016bb0c0 *popped); /* derived name */
/* derived name: adjusts the values of an assignment to its variables (Lua's
 * adjust_assign, leaf_00da7410.cpp); returns whether registers were filled with nil */
int FUN_00da7410(Object016bb0c0 *self, int variables, int values);
/* derived names: Lua's luaK_setreturns and luaK_nil (leaf_00db0a00.cpp, leaf_00db0cc0.cpp) */
void FUN_00db0a00(Object016bb0c0 *self, Expression016bb0c0 *e, int results);
void FUN_00db0cc0(Object016bb0c0 *self, u32 from, int n);
void FUN_00da9f90(Object016bb0c0 *self, int base, u32 items, int toStore); /* derived name */
HksString *FUN_00dd0a60(HksGlobal::HksStringTable *strings, lua_State *state, const char *name,
                        size_t length); /* derived name */
void FUN_00daba60(Object016bb0c0 *self, HksString *name, int index, int type,
                  void *structure); /* derived name: declares a local */
int FUN_00db26b0(HksString *name);  /* derived name: the built-in type of a name */
/* derived name: finds a name among a function's active locals (Lua's
 * searchvar, leaf_00db1c80.cpp) */
int FUN_00db1c80(ScriptFunction016bb0c0 *fs, HksString *name, Expression016bb0c0 *var, int base);
/* derived name: resolves a name into a variable (Lua's singlevar,
 * leaf_00da7bc0.cpp) */
void FUN_00da7bc0(Object016bb0c0 *self, HksString *name, Expression016bb0c0 *var);
int FUN_00da8700(Object016bb0c0 *self, Expression016bb0c0 *e); /* derived name */
int FUN_00daadc0(Object016bb0c0 *self, Expression016bb0c0 *e); /* derived name: Lua's luaK_exp2RK */
int FUN_00daaed0(Object016bb0c0 *self, HksStructurePrototype *structure, Expression016bb0c0 *key,
                 const Expression016bb0c0 &value, TypeResult016bb0c0 *result); /* derived name */
void FUN_00da9860(Object016bb0c0 *self, Expression016bb0c0 *e);                /* derived name */
/* derived name: formats into a buffer (vsprintf: the size is not used) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);

/* derived names: an instruction of three arguments or of one wide one: the
 * opcode in the top 7 bits, B from bit 17, C from bit 8 (its low byte the
 * call's results), A in the low byte, Bx from bit 8 */
#define SCRIPT_ABC(op, a, b, c)                                                                    \
    (((u32)(op) << 25) | ((u32)(a) & 0xff) | (((u32)(b) << 17) & 0x3fe0000) |                      \
     (((u32)(c) << 8) & 0x1ff00))
#define SCRIPT_ABX(op, a, bx) (((u32)(op) << 25) | ((u32)(a) & 0xff) | ((u32)(bx) << 8))
#define SCRIPT_SET_C(i, c) ((i) = ((i) & 0xffff00ff) | ((u32)(c) << 8))

/* derived name: the instruction an expression's info points at */
#define SCRIPT_CODE(fs, e) ((fs)->code.at((e)->info))

/* derived name: checks there is room for n more registers, the high mark
 * raised (an error reported at 200); returns the registers then in use */
static inline u32 checkStack(Object016bb0c0 *self, u32 n)
{
    u32 needed = self->functions.top->freeRegister + n;
    if (needed > self->functions.top->maxStack) {
        if (needed >= 200)
            self->lexer->error("Function or expression requires too many registers (too complex).");
        self->functions.top->maxStack = needed;
    }
    return needed;
}

/* derived name: takes n more registers; returns the first of them */
static inline u32 reserveRegisters(Object016bb0c0 *self, u32 n)
{
    u32 needed = checkStack(self, n);
    self->functions.top->freeRegister = needed;
    return needed - n;
}

/* derived name: gives back the register a temporary value is in */
static inline void freeExpression(Object016bb0c0 *self, Expression016bb0c0 *e)
{
    if (e->kind == 13 && !(e->info & 0x100) && self->functions.top->activeCount <= (u32)e->info)
        --self->functions.top->freeRegister;
}

/* derived name: puts an expression in the next free register (Lua's
 * luaK_exp2nextreg) */
static inline void toNextRegister(Object016bb0c0 *self, Expression016bb0c0 *e)
{
    FUN_00da7fc0(self, e);
    freeExpression(self, e);
    u32 reg = reserveRegisters(self, 1);
    FUN_00db01b0(self, e, reg);
}

/* derived name: codes an instruction at the reporter's line */
static inline int code(Object016bb0c0 *self, u32 instruction)
{
    return FUN_00db1aa0(self, instruction, self->lexer->line());
}

/* derived names: the jump-list code of leaf_00dacb80.cpp: a jump joined to a
 * list (Lua's luaK_concat), jumps when an expression is true (luaK_goiftrue)
 * and a jump on an expression's value (jumponcond) */
void FUN_00dacb80(Object016bb0c0 *self, int *list, int jump);                 /* derived name */
void FUN_00da7a60(Object016bb0c0 *self, Expression016bb0c0 *e);               /* derived name */
int FUN_00db1f70(Object016bb0c0 *self, Expression016bb0c0 *e, int condition); /* derived name */
void FUN_00dae7e0(
    Object016bb0c0 *self); /* derived name: leaves the block on top (Lua's leaveblock) */
/* derived names: puts an expression in a register (Lua's discharge2reg); a
 * list of jumps patched, those that test a value sent to one target with
 * the value's register, the others to the default target (patchlistaux);
 * the instruction that decides the jump at pc, its first byte the A that
 * invertjump flips (getjumpcontrol) */
void FUN_00db1580(Object016bb0c0 *self, Expression016bb0c0 *e, int reg); /* derived name */
void FUN_00db1710(Object016bb0c0 *self, int list, int target, int reg,
                  int defaultTarget);           /* derived name */
u8 *FUN_00db1e60(Object016bb0c0 *self, u32 pc); /* derived name */

/* derived name: the target of the jump at pc, -1 at the end of a list
 * (Lua's getjump) */
static inline int jumpTarget(ScriptFunction016bb0c0 *fs, int pc)
{
    int offset = (int)((fs->code.at(pc) >> 8) & 0x1ffff) - 0xffff;
    if (offset == -1)
        return -1;
    return pc + 1 + offset;
}

/* derived name: codes a jump with the pending jump list joined to it (Lua's
 * luaK_jump) */
static inline int codeJump(Object016bb0c0 *self)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int pending = fs->pendingJumps;
    fs->pendingJumps = -1;
    int jump = code(self, 0x38fffe00);
    FUN_00dacb80(self, &jump, pending);
    return jump;
}

/* derived name: the current pc made a jump target (Lua's luaK_getlabel),
 * defined once in leaf_00dacb80.cpp: 0xdb048b reads functions.top again
 * after the join before it, where a body seen in its caller's unit keeps
 * the address in a register */
int getLabel(Object016bb0c0 *self);

/* derived name: patches a jump list to the current pc, the pending list
 * (Lua's luaK_patchtohere) */
static inline void patchToHere(Object016bb0c0 *self, int list)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    fs->lastTarget = fs->code.count;
    FUN_00dacb80(self, &self->functions.top->pendingJumps, list);
}

/* derived name: codes an instruction of A and a wide argument */
static inline int codeABx(Object016bb0c0 *self, int op, int a, int bx)
{
    return code(self, SCRIPT_ABX(op, a, bx));
}

/* derived name: codes an instruction of three arguments (Lua's luaK_codeABC),
 * C or'ed ahead of B as in FUN_00db1090 (0xdb1164) */
static inline int codeABC(Object016bb0c0 *self, int op, int a, int b, int c)
{
    return code(self, ((u32)op << 25) | ((u32)a & 0xff) | (((u32)c << 8) & 0x1ff00) |
                          (((u32)b << 17) & 0x3fe0000));
}

/* derived names: the index of a number constant and of a string constant
 * (Lua's luaK_numberK and luaK_stringK, defined once in leaf_00daf320.cpp:
 * the link inlines them, after each caller's unit has marked its own calls
 * tail calls, as 0xda87e0's `jmp` to FUN_00da88a0 shows) */
int numberConstant(Object016bb0c0 *self, float number);
u32 globalSlot(Object016bb0c0 *self, u32 index); /* derived name */
int stringConstant(Object016bb0c0 *self, void *string);

/* derived name: the local variable of an active index */
static inline LocalVariable016bb0c0 &localVariable(ScriptFunction016bb0c0 *fs, u32 i)
{
    return fs->locals.at(fs->activeIndexes.at(i));
}

/* derived name: makes n declared locals active from the current pc (Lua's
 * adjustlocalvars) */
static inline void activateLocals(Object016bb0c0 *self, u32 n)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int pc = fs->code.count;
    for (u32 i = 0; i < n; ++i)
        localVariable(fs, fs->activeCount + i).startPc = pc;
    fs->activeCount += n;
}

/* derived name: begins a block (Lua's enterblock) */
static inline void enterBlock(Object016bb0c0 *self, int breakable)
{
    *self->functions.top->scopes.push() =
        BlockScope016bb0c0(breakable, self->functions.top->activeCount);
}

/* derived name: declares a local of a name given with its length */
static inline void declareLocal(Object016bb0c0 *self, const char *name, size_t length, int index,
                                int type)
{
    FUN_00daba60(self, FUN_00dd0a60(&self->state->global->strings, self->state, name, length),
                 index, type, 0);
}

/* derived name: reports a name the instances of a structure cannot be
 * indexed with: a value read (FUN_00da7fc0, 0xda8158) and a method called
 * (FUN_00da8a80) */
static inline void indexError(Object016bb0c0 *self, HksStructurePrototype *structure,
                              HksString *name)
{
    char message[0x400];
    FUN_00d95b60(message, sizeof(message), "Cannot index instances of '%s' with '%s'",
                 structure->name->data, name->data);
    self->lexer->error(message);
}

/* derived name: reports a count over its limit (Lua's luaY_checklimit and
 * errorlimit) */
static inline void checkLimit(Object016bb0c0 *self, u32 value, u32 limit, const char *what)
{
    if (value > limit) {
        char message[0x100];
        ScriptFunction016bb0c0 *fs = self->functions.top;
        if (fs->lineDefined)
            FUN_00d95b60(message, sizeof(message), "Function at line %i has more than %i %s",
                         fs->lineDefined, limit, what);
        else
            FUN_00d95b60(message, sizeof(message), "Main function has more than %i %s", limit,
                         what);
        self->lexer->error(message);
    }
}

#endif
