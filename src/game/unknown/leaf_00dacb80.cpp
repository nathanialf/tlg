/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_game_scriptcode.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the jump-list code of the code generator, Object016bb0c0 of
 * tlg_game_scriptcode.h, whose vtable is at 0x16bb0c0 (home
 * BytecodeReader.cpp). Its instructions are kept in chunks of 256 words; an
 * instruction's word holds a jump offset in bits 8 to 24, biased by 0xffff,
 * with 0xffff (an offset of -1) ending a list, as Lua's luaK_concat, getjump
 * and fixjump. FUN_00dacb80 is called by FUN_00da53f0, FUN_00da56c0,
 * FUN_00da7a60, FUN_00daca10, FUN_00dae680 and FUN_00db00e0; FUN_00db00e0 is
 * slot 12 of the vtable at 0x16bb0c0 (its pointer at 0x16bb130). FUN_00dafb70
 * marks the label at pc and stores pc and slot 4 of the reporter in the record
 * at +0x1798 (a slot of the same vtable). FUN_00da7a00, slot 135 (its pointer
 * at 0x16bb508), takes the expression on top, pops it (FUN_013bdca0, the
 * stack's pop kept out of line), turns a kind of 1 into 3, passes the
 * expression to FUN_00da7a60 and stores its false jumps at +0x14 of the
 * loop on top. */
void FUN_013bdca0(void *field); /* derived name */

/* derived name: points the jump at pc to dest */
static void fixJump(Object016bb0c0 *self, ScriptFunction016bb0c0 *fs, int pc, int dest)
{
    u32 *word = &fs->code.at(pc);
    int offset = dest - (pc + 1);
    if (fabsf((float)offset) > 65535.0f)
        self->lexer->error("Control structure contains too many instructions.");
    *word = (*word & 0xfe0000ff) | (((u32)(offset + 0xffff) << 8) & 0x1ffff00);
}

void FUN_00dacb80(Object016bb0c0 *self, int *list, int jump) /* derived name */
{
    if (jump == -1)
        return;
    if (*list == -1) {
        *list = jump;
        return;
    }
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int pc = *list;
    int next;
    while ((next = jumpTarget(fs, pc)) != -1)
        pc = next;
    fixJump(self, fs, pc, jump);
}

int getLabel(Object016bb0c0 *self) /* derived name */
{
    self->functions.top->lastTarget = self->functions.top->code.count;
    return self->functions.top->code.count;
}

void FUN_00db00e0(Object016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int jump = fs->loops.top->unknown4;
    fs->lastTarget = fs->code.count;
    FUN_00dacb80(self, &self->functions.top->pendingJumps, jump);
    self->functions.top->loops.pop();
}

void FUN_00dafb70(Object016bb0c0 *self) /* derived name */
{
    self->functions.top->lastTarget = self->functions.top->code.count;
    self->functions.top->loops.top->start = self->functions.top->code.count;
    self->functions.top->loops.top->unknown4 = self->lexer->slot4();
}

/* derived name: slot 13 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb138): FUN_00dacb80 joins the jump at +0x8 of the record to the list
 * at +0x4, then FUN_00db00e0, slot 12 (its pointer at 0x16bb130) */
void FUN_00db0140(Object016bb0c0 *self) /* derived name */
{
    Loop016bb0c0 *block = self->functions.top->loops.top;
    FUN_00dacb80(self, &block->unknown4, block->start);
    FUN_00db00e0(self);
}

/* derived name: slot 15 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb148): FUN_00db00e0's body after a call of FUN_00dae7e0, with the
 * jump read from +0x14 of the record */
void FUN_00dafdc0(Object016bb0c0 *self) /* derived name */
{
    FUN_00dae7e0(self);
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int jump = fs->loops.top->unknown14;
    fs->lastTarget = fs->code.count;
    FUN_00dacb80(self, &self->functions.top->pendingJumps, jump);
    self->functions.top->loops.pop();
}

void FUN_00da7a00(Object016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Expression016bb0c0 *expression = fs->expressions.top;
    FUN_013bdca0(&fs->expressions);
    if (expression->kind == 1)
        expression->kind = 3;
    FUN_00da7a60(self, expression);
    self->functions.top->loops.top->unknown14 = expression->falseJumps;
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
void FUN_00daff40(Object016bb0c0 *self) /* derived name */
{
    FUN_00dacb80(self, &self->functions.top->loops.top->unknown4, codeJump(self));
    patchToHere(self, self->functions.top->loops.top->start);
}

void FUN_00db0010(Object016bb0c0 *self) /* derived name */
{
    FUN_00dacb80(self, &self->functions.top->loops.top->unknown4, codeJump(self));
    patchToHere(self, self->functions.top->loops.top->start);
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
void FUN_00da7a60(Object016bb0c0 *self, Expression016bb0c0 *expression) /* derived name */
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
        ScriptFunction016bb0c0 *fs = self->functions.top;
        int pending = fs->pendingJumps;
        fs->pendingJumps = -1;
        int coded = FUN_00db1aa0(self, 0x38fffe00, self->lexer->line());
        FUN_00dacb80(self, &coded, pending);
        jump = coded;
        break;
    }
    case 11: {
        u8 *control = FUN_00db1e60(self, expression->info);
        *control = !*control;
        jump = expression->info;
        break;
    }
    default:
        jump = FUN_00db1f70(self, expression, 0);
        break;
    }
    FUN_00dacb80(self, &expression->falseJumps, jump);
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int list = expression->trueJumps;
    fs->lastTarget = fs->code.count;
    FUN_00dacb80(self, &self->functions.top->pendingJumps, list);
    expression->trueJumps = -1;
}

