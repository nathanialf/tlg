/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_game_scriptcode.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the jump-list code of the script compiler whose object the
 * vtable at 0x16bb0c0 is (stored by FUN_00da4250 and FUN_00ddbb60; home
 * BytecodeReader.cpp). Its instructions are kept in pages of 256 words; an
 * instruction's word holds a jump offset in bits 8 to 24, biased by 0xffff,
 * with 0xffff (an offset of -1) ending a list, as Lua's luaK_concat, getjump
 * and fixjump. FUN_00dacb80 is called by FUN_00da53f0, FUN_00da56c0,
 * FUN_00da7a60, FUN_00daca10, FUN_00dae680 and FUN_00db00e0; FUN_00db00e0 is
 * slot 12 of the vtable at 0x16bb0c0 (its pointer at 0x16bb130). FUN_00dafb70
 * marks the label at pc and stores pc and slot 4 of the reporter in the record
 * at +0x1798 (a slot of the same vtable). FUN_00da7a00, slot 135 (its pointer
 * at 0x16bb508), takes the expression at +0x16f0, calls FUN_013bdca0 with the
 * field at +0x1340, turns a kind of 1 into 3, passes the expression to
 * FUN_00da7a60 and stores its int at +0x3c at +0x14 of the record. The
 * reporter's class and the types at +0x1708 and +0x1798 are not traced. */
class Reporter00dacb80 /* derived name */
{
  public:
    virtual void slot0();                    /* derived name; not traced */
    virtual void slot1();                    /* derived name; not traced */
    virtual void slot2();                    /* derived name; not traced */
    virtual void slot3(const char *message); /* derived name; not traced */
    virtual int slot4();                     /* derived name; not traced */
    virtual void slot5();                    /* derived name; not traced */
    virtual int slot6();                     /* derived name; the line FUN_00da7a60 codes with */
};

struct CodePage00dacb80 { /* derived name */
    u8 unknown0[0x400];
    u32 *code;              /* derived name */
    CodePage00dacb80 *next; /* derived name */
};

/* derived names: a block's record (as Lua's BlockCnt): its list of breaks,
 * whether a local of it is an upvalue, whether it can be broken out of and
 * the count of active locals when it began */
struct Scope00dacb80 { /* derived name */
    int breaks;
    int upvalues;
    int breakable;
    u16 activeLocals;
    u8 unknowne[2];
};

struct Expression00dacb80 { /* derived name */
    int kind;               /* derived name */
    u8 unknown4[4];
    int unknown8;
    u8 unknownc[0x2c];
    int unknown38;
    int unknown3c;
    u8 unknown40[0x20];
    int type; /* derived name; +0x60 */
};

struct FuncState00dacb80 { /* derived name */
    u8 unknown0[0x260];
    ChunkStack<Scope00dacb80, 16> scopes; /* +0x260 */
    u8 unknown3a8[0x420];
    CodePage00dacb80 *firstPage;   /* derived name */
    CodePage00dacb80 *currentPage; /* derived name */
    u8 unknown7d8[0x10];
    u32 pc; /* derived name */
    u8 unknown7ec[0x434];
    int *unknownc20; /* +0xc20 */
    u8 unknownc28[0x18];
    int jumpList;     /* derived name; +0xc40 */
    u32 freeRegister; /* derived name; +0xc44 */
    u8 unknownc48[0x240];
    u32 activeCount; /* derived name; +0xe88 */
    u8 unknowne8c[0xe0];
    int lastTarget; /* derived name; +0xf6c */
    u8 unknownf70[0x3d0];
    u8 unknown1340; /* type not traced; its address is passed */
    u8 unknown1341[0x3af];
    Expression00dacb80 *unknown16f0;
    u8 unknown16f8[0x10];
    ChunkStack<Loop016bb0c0, 4> loops; /* +0x1708: the loop on top its record */
};

/* derived names: the compiler; its slot 73 is the break statement
 * (FUN_00daca10), the slots before it not traced */
