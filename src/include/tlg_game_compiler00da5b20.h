/* src/include/tlg_game_compiler00da5b20.h: the script compiler's stack of
 * expressions (game region; docs/TARGETS.md), pushed by the slots of the
 * vtable at 0x16bb0c0 in src/game/unknown/leaf_00da5b20.cpp and its copies.
 * Every name here is derived. */
#ifndef TLG_GAME_COMPILER00DA5B20_H
#define TLG_GAME_COMPILER00DA5B20_H

#include "tlg_game_chunkstack.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the script compiler's stack of 0x70-byte expressions in the
 * record its pointer at +0x7dc8 holds (the family of FUN_00dacb80, home
 * BytecodeReader.cpp; the expression on top at +0x16f0, as FUN_00da7a00
 * reads it): chunks of 0x380 bytes (eight expressions), each followed by its
 * start, the next chunk and the previous one, allocated from the pointer at
 * +0x1340 by FUN_013bd790 (size and an int tag 0x21), with the chunk in use
 * at +0x16e8, the next free expression at +0x16f8, the count at +0x1700 and
 * the capacity at +0x1704. */
struct ExpressionChunk00da5b20 { /* derived name */
    u8 expressions[0x380];
    u8 *start;                     /* +0x380 */
    ExpressionChunk00da5b20 *next; /* +0x388 */
    ExpressionChunk00da5b20 *prev; /* +0x390 */
};

/* derived names: a third stack, of 24-byte blocks (FUN_00daec00 and
 * FUN_00dafe20 push one), in chunks of four from the heap at +0x1708 of the
 * same record, kept as the expressions are: the chunk in use at +0x1790, the
 * block on top at +0x1798, the next free one at +0x17a0, the count at +0x17a8
 * and the capacity at +0x17ac */
struct Block00daec00 { /* derived name */
    int kind;          /* +0x0: 0 (FUN_00daec00) or 3 (FUN_00dafe20) */
    int unknown4;      /* +0x4 */
    u32 unknown8;
    u16 unknownc;  /* +0xc: the low word of the record's int at +0xc44 */
    int unknown10; /* +0x10 */
    int unknown14; /* +0x14 */
};

struct BlockChunk00daec00 { /* derived name */
    Block00daec00 blocks[4];
    Block00daec00 *start;     /* +0x60 */
    BlockChunk00daec00 *next; /* +0x68 */
    BlockChunk00daec00 *prev; /* +0x70 */
};

/* derived names: a block of the function's instructions (four bytes each,
 * 256 to a block), the instructions' address at +0x400 and the next block at
 * +0x408 (FUN_00da77f0) */
struct CodeBlock00da77f0 { /* derived name */
    u32 instructions[0x100];
    u32 *code;               /* +0x400 */
    CodeBlock00da77f0 *next; /* +0x408 */
};

/* derived names: an entry of the opcodes' table D_598aa20 (0x30 bytes, by
 * an instruction's top seven bits): an int at +0x4 (FUN_00dacf00 makes a call
 * a tail call only when it is zero) and the operands' mode at +0xc
 * (FUN_00da77f0) */
struct OpInfo00da77f0 { /* derived name */
    /* +0x0, derived name: the opcode an entry stands for, what FUN_00df0950
     * sets an instruction to when it specialises it */
    int opcode;
    int unknown4; /* +0x4 */
    u8 unknown8[0x4];
    int mode; /* +0xc */
    u8 unknown10[0x10];
    /* +0x20 to +0x28, derived names (FUN_00df0950): non-zero when the
     * instruction's result may be read by the next one in place, how the
     * specialised form's operand must match the one before (1 its A, 2 its
     * B) and the entry of the specialised form (92 for none) */
    int unknown20;
    int unknown24;
    u32 unknown28;
    u8 unknown2c[0x4];
};

extern OpInfo00da77f0 D_598aa20[];

