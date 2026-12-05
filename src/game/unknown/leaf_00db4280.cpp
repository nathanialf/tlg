/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_game_object013c8500.h"
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* derived names: an element of the stack below: a stack of 48-byte
 * elements in chunks of 32 (FUN_00db58ca: `mov dword [rbx+0x644], 0x20`)
 * and two fields cleared when it is pushed */
struct Item00db4280 {
    u8 unknown0[0x30];
};

struct Element00db4280 {
    ChunkStack<Item00db4280, 32> items; /* +0x0 */
    u64 unknown648;                     /* +0x648 */
    int unknown650;                     /* +0x650 */
};

/* derived names: the object FUN_00db4100's fourth argument points to: the
 * null-terminated list of names at +0x8 */
struct NameList00db4100 { /* derived name */
    u8 unknown0[0x8];
    const char **names; /* +0x8 */
};

/* derived names: the object at +0x10 of the class below, whose slot 9 gives
 * the record its member at +0x20 starts from; the other slots are not
 * traced */
struct Record00db4100; /* derived name */

class Source00db4100 /* derived name */
{
  public:
    virtual void slot0();             /* derived name; not traced */
    virtual void slot1();             /* derived name; not traced */
    virtual void slot2();             /* derived name; not traced */
    virtual void slot3();             /* derived name; not traced */
    virtual void slot4();             /* derived name; not traced */
    virtual void slot5();             /* derived name; not traced */
    virtual void slot6();             /* derived name; not traced */
    virtual void slot7();             /* derived name; not traced */
    virtual void slot8();             /* derived name; not traced */
    virtual Record00db4100 *record(); /* derived name: slot 9 */
};

class Object016bb578; /* derived name */

/* derived names: the base of the lookups whose vtables are at 0x16bc0a0 and
 * 0x16bc108 (FUN_00db4090's object): the state, the record and the entry
 * looked up lazily from the record's name, cleared by its constructor (the
 * zeros made before the derived vptr's address, 0xdb411e) */
class Lookup00db4090 /* derived name */
{
  public:
    explicit Lookup00db4090(HksState00dd1740 *state_) : state(state_), record(0), entry(0) {}

    virtual void slot0(); /* derived name; not traced */

    HksState00dd1740 *state; /* +0x8 */
    Record00db4100 *record;  /* +0x10 */
    void *entry;             /* +0x18 */
};

/* derived names: the class whose vtable is at 0x16bc108 (slot 2
 * FUN_013c83f0, slot 6 FUN_013c84a0): the lookup over the record its source
 * gives, and its owner */
class Object016bc108 : public Lookup00db4090 /* derived name */
{
  public:
    Object016bc108(HksState00dd1740 *state_, Source00db4100 *source) : Lookup00db4090(state_)
    {
        record = source->record();
    }

    virtual void slot0(); /* derived name; not traced */

    Object016bb578 *owner; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16bb578 (its constructor
 * FUN_00db4100): the state at +0x8, the source at +0x10, the member at
 * +0x20, the strings at +0x48 (their count at +0x50, each a pointer, from
 * the state's allocator with the tag 0x23) and a stack of 0x658-byte
 * elements at +0x60; the other fields and slots are not traced */
class Object016bb578 /* derived name */
{
  public:
    Object016bb578(HksState00dd1740 *state, void *unknown, const NameList00db4100 *list,
                   Source00db4100 *source);
    virtual ~Object016bb578();

  private:
    HksState00dd1740 *state;                 /* +0x8 */
    Source00db4100 *source;                  /* +0x10 */
    void *unknown18;                         /* +0x18 */
    Object016bc108 member20;                 /* +0x20 */
    Name016bb0c0 **strings;                  /* +0x48 */
    u64 stringCount;                         /* +0x50 */
    u64 unknown58;                           /* +0x58 */
    ChunkStack<Element00db4280, 4> elements; /* +0x60 */
};

/* FUN_00db4100: the member made from the source, then the names of the list
 * counted and each interned in the state's table of names */
Object016bb578::Object016bb578(HksState00dd1740 *state_, void *unknown,
                               const NameList00db4100 *list, Source00db4100 *source_)
    : state(state_), source(source_), unknown18(unknown), member20(state_, source_), strings(0),
      stringCount(0), unknown58(0), elements(state_)
{
    member20.owner = this;
    size_t count = 0;
    if (list->names)
        while (list->names[count])
            ++count;
    stringCount = count;
    if (count) {
        strings = static_cast<Name016bb0c0 **>(FUN_013bd790(state_, count * sizeof(void *), 0x23));
        for (size_t i = 0; i < count; ++i) {
            const char *name = list->names[i];
            size_t length = strlen(name);
            strings[i] = FUN_00dd0a60(&state_->allocator->names, state_, name, length);
        }
    }
}

// NONMATCHING: the walk of the elements: the base keeps a second copy of the element for the compare with
// the next free one (`mov rax, r12; cmp rax, [r13+0x19f8]`, and `xor eax, eax` beside the two zeros of the
// last chunk's arm), where the build compares the element itself (`cmp r12, [r13+0x19f8]`, the zeros set
// before the branch); the same residual in FUN_00da4250's three walks; the deleting destructor FUN_00db44f0
// is equal
Object016bb578::~Object016bb578()
{
    if (strings) {
        externalFree(state, strings, stringCount * sizeof(void *), 0x23);
        strings = 0;
    }
}