class Compiler00dacb80 /* derived name */
{
  public:
    virtual ~Compiler00dacb80();
    virtual void slot2();          /* derived name; not traced */
    virtual void slot3();          /* derived name; not traced */
    virtual void slot4();          /* derived name; not traced */
    virtual void slot5();          /* derived name; not traced */
    virtual void slot6();          /* derived name; not traced */
    virtual void slot7();          /* derived name; not traced */
    virtual void slot8();          /* derived name; not traced */
    virtual void slot9();          /* derived name; not traced */
    virtual void slot10();         /* derived name; not traced */
    virtual void slot11();         /* derived name; not traced */
    virtual void slot12();         /* derived name; not traced */
    virtual void slot13();         /* derived name; not traced */
    virtual void slot14();         /* derived name; not traced */
    virtual void slot15();         /* derived name; not traced */
    virtual void slot16();         /* derived name; not traced */
    virtual void slot17();         /* derived name; not traced */
    virtual void slot18();         /* derived name; not traced */
    virtual void slot19();         /* derived name; not traced */
    virtual void slot20();         /* derived name; not traced */
    virtual void slot21();         /* derived name; not traced */
    virtual void slot22();         /* derived name; not traced */
    virtual void slot23();         /* derived name; not traced */
    virtual void slot24();         /* derived name; not traced */
    virtual void slot25();         /* derived name; not traced */
    virtual void slot26();         /* derived name; not traced */
    virtual void slot27();         /* derived name; not traced */
    virtual void slot28();         /* derived name; not traced */
    virtual void slot29();         /* derived name; not traced */
    virtual void slot30();         /* derived name; not traced */
    virtual void slot31();         /* derived name; not traced */
    virtual void slot32();         /* derived name; not traced */
    virtual void slot33();         /* derived name; not traced */
    virtual void slot34();         /* derived name; not traced */
    virtual void slot35();         /* derived name; not traced */
    virtual void slot36();         /* derived name; not traced */
    virtual void slot37();         /* derived name; not traced */
    virtual void slot38();         /* derived name; not traced */
    virtual void slot39();         /* derived name; not traced */
    virtual void slot40();         /* derived name; not traced */
    virtual void slot41();         /* derived name; not traced */
    virtual void slot42();         /* derived name; not traced */
    virtual void slot43();         /* derived name; not traced */
    virtual void slot44();         /* derived name; not traced */
    virtual void slot45();         /* derived name; not traced */
    virtual void slot46();         /* derived name; not traced */
    virtual void slot47();         /* derived name; not traced */
    virtual void slot48();         /* derived name; not traced */
    virtual void slot49();         /* derived name; not traced */
    virtual void slot50();         /* derived name; not traced */
    virtual void slot51();         /* derived name; not traced */
    virtual void slot52();         /* derived name; not traced */
    virtual void slot53();         /* derived name; not traced */
    virtual void slot54();         /* derived name; not traced */
    virtual void slot55();         /* derived name; not traced */
    virtual void slot56();         /* derived name; not traced */
    virtual void slot57();         /* derived name; not traced */
    virtual void slot58();         /* derived name; not traced */
    virtual void slot59();         /* derived name; not traced */
    virtual void slot60();         /* derived name; not traced */
    virtual void slot61();         /* derived name; not traced */
    virtual void slot62();         /* derived name; not traced */
    virtual void slot63();         /* derived name; not traced */
    virtual void slot64();         /* derived name; not traced */
    virtual void slot65();         /* derived name; not traced */
    virtual void slot66();         /* derived name; not traced */
    virtual void slot67();         /* derived name; not traced */
    virtual void slot68();         /* derived name; not traced */
    virtual void slot69();         /* derived name; not traced */
    virtual void slot70();         /* derived name; not traced */
    virtual void slot71();         /* derived name; not traced */
    virtual void slot72();         /* derived name; not traced */
    virtual void breakStatement(); /* derived name */

    u8 unknown8[0x10];
    Reporter00dacb80 *reporter; /* derived name */
    u8 unknown20[0x7da8];
    FuncState00dacb80 *funcState; /* derived name; +0x7dc8 */
};

void FUN_013bdca0(void *field);                                            /* derived name */
void FUN_00da7a60(Compiler00dacb80 *self, Expression00dacb80 *expression); /* derived name */
void FUN_00dae7e0(Compiler00dacb80 *self);                                 /* derived name */
void FUN_00da7fc0(Compiler00dacb80 *self, Expression00dacb80 *expression); /* derived name */
int FUN_00db1aa0(Compiler00dacb80 *self, u32 word, int line);              /* derived name */
void FUN_00db1710(Compiler00dacb80 *self, int list, int target, int reg,
                  int defaultTarget); /* derived name */