struct FuncState00da5b20 { /* derived name */
    u8 unknown0[0x7c8];
    /* +0x7c8 to +0x7e8, derived names: the first and the last block of the
     * instructions and the count of instructions (FUN_00da77f0) */
    CodeBlock00da77f0 *firstBlock;
    CodeBlock00da77f0 *lastBlock;
    u8 unknown7d8[0x10];
    u32 pc;
    u8 unknown7ec[0x458];
    int unknownc44; /* +0xc44: FUN_00daa830 copies it, FUN_00daec00 its low word */
    u8 unknownc48[0x6f8];
    lua_State *heap; /* +0x1340 */
    u8 unknown1348[0x3a0];
    ExpressionChunk00da5b20 *chunk; /* +0x16e8 */
    u8 *top;                        /* +0x16f0 */
    u8 *free;                       /* +0x16f8 */
    u32 count;                      /* +0x1700 */
    u32 capacity;                   /* +0x1704 */
    lua_State *blockHeap;           /* +0x1708: the heap of the blocks' chunks */
    u8 unknown1710[0x80];
    BlockChunk00daec00 *blockChunk; /* +0x1790 */
    Block00daec00 *blockTop;        /* +0x1798 */
    Block00daec00 *blockFree;       /* +0x17a0 */
    u32 blockCount;                 /* +0x17a8 */
    u32 blockCapacity;              /* +0x17ac */
    int unknown17b0;                /* +0x17b0: cleared by FUN_00dad190 */
};

/* derived names: the token the source at +0x10 returns from its slot 8:
 * its type, then the 12 bytes the slots of 0x16bb0c0 from 153 copy after it
 * (`mov rax, [token+4]; mov edx, [token+0xc]`) */
struct TokenValue016bb0c0 { /* derived name */
    int unknown0;
    int unknown4;
    int unknown8;
};

struct Token016bb0c0 {        /* derived name */
    int type;                 /* +0x0 */
    TokenValue016bb0c0 value; /* +0x4 */
};

/* derived names: the object a source's slot 9 returns, which the lookup
 * below starts from; not traced */
struct Record00db4100; /* derived name */

struct HksString;

/* derived names: the compiler's source at +0x10: slots 4 and 6 return the
 * ints the events record (slot 4 the line a syntax error names,
 * FUN_00db3930), slot 5 the chunk's name as a VM string (FUN_013c8440: the
 * record's name interned on first use), slot 8 the current token, slot 9
 * the record the recorder's replay source starts from (FUN_00db4100), slot
 * 10 pushes a token's text (FUN_00db4540); the other slots and the class
 * are not traced */
class Source016bb0c0 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual int slot4();
    virtual const HksString *chunkName(); /* derived name: slot 5 */
    virtual int slot6();
    virtual void slot7();
    virtual const Token016bb0c0 *slot8();
    virtual Record00db4100 *record();                       /* derived name: slot 9 */
    virtual void pushTokenText(const Token016bb0c0 *token); /* derived name: slot 10 */
};

/* derived names: the compiler's listener at +0x18: slot 153 + k of
 * 0x16bb0c0 passes event k on to its slot 2 + k (`call [rax + 0x10 + 8k]`),
 * after its destructors in slots 0 and 1. From slot 287 of 0x16bb0c0 the
 * kinds leave the slots' order (slots 287 to 290 record kinds 141 to 144,
 * slots 291 to 297 kinds 134 to 140) while the listener's slot stays the
 * compiler's less 151 (slots 292, 295 and 297 call its slots 141, 144 and
 * 146; the others there pass arguments and are not traced): the events are
 * named by kind and declared in slot order */