/* derived name: patches a jump list to a target: to the pending list when
 * the target is the current pc, else FUN_00db1710 with no register (Lua's
 * luaK_patchlist) */
static inline void patchList(Object016bb0c0 *self, int list, int target)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    if (fs->code.count == (u32)target) {
        fs->lastTarget = fs->code.count;
        FUN_00dacb80(self, &self->functions.top->pendingJumps, list);
    } else {
        FUN_00db1710(self, list, target, 0xff, target);
    }
}

/* derived name: slot 19 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb168): a jump patched to the start at +0x8 of the record, the exits
 * at +0x4 of the record stored where the pointer at +0xc20 points */
void FUN_00dafcd0(Object016bb0c0 *self) /* derived name */
{
    int jump = codeJump(self);
    patchList(self, jump, self->functions.top->loops.top->start);
    *self->functions.top->lines.top = self->functions.top->loops.top->unknown4;
}

/* derived name: slot 43 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb228): a repeat loop's end (Lua's repeatstat after the condition):
 * with no upvalue in the block, the block left and the condition's exits
 * (+0x14 of the loop) patched to the loop's start (+0x4); with one, a break
 * when the condition holds (slot 73), the exits patched here, the block
 * left and a jump patched to the start; then the loop's block left and the
 * loop popped */
void FUN_00dae680(Object016bb0c0 *self) /* derived name */
{
    if (self->functions.top->scopes.top->upvalues) {
        self->breakStatement();
        patchToHere(self, self->functions.top->loops.top->unknown14);
        FUN_00dae7e0(self);
        patchList(self, codeJump(self), self->functions.top->loops.top->unknown4);
    } else {
        FUN_00dae7e0(self);
        Loop016bb0c0 *loop = self->functions.top->loops.top;
        patchList(self, loop->unknown14, loop->unknown4);
    }
    FUN_00dae7e0(self);
    self->functions.top->loops.pop();
}

/* derived name: the block before one in the stack of block records, the
 * last of the chunk before when it is a chunk's first, none past the first */