int FUN_00db1f70(Compiler00dacb80 *self, Expression00dacb80 *expression,
                 int condition);                  /* derived name */
u8 *FUN_00db1e60(Compiler00dacb80 *self, u32 pc); /* derived name */
int FUN_00daadc0(Compiler00dacb80 *self,
                 Expression00dacb80 *expression); /* derived name: Lua's luaK_exp2RK */

/* derived name: the word of the instruction at pc */
static inline u32 *instruction(FuncState00dacb80 *fs, u32 pc)
{
    u32 slot = pc & 0xff;
    u32 pageIndex = pc >> 8;
    if (fs->pc >> 8 == pageIndex)
        return &fs->currentPage->code[slot];
    CodePage00dacb80 *page = fs->firstPage;
    for (u32 i = 0; i < pageIndex; ++i)
        page = page->next;
    return &page->code[slot];
}

/* derived name: the target of the jump at pc, -1 at the end of a list */
static int jumpTarget(FuncState00dacb80 *fs, int pc)
{
    int offset = (int)((*instruction(fs, pc) >> 8) & 0x1ffff) - 0xffff;
    if (offset == -1)
        return -1;
    return pc + 1 + offset;
}

/* derived name: points the jump at pc to dest */
static void fixJump(Compiler00dacb80 *self, FuncState00dacb80 *fs, int pc, int dest)
{
    u32 *word = instruction(fs, pc);
    int offset = dest - (pc + 1);
    if (fabsf((float)offset) > 65535.0f)
        self->reporter->slot3("Control structure contains too many instructions.");
    *word = (*word & 0xfe0000ff) | (((u32)(offset + 0xffff) << 8) & 0x1ffff00);
}

void FUN_00dacb80(Compiler00dacb80 *self, int *list, int jump) /* derived name */
{
    if (jump == -1)
        return;
    if (*list == -1) {
        *list = jump;
        return;
    }
    FuncState00dacb80 *fs = self->funcState;
    int pc = *list;
    int next;
    while ((next = jumpTarget(fs, pc)) != -1)
        pc = next;
    fixJump(self, fs, pc, jump);
}

void FUN_00db00e0(Compiler00dacb80 *self) /* derived name */
{
    FuncState00dacb80 *fs = self->funcState;
    int jump = fs->loops.top->unknown4;
    fs->lastTarget = fs->pc;
    FUN_00dacb80(self, &self->funcState->jumpList, jump);
    self->funcState->loops.pop();
}

void FUN_00dafb70(Compiler00dacb80 *self) /* derived name */
{
    self->funcState->lastTarget = self->funcState->pc;
    self->funcState->loops.top->start = self->funcState->pc;
    self->funcState->loops.top->unknown4 = self->reporter->slot4();
}

/* derived name: slot 13 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb138): FUN_00dacb80 joins the jump at +0x8 of the record to the list
 * at +0x4, then FUN_00db00e0, slot 12 (its pointer at 0x16bb130) */
void FUN_00db0140(Compiler00dacb80 *self) /* derived name */
{
    Loop016bb0c0 *block = self->funcState->loops.top;
    FUN_00dacb80(self, &block->unknown4, block->start);
    FUN_00db00e0(self);
}

/* derived name: slot 15 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb148): FUN_00db00e0's body after a call of FUN_00dae7e0, with the
 * jump read from +0x14 of the record */
void FUN_00dafdc0(Compiler00dacb80 *self) /* derived name */
{
    FUN_00dae7e0(self);
    FuncState00dacb80 *fs = self->funcState;
    int jump = fs->loops.top->unknown14;
    fs->lastTarget = fs->pc;
    FUN_00dacb80(self, &self->funcState->jumpList, jump);
    self->funcState->loops.pop();
}

void FUN_00da7a00(Compiler00dacb80 *self) /* derived name */
{
    FuncState00dacb80 *fs = self->funcState;
    Expression00dacb80 *expression = fs->unknown16f0;
    FUN_013bdca0(&fs->unknown1340);
    if (expression->kind == 1)
        expression->kind = 3;
    FUN_00da7a60(self, expression);
    self->funcState->loops.top->unknown14 = expression->unknown3c;
}

/* derived name: codes a jump with the pending jump list joined to it (Lua's
 * luaK_jump) */