class Listener016bb0c0 /* derived name */
{
  public:
    virtual ~Listener016bb0c0();
    virtual void event0();
    virtual void event1();
    virtual void event2(int argument);
    virtual void event3();
    virtual void event4();
    virtual void event5();
    virtual void event6();
    virtual void event7();
    virtual void event8();
    virtual void event9();
    virtual void event10();
    virtual void event11();
    virtual void event12();
    virtual void event13();
    virtual void event14();
    virtual void event15();
    virtual void event16();
    virtual void event17();
    virtual void event18();
    virtual void event19();
    virtual void event20();
    virtual void event21();
    virtual void event22();
    virtual void event23(int argument);
    virtual void event24();
    virtual void event25(u64 argument);
    virtual void event26();
    virtual void event27();
    virtual void event28();
    virtual void event29();
    virtual void event30();
    virtual void event31();
    virtual void event32();
    virtual void event33();
    virtual void event34();
    virtual void event35();
    virtual void event36();
    virtual void event37(u64 argument);
    virtual void event38();
    virtual void event39(int argument);
    virtual void event40();
    virtual void event41();
    virtual void event42();
    virtual void event43();
    virtual void event44();
    virtual void event45();
    virtual void event46();
    virtual void event47(int argument);
    virtual void event48(u64 argument);
    virtual void event49(u64 argument);
    virtual void event50(u64 argument);
    virtual void event51();
    virtual void event52();
    virtual void event53(u64 argument);
    virtual void event54();
    virtual void event55();
    virtual void event56();
    virtual void event57();
    virtual void event58();
    virtual void event59();
    virtual void event60(u64 argument);
    virtual void event61();
    virtual void event62();
    virtual void event63();
    virtual void event64(u64 argument);
    virtual void event65();
    virtual void event66(int argument);
    virtual void event67();
    virtual void event68();
    virtual void event69();
    virtual void event70(int argument);
    virtual void event71();
    virtual void event72();
    virtual void event73();
    virtual void event74(u64 argument);
    virtual void event75();
    virtual void event76(u64 argument);
    virtual void event77();
    virtual void event78();
    virtual void event79();
    virtual void event80(int argument);
    virtual void event81();
    virtual void event82();
    virtual void event83(u64 argument);
    virtual void event84();
    virtual void event85();
    virtual void event86(int argument, int argument2);
    virtual void event87();
    virtual void event88();
    virtual void event89();
    virtual void event90();
    virtual void event91();
    virtual void event92();
    virtual void event93();
    virtual void event94();
    virtual void event95();
    virtual void event96(u64 argument);
    virtual void event97();
    virtual void event98();
    virtual void event99();
    virtual void event100(float argument);
    virtual void event101(u64 argument);
    virtual void event102(u64 argument, int argument2);
    virtual void event103();
    virtual void event104();
    virtual void event105();
    virtual void event106();
    virtual void event107();
    virtual void event108();
    virtual void event109();
    virtual void event110();
    virtual void event111(int argument);
    virtual void event112(int argument);
    virtual void event113(int argument);
    virtual void event114(int argument);
    virtual void event115();
    virtual void event116();
    virtual void event117();
    virtual void event118();
    virtual void event119();
    virtual void event120(u64 argument);
    virtual void event121(int argument);
    virtual void event122(int argument);
    virtual void event123();
    virtual void event124();
    virtual void event125();
    virtual void event126(int argument);
    virtual void event127();
    virtual void event128();
    virtual void event129();
    virtual void event130();
    virtual void event131();
    virtual void event132();
    virtual void event133();
    virtual void event141(u64 argument, u64 argument2);
    virtual void event142(u64 argument, u64 argument2);
    virtual void event143(u64 argument, u64 argument2);
    virtual void event144(u64 argument, u64 argument2);
    virtual void event134(u64 argument);
    virtual void event135();
    virtual void event136(u64 argument);
    virtual void event137(u64 argument, u64 argument2);
    virtual void event138();
    virtual void event139(u64 argument);
    virtual void event140();
    virtual void slot147();
    /* derived name: the source the listener reads from (FUN_00db4b00 sets
     * the recorder's replaying source at +0x20 before it passes a log on
     * and the recorder's own source after) */
    virtual void setSource(Source016bb0c0 *source);
};

/* derived names: the 0x30-byte event the slots of 0x16bb0c0 from 153 pass
 * by value to FUN_00db5690 (which copies it into its log, its kinds 0x7f
 * and 0x80 handled apart): the event's kind (the slot's number less 153
 * below slot 287; the slots from 287 record kinds out of that order),
 * the two ints of the source's slots 4 and 6, the current token's type, then
 * its value: the token's value and the event's arguments (from +0x20: an
 * int, a float, a 64-bit value or two of them for the 39 slots that pass
 * arguments on, recordEvent;
 * the event without arguments copies all 28 bytes of the value from a
 * local: `vmovups` from [rbp-0x50] and [rbp-0x44]) */
struct EventValue016bb0c0 {        /* derived name */
    TokenValue016bb0c0 tokenValue; /* +0x0 */
    int arguments[4];              /* +0xc */
};