static inline void previousScope(ChunkStack<BlockScope016bb0c0, 16>::Chunk *&chunk,
                                 BlockScope016bb0c0 *&scope)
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
void Object016bb0c0::breakStatement()
{
    ScriptFunction016bb0c0 *fs = functions.top;
    ChunkStack<BlockScope016bb0c0, 16>::Chunk *chunk = fs->scopes.current;
    BlockScope016bb0c0 *scope = fs->scopes.top ? fs->scopes.free : 0;
    if (scope)
        previousScope(chunk, scope);
    int upvalues = 0;
    while (scope && !scope->breakable) {
        upvalues |= scope->upvalues;
        previousScope(chunk, scope);
    }
    if (!scope) {
        lexer->error("Break instruction not allowed: no enclosing loop to break.");
        return;
    }
    if (upvalues)
        FUN_00db1aa0(this, 0x82000000 | (scope->activeLocals & 0xff), lexer->line());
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
void FUN_00daf910(Object016bb0c0 *self) /* derived name */
{
    Loop016bb0c0 *loop = self->functions.top->loops.top;
    FUN_00dae7e0(self);
    patchToHere(self, loop->start);
    int end;
    if (loop->unknown10)
        end = FUN_00db1aa0(self, 0x7efffe00 | (loop->unknownc & 0xff), self->lexer->line());
    else
        FUN_00db1aa0(self, 0x1c000000 | ((loop->hidden << 8) & 0x1ff00) | (loop->unknownc & 0xff),
                     self->lexer->line());
    *self->functions.top->lines.top = loop->unknown4;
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
 * the code's at() finds it with its slot and chunk taken first */
static inline u32 *instructionAt(Object016bb0c0 *self, u32 pc)
{
    const u32 slot = pc & 0xff;
    const u32 chunkIndex = pc >> 8;
    ScriptFunction016bb0c0 *fs = self->functions.top;
    if (fs->code.count >> 8 == chunkIndex)
        return &fs->code.current->start[slot];
    ChunkStack<u32, 256>::Chunk *chunk = fs->code.first;
    for (u32 i = 0; i < chunkIndex; ++i)
        chunk = chunk->next;
    return &chunk->start[slot];
}

// NONMATCHING: 20/68, 279 bytes against 263 (round 1217S): testMode returning bool makes the switch
// SimplifyCFG's bitmap table (i1 results fit a register, SwitchToLookupTable), indexed from opcode 1
// with the base's mask 0x1780000000002019 and `dec ecx`. Left: the base computes the bit before the
// range check (`shr rdi, cl; and edi, 1; cmp ecx, 0x3c; ja; test rdi, rdi`: the lookup speculated
// into the range check's block, a `br (and)` split by the DAG); here the lookup stays in its own block
// after the check and the DAG folds it to `bt`; the walks' registers follow
u8 *FUN_00db1e60(Object016bb0c0 *self, u32 pc)
{
    if (pc >= 1 && testMode(*instructionAt(self, pc - 1) >> 25))
        return reinterpret_cast<u8 *>(instructionAt(self, pc - 1));
    return reinterpret_cast<u8 *>(instructionAt(self, pc));
}

/* derived name: Lua's patchtestreg: a test that sets a register (opcode
 * 0x3d) made to set reg, or, with no register or the one it tests, made a
 * plain test (opcode 1) of that register; false for any other instruction */
static inline bool patchTestRegister(Object016bb0c0 *self, int node, int reg)
{
    u32 *i = reinterpret_cast<u32 *>(FUN_00db1e60(self, node));
    if (*i >> 25 != 0x3d)
        return false;
    u32 b = (*i >> 17) & 0xff;
    if (reg != 0xff && reg != (int)b)
        *i = (*i & 0xffffff00) | (reg & 0xff);
    else
        *i = SCRIPT_ABC(1, b, 0, (*i >> 8) & 0xff);
    return true;
}

/* derived name: Lua's patchlistaux: each jump of a list pointed to target
 * when its test could set reg, else to defaultTarget */
void FUN_00db1710(Object016bb0c0 *self, int list, int target, int reg, int defaultTarget)
{
    while (list != -1) {
        int next = jumpTarget(self->functions.top, list);
        if (patchTestRegister(self, list, reg))
            fixJump(self, self->functions.top, list, target);
        else
            fixJump(self, self->functions.top, list, defaultTarget);
        list = next;
    }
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
void FUN_00db1090(Object016bb0c0 *self, int op, int condition, Expression016bb0c0 *left,
                  Expression016bb0c0 *right) /* derived name */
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
                 self->lexer->line());
    left->info = codeJump(self);
    left->kind = 11;
    left->type = 1;
}