static inline int codeJump(Compiler00dacb80 *self)
{
    FuncState00dacb80 *fs = self->funcState;
    int pending = fs->jumpList;
    fs->jumpList = -1;
    int jump = FUN_00db1aa0(self, 0x38fffe00, self->reporter->slot6());
    FUN_00dacb80(self, &jump, pending);
    return jump;
}

/* derived name: patches a jump list to the current pc, the pending list
 * (Lua's luaK_patchtohere) */
static inline void patchToHere(Compiler00dacb80 *self, int list)
{
    FuncState00dacb80 *fs = self->funcState;
    fs->lastTarget = fs->pc;
    FUN_00dacb80(self, &self->funcState->jumpList, list);
}

/* derived name: slots 10 and 11 of the vtable at 0x16bb0c0 (their pointers
 * at 0x16bb120 and 0x16bb128), one body: a jump coded (codeJump: FUN_00db1aa0
 * with the code 0x38fffe00 and slot 6 of the reporter, the pending list at
 * +0xc40 joined to it and left empty) and joined to the record's list at
 * +0x4, then the jump at +0x8 patched to here (FUN_00db00e0's body). The
 * jump's local is codeJump's, as Lua 5.1's luaK_jump returns `j`: its
 * lifetime ends inside the inlined helper, so nothing follows the last join
 * and code generation makes it a sibling call (CodeGen/Analysis.cpp:507-520;
 * round 605E) */
void FUN_00daff40(Compiler00dacb80 *self) /* derived name */
{
    FUN_00dacb80(self, &self->funcState->loops.top->unknown4, codeJump(self));
    patchToHere(self, self->funcState->loops.top->start);
}

void FUN_00db0010(Compiler00dacb80 *self) /* derived name */
{
    FUN_00dacb80(self, &self->funcState->loops.top->unknown4, codeJump(self));
    patchToHere(self, self->funcState->loops.top->start);
}

/* derived name: as Lua 5.1's luaK_goiftrue: FUN_00da7fc0 first (as
 * luaK_dischargevars), then by the expression's kind (2 to 11, the jump
 * table 0x155a018): 2, 4 and 5 jump nowhere; 3 codes a jump (the word
 * 0x38fffe00 with the reporter's slot 6, FUN_00db1aa0) joined to the pending
 * list at +0xc40, which it takes; 11 flips the byte FUN_00db1e60 returns for
 * the jump at +0x8 (as invertjump) and takes that jump; any other kind
 * FUN_00db1f70 with 0 (as jumponcond). The jump joins the list at +0x3c, and
 * the list at +0x38 goes to the pending list at the current pc (as
 * luaK_patchtohere) and is emptied. The kinds' names are not traced. */
void FUN_00da7a60(Compiler00dacb80 *self, Expression00dacb80 *expression) /* derived name */
{
    FUN_00da7fc0(self, expression);
    int jump;
    switch (expression->kind) {
    case 2:
    case 4:
    case 5:
        jump = -1;
        break;
    case 3: {
        FuncState00dacb80 *fs = self->funcState;
        int pending = fs->jumpList;
        fs->jumpList = -1;
        int coded = FUN_00db1aa0(self, 0x38fffe00, self->reporter->slot6());
        FUN_00dacb80(self, &coded, pending);
        jump = coded;
        break;
    }
    case 11: {
        u8 *control = FUN_00db1e60(self, expression->unknown8);
        *control = !*control;
        jump = expression->unknown8;
        break;
    }
    default:
        jump = FUN_00db1f70(self, expression, 0);
        break;
    }
    FUN_00dacb80(self, &expression->unknown3c, jump);
    FuncState00dacb80 *fs = self->funcState;
    int list = expression->unknown38;
    fs->lastTarget = fs->pc;
    FUN_00dacb80(self, &self->funcState->jumpList, list);
    expression->unknown38 = -1;
}

/* derived name: patches a jump list to a target: to the pending list when
 * the target is the current pc, else FUN_00db1710 with no register (Lua's
 * luaK_patchlist) */
static inline void patchList(Compiler00dacb80 *self, int list, int target)
{
    FuncState00dacb80 *fs = self->funcState;
    if (fs->pc == (u32)target) {
        fs->lastTarget = fs->pc;
        FUN_00dacb80(self, &self->funcState->jumpList, list);
    } else {
        FUN_00db1710(self, list, target, 0xff, target);
    }
}