struct Event016bb0c0 {        /* derived name */
    int kind;                 /* +0x0 */
    int unknown4;             /* +0x4: the source's slot 4 */
    int unknown8;             /* +0x8: the source's slot 6 */
    int unknownc;             /* +0xc: not written by the events seen */
    int tokenType;            /* +0x10 */
    EventValue016bb0c0 value; /* +0x14 */

    Event016bb0c0() {}

    /* derived name: the event of a kind with the source's two ints, the
     * token's type and value and one int argument */
    Event016bb0c0(int kind, int unknown4, int unknown8, int tokenType,
                  const TokenValue016bb0c0 &tokenValue, int argument)
        : kind(kind), unknown4(unknown4), unknown8(unknown8), tokenType(tokenType)
    {
        value.tokenValue = tokenValue;
        value.arguments[0] = argument;
    }

    /* derived name: the same with a 64-bit argument over the first two ints
     * (`mov [rbp-0x40], r14`) */
    Event016bb0c0(int kind, int unknown4, int unknown8, int tokenType,
                  const TokenValue016bb0c0 &tokenValue, u64 argument)
        : kind(kind), unknown4(unknown4), unknown8(unknown8), tokenType(tokenType)
    {
        value.tokenValue = tokenValue;
        *reinterpret_cast<u64 *>(value.arguments) = argument;
    }

    /* derived name: the same with a float argument (`vmovss [rbp-0x40]`) */
    Event016bb0c0(int kind, int unknown4, int unknown8, int tokenType,
                  const TokenValue016bb0c0 &tokenValue, float argument)
        : kind(kind), unknown4(unknown4), unknown8(unknown8), tokenType(tokenType)
    {
        value.tokenValue = tokenValue;
        *reinterpret_cast<float *>(value.arguments) = argument;
    }

    /* derived name: the same with two int arguments */
    Event016bb0c0(int kind, int unknown4, int unknown8, int tokenType,
                  const TokenValue016bb0c0 &tokenValue, int argument, int argument2)
        : kind(kind), unknown4(unknown4), unknown8(unknown8), tokenType(tokenType)
    {
        value.tokenValue = tokenValue;
        value.arguments[0] = argument;
        value.arguments[1] = argument2;
    }

    /* derived name: the same with a 64-bit argument and an int after it */
    Event016bb0c0(int kind, int unknown4, int unknown8, int tokenType,
                  const TokenValue016bb0c0 &tokenValue, u64 argument, int argument2)
        : kind(kind), unknown4(unknown4), unknown8(unknown8), tokenType(tokenType)
    {
        value.tokenValue = tokenValue;
        *reinterpret_cast<u64 *>(value.arguments) = argument;
        value.arguments[2] = argument2;
    }

    /* derived name: the same with two 64-bit arguments */
    Event016bb0c0(int kind, int unknown4, int unknown8, int tokenType,
                  const TokenValue016bb0c0 &tokenValue, u64 argument, u64 argument2)
        : kind(kind), unknown4(unknown4), unknown8(unknown8), tokenType(tokenType)
    {
        value.tokenValue = tokenValue;
        *reinterpret_cast<u64 *>(value.arguments) = argument;
        *reinterpret_cast<u64 *>(value.arguments + 2) = argument2;
    }
};

/* derived names: a log of events, an element of the recorder's stack: the
 * events in chunks of 32 (each 0x30 bytes), the count of events still to
 * come before the log is closed (FUN_00db5690 counts it down; 0x80 events
 * do not count) and the state FUN_00db47a0 keeps */
struct EventLog016bb578 {                 /* derived name */
    ChunkStack<Event016bb0c0, 32> events; /* +0x0 */
    u64 pending;                          /* +0x648 */
    int state;                            /* +0x650 */

    /* derived name: a log opened with its first event (FUN_00db5690) */
    EventLog016bb578(lua_State *heap, const Event016bb0c0 &first)
        : events(heap), pending(0), state(0)
    {
        events.push(first);
    }
};

/* derived names: the list FUN_00db4100 is given (its fourth argument,
 * counting the object): the null-terminated list of names at +0x8 */