/* derived name: slot 19 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb168): a jump patched to the start at +0x8 of the record, the exits
 * at +0x4 of the record stored where the pointer at +0xc20 points */
void FUN_00dafcd0(Compiler00dacb80 *self) /* derived name */
{
    int jump = codeJump(self);
    patchList(self, jump, self->funcState->loops.top->start);
    *self->funcState->unknownc20 = self->funcState->loops.top->unknown4;
}

/* derived name: slot 43 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb228): a repeat loop's end (Lua's repeatstat after the condition):
 * with no upvalue in the block, the block left and the condition's exits
 * (+0x14 of the loop) patched to the loop's start (+0x4); with one, a break
 * when the condition holds (slot 73), the exits patched here, the block
 * left and a jump patched to the start; then the loop's block left and the
 * loop popped */
void FUN_00dae680(Compiler00dacb80 *self) /* derived name */
{
    if (self->funcState->scopes.top->upvalues) {
        self->breakStatement();
        patchToHere(self, self->funcState->loops.top->unknown14);
        FUN_00dae7e0(self);
        patchList(self, codeJump(self), self->funcState->loops.top->unknown4);
    } else {
        FUN_00dae7e0(self);
        Loop016bb0c0 *loop = self->funcState->loops.top;
        patchList(self, loop->unknown14, loop->unknown4);
    }
    FUN_00dae7e0(self);
    self->funcState->loops.pop();
}

/* derived name: the block before one in the stack of block records, the
 * last of the chunk before when it is a chunk's first, none past the first */
static inline void previousScope(ChunkStack<Scope00dacb80, 16>::Chunk *&chunk,
                                 Scope00dacb80 *&scope)
{
    if (scope == chunk->start) {
        chunk = chunk->prev;
        scope = chunk ? chunk->start + 15 : 0;
    } else {
        --scope;
    }
}

/* derived names: slot 73 of the vtable at 0x16bb0c0, the break statement
 * (Lua's breakstat; the message is a fact): the innermost breakable block
 * found from the block on top, an error when there is none; a close of its
 * locals (opcode 0x41) when a block left holds an upvalue, then a jump
 * joined to the block's breaks */
// NONMATCHING: the walk of the blocks: this build splits it into a loop within a chunk (rotated, the
// breakable test at its latch) inside one over the chunks; the base keeps one loop whose header tests
// the block and whose two back edges (the step within a chunk, the step to the chunk before) reach it
void Compiler00dacb80::breakStatement()
{
    FuncState00dacb80 *fs = funcState;
    ChunkStack<Scope00dacb80, 16>::Chunk *chunk = fs->scopes.current;
    Scope00dacb80 *scope = fs->scopes.top ? fs->scopes.free : 0;
    if (scope)
        previousScope(chunk, scope);
    int upvalues = 0;
    while (scope && !scope->breakable) {
        upvalues |= scope->upvalues;
        previousScope(chunk, scope);
    }
    if (!scope) {
        reporter->slot3("Break instruction not allowed: no enclosing loop to break.");
        return;
    }
    if (upvalues)
        FUN_00db1aa0(this, 0x82000000 | (scope->activeLocals & 0xff), reporter->slot6());
    FUN_00dacb80(this, &scope->breaks, codeJump(this));
}

/* derived names: the end of a for loop's body (Lua's forbody after the
 * block): the block left, the loop's preparation jump (+0x8) patched here,
 * the loop instruction coded (a numeric loop's opcode 0x3f jumping back,
 * else opcode 0x0e with the count of hidden variables in C, A the base
 * register) at the line kept at +0x4, then the numeric loop's instruction or
 * a jump patched to the instruction after the preparation */
// NONMATCHING: registers: the base keeps the loop in r13 and self in r15 (five saved registers) and ties
// the or of the generic loop's instruction to the count's part (`or ebx, eax`), this build to the base
// register's; the shape (the word load hoisted, each code with its own line call) is the base's
void FUN_00daf910(Compiler00dacb80 *self) /* derived name */
{
    Loop016bb0c0 *loop = self->funcState->loops.top;
    FUN_00dae7e0(self);
    patchToHere(self, loop->start);
    int end;
    if (loop->unknown10)
        end = FUN_00db1aa0(self, 0x7efffe00 | (loop->unknownc & 0xff), self->reporter->slot6());
    else
        FUN_00db1aa0(self, 0x1c000000 | ((loop->hidden << 8) & 0x1ff00) | (loop->unknownc & 0xff),
                     self->reporter->slot6());
    *self->funcState->unknownc20 = loop->unknown4;
    patchList(self, loop->unknown10 ? end : codeJump(self), loop->start + 1);
}

/* derived name: Lua's testTMode by the opcodes: whether an instruction is
 * a test, the jump after it taken by its result */
static inline bool testMode(u32 op)
{
    switch (op) {
    case 1:
    case 4:
    case 5:
    case 14:
    case 56:
    case 57:
    case 58:
    case 59:
    case 61:
        return true;
    default:
        return false;
    }
}

/* derived name: Lua's getjumpcontrol: the instruction that decides the
 * jump at pc, the test before it if there is one, else the jump itself (its
 * first byte, the A that invertjump flips) */
/* derived name: the instruction at pc of the function being compiled, as
 * instruction() finds it with its slot and page taken first */
static inline u32 *instructionAt(Compiler00dacb80 *self, u32 pc)
{
    const u32 slot = pc & 0xff;
    const u32 pageIndex = pc >> 8;
    FuncState00dacb80 *fs = self->funcState;
    if (fs->pc >> 8 == pageIndex)
        return &fs->currentPage->code[slot];
    CodePage00dacb80 *page = fs->firstPage;
    for (u32 i = 0; i < pageIndex; ++i)
        page = page->next;
    return &page->code[slot];
}

// NONMATCHING: 20/68, 279 bytes against 263 (round 1217S): testMode returning bool makes the switch
// SimplifyCFG's bitmap table (i1 results fit a register, SwitchToLookupTable), indexed from opcode 1
// with the base's mask 0x1780000000002019 and `dec ecx`. Left: the base computes the bit before the
// range check (`shr rdi, cl; and edi, 1; cmp ecx, 0x3c; ja; test rdi, rdi`: the lookup speculated
// into the range check's block, a `br (and)` split by the DAG); here the lookup stays in its own block
// after the check and the DAG folds it to `bt`; the walks' registers follow
u8 *FUN_00db1e60(Compiler00dacb80 *self, u32 pc)
{
    if (pc >= 1 && testMode(*instructionAt(self, pc - 1) >> 25))
        return reinterpret_cast<u8 *>(instructionAt(self, pc - 1));
    return reinterpret_cast<u8 *>(instructionAt(self, pc));
}

/* derived name: gives back the register a temporary value is in (Lua's
 * freeexp: kind 13 a value in a register, not a constant, above the active
 * locals) */
static inline void freeExpression(Compiler00dacb80 *self, Expression00dacb80 *e)
{
    if (e->kind == 13 && !(e->unknown8 & 0x100) && self->funcState->activeCount <= (u32)e->unknown8)
        --self->funcState->freeRegister;
}

/* derived names: a comparison coded (Lua's codecomp): both operands made
 * registers or constants, their registers given back, the operands swapped
 * for a false condition unless the opcode is 4 or 5 (the equalities), the
 * test coded (opcode, A the condition, B and C the operands) and a jump
 * after it; the first expression made the jump (kind 11) of a boolean
 * (type 1). Called by FUN_00da56c0 */
// NONMATCHING: registers (single file): the base keeps the opcode in r15d and the condition in r12d
// across both operands' calls and spills the first operand's register (`mov [rbp-0x38], eax`); this
// build spills the condition too and keeps the second operand in ebx; the selects (`and cl, al`, the
// three cmovs on it) and the word's or chain are the base's
void FUN_00db1090(Compiler00dacb80 *self, int op, int condition, Expression00dacb80 *left,
                  Expression00dacb80 *right) /* derived name */
{
    int o1 = FUN_00daadc0(self, left);
    int o2 = FUN_00daadc0(self, right);
    freeExpression(self, right);
    freeExpression(self, left);
    const bool swap = condition == 0 && (op & ~1) != 4;
    FUN_00db1aa0(self,
                 ((u32)op << 25) | ((u32)(swap ? 1 : condition) & 0xff) |
                     (((u32)(swap ? o2 : o1) << 17) & 0x3fe0000) |
                     (((u32)(swap ? o1 : o2) << 8) & 0x1ff00),
                 self->reporter->slot6());
    left->unknown8 = codeJump(self);
    left->kind = 11;
    left->type = 1;
}