struct NameList00db4100 { /* derived name */
    u8 unknown0[0x8];
    const char **names; /* +0x8 */
};

class Object016bb578; /* derived name */

/* derived names: the base of the sources whose vtables are at 0x16bc0a0 and
 * 0x16bc108 (FUN_00db4090's object; both tables keep the source's eleven
 * slots): the state, the record and the entry looked up lazily from the
 * record's name, cleared by its constructor (the zeros made before the
 * derived vptr's address, 0xdb411e) */
class Lookup00db4090 : public Source016bb0c0 /* derived name */
{
  public:
    explicit Lookup00db4090(lua_State *state_) : state(state_), record(0), entry(0) {}

    virtual void slot0(); /* derived name; not traced */

    lua_State *state;       /* +0x8 */
    Record00db4100 *record; /* +0x10 */
    void *entry;            /* +0x18 */
};

/* derived names: the class whose vtable is at 0x16bc108 (slot 2
 * FUN_013c83f0, slot 6 FUN_013c84a0): the source the recorder hands its
 * listener while it passes a log on (+0x20 of the recorder, FUN_00db4b00):
 * slots 4, 6 and 8 read the recorder's event being passed on through the
 * owner (FUN_013c8430, FUN_013c84a0, FUN_013c84b0: [[this+0x20]+0x58]),
 * over the record its source gives */
class Object016bc108 : public Lookup00db4090 /* derived name */
{
  public:
    Object016bc108(lua_State *state_, Source016bb0c0 *source) : Lookup00db4090(state_)
    {
        record = source->record();
    }

    virtual void slot0(); /* derived name; not traced */

    Object016bb578 *owner; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16bb578 (its constructor
 * FUN_00db4100), right after the compiler's in 0x16bb0c0: the slots of
 * 0x16bb0c0 from 153 are its slots from 0 (its destructors FUN_00db4280 and
 * FUN_00db44f0), written as functions of a `self`. It records the parser's
 * events into logs kept on a stack (0x7f opens one, 0x80 closes a level)
 * and passes them on to the listener at +0x18 (FUN_00db4b00); the state at
 * +0x8, the source at +0x10, the strings at +0x48 (their count at +0x50,
 * each a name from the state's table, the array from its allocator with the
 * tag 0x23), the event being passed on at +0x58 */
class Object016bb578 /* derived name */
{
  public:
    Object016bb578(lua_State *state, Listener016bb0c0 *listener, const NameList00db4100 *list,
                   Source016bb0c0 *source);
    virtual ~Object016bb578();

    lua_State *state;                        /* +0x8 */
    Source016bb0c0 *source;                  /* +0x10 */
    Listener016bb0c0 *listener;              /* +0x18 */
    Object016bc108 replaySource;             /* +0x20 */
    HksString **strings;                     /* +0x48 */
    u64 stringCount;                         /* +0x50 */
    Event016bb0c0 *replaying;                /* +0x58 */
    ChunkStack<EventLog016bb578, 4, 1> logs; /* +0x60 */
};

/* derived name: records the event; the slots of 0x16bb0c0 from 153 pass it
 * on to the listener when this returns nonzero (`test eax, eax`) */
int FUN_00db5690(Object016bb578 *self, Event016bb0c0 event);

/* derived names: a second stack of the compiler, of 16-byte entries (a
 * pointer and an int: FUN_00dadfd0 pushes one), in chunks of four from the
 * heap at +0x4d0, kept as the expressions are (pushExpression) */
struct Entry00dadfd0 { /* derived name */
    void *value;       /* +0x0 */
    int unknown8;      /* +0x8 */
};

struct EntryChunk00dadfd0 { /* derived name */
    Entry00dadfd0 entries[4];
    Entry00dadfd0 *start;     /* +0x40 */
    EntryChunk00dadfd0 *next; /* +0x48 */
    EntryChunk00dadfd0 *prev; /* +0x50 */
};

/* derived name: the record at +0x4b8 of the compiler, whose int at +0x84
 * FUN_00daa830 sets */
struct Record00daa830 { /* derived name */
    u8 unknown0[0x84];
    int unknown84; /* +0x84 */
};

struct Compiler00da5b20 { /* derived name */
    u8 unknown0[0x10];
    Source016bb0c0 *source;     /* +0x10 */
    Listener016bb0c0 *listener; /* +0x18 */
    u8 unknown20[0x498];
    Record00daa830 *record4b8; /* +0x4b8 */
    u8 unknown4c0[0x10];
    void *heap4d0; /* +0x4d0: the heap of the entries' chunks */
    u8 unknown4d8[0x60];
    EntryChunk00dadfd0 *entryChunk; /* +0x538: the chunk in use */
    Entry00dadfd0 *entryTop;        /* +0x540 */
    Entry00dadfd0 *entryFree;       /* +0x548 */
    u32 entryCount;                 /* +0x550 */
    u32 entryCapacity;              /* +0x554 */
    u8 unknown558[0x7870];
    FuncState00da5b20 *funcState; /* +0x7dc8 */
};

/* derived name: records the event of a kind with the source's two ints, its
 * current token and one int argument (FUN_00db5690), returning what that
 * returns; defined once (leaf_00da5b20.cpp) for the 39 slots of 0x16bb0c0
 * that pass arguments on. The executable keeps no copy: the link inlines
 * it at every slot, after each slot's own optimisation has marked the
 * listener's call a tail call (the base's `jmp rax`; an event built in the
 * slot itself is passed byval, which TailRecursionElimination counts as an
 * escape, and the slots without an argument call) */
int recordEvent(Object016bb578 *self, int kind, int argument);
int recordEvent(Object016bb578 *self, int kind,
                u64 argument); /* derived name: the same with a 64-bit argument */
/* derived names: the same with a float, two ints, a 64-bit value and an int,
 * or two 64-bit values (the eight slots that pass those on) */
int recordEvent(Object016bb578 *self, int kind, float argument);
int recordEvent(Object016bb578 *self, int kind, int argument, int argument2);
int recordEvent(Object016bb578 *self, int kind, u64 argument, int argument2);
int recordEvent(Object016bb578 *self, int kind, u64 argument, u64 argument2);

void *FUN_013bd790(lua_State *s, size_t size, int kind); /* derived name */

/* derived name: pushes an expression of 0x70 bytes, the next free one
 * moving to the next chunk (allocated and linked after the one in use when
 * there is none) when the chunk is full */
static inline void pushExpression(FuncState00da5b20 *fs)
{
    fs->top = fs->free;
    fs->free += 0x70;
    ExpressionChunk00da5b20 *chunk = fs->chunk;
    if (fs->free >= chunk->start + sizeof(chunk->expressions)) {
        if (chunk->next) {
            fs->chunk = chunk->next;
        } else {
            ExpressionChunk00da5b20 *added = static_cast<ExpressionChunk00da5b20 *>(
                FUN_013bd790(fs->heap, sizeof(ExpressionChunk00da5b20), 0x21));
            ExpressionChunk00da5b20 *last = fs->chunk;
            added->start = added->expressions;
            added->next = 0;
            added->prev = last;
            last->next = added;
            fs->chunk = added;
            fs->capacity += 8;
        }
        fs->free = fs->chunk->start;
    }
    ++fs->count;
}

/* derived name: pushes a block, the next free one moving to the next chunk
 * (allocated and linked after the one in use when there is none) when the
 * chunk is full; returns the block pushed */
static inline Block00daec00 *pushBlock(FuncState00da5b20 *fs)
{
    Block00daec00 *block = fs->blockFree;
    fs->blockTop = block;
    fs->blockFree = block + 1;
    BlockChunk00daec00 *chunk = fs->blockChunk;
    if (fs->blockFree >= chunk->start + 4) {
        if (chunk->next) {
            fs->blockChunk = chunk->next;
        } else {
            BlockChunk00daec00 *added = static_cast<BlockChunk00daec00 *>(
                FUN_013bd790(fs->blockHeap, sizeof(BlockChunk00daec00), 0x21));
            BlockChunk00daec00 *last = fs->blockChunk;
            added->start = added->blocks;
            added->next = 0;
            added->prev = last;
            last->next = added;
            fs->blockChunk = added;
            fs->blockCapacity += 4;
        }
        fs->blockFree = fs->blockChunk->start;
    }
    ++fs->blockCount;
    return block;
}

#endif
