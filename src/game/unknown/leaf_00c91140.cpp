/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_words00c90d90.h"
#include "tlg_hks.h"
#include "tlg_hks_gameapi.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: a reader of one argument of the frame (as
 * leaf_003e7260.cpp's): the state, a null pointer, the argument as an index
 * from the top and two ints cleared. 0x20 bytes. For a property's value
 * (FUN_013ca090 hands FUN_00c8bd40 its reader) the pointer is the property
 * stored to (its class name read at +0x18: `mov rcx, [r13+8]; mov ecx,
 * [rcx+0x18]`) and the ints the operation and the element, as
 * tlg_game_property00e78f90.h's ArgumentReader00c91760 holds them. */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), property(0), operation(0), element(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state;                 /* +0x0 */
    const Property00e78f90 *property; /* +0x8 */
    int index;                        /* +0x10 */
    int operation;                    /* +0x14 */
    int element;                      /* +0x18 */
};

/* derived names: reads the reader's argument as a Name into `name`: nil
 * empties it, a number is named by its "%g" text, a string is interned, and
 * a user value (full or light) holding an object handle gives the object's
 * own name. Any other type leaves the name as it is. 86 calls in 65
 * functions, each with a reader of its frame and a Name of its own (0x641e40).
 * The text is a temporary (the frame keeps it apart from the string's
 * HashedString: 0x1020 bytes); the user value's cases tested light first */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name)
{
    HksObject *value;
    if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
        return;
    int type = value->type & 0xf;
    if (type == 9 || type == 10)
        type = 6;
    switch (type) {
    case 0:
        name->release();
        break;
    case 3: {
        lua_State *state = reader->state;
        float number = indexToHksObjectUnchecked(state, reader->index, &value)
                           ? 0
                           : FUN_00db6f40(state, value);
        *name = Name(String01331840("%g", number));
        break;
    }
    case 4:
        *name = nameArgument(reader->state, reader->index);
        break;
    case 7: {
        if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
            return;
        const PropertyHandle00c91760 *pair;
        switch (value->type & 0xf) {
        case 7:
            pair = reinterpret_cast<const PropertyHandle00c91760 *>(
                static_cast<HksUserdata *>(value->value.pointer) + 1);
            break;
        case 2:
            pair = static_cast<const PropertyHandle00c91760 *>(value->value.pointer);
            if (!pair)
                return;
            break;
        default:
            return;
        }
        *name = pair->object->name;
        break;
    }
    }
}

/* hks_obj_next (the name from its assertion messages; leaf_00db9700.cpp) */
void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* derived name: the game's kind of a script value by its type (as
 * func_008ed750.cpp's: nil 0, boolean 1, light userdata 6, number 2, string
 * 3, table 4, function 5, userdata 7, thread 8); -1 for anything else. Read
 * out of line: the link inlines it at its calls and the executable keeps no
 * copy of it (FUN_01348360: the lookup compared with 4 folded to
 * `cmp eax, 8; ja` then `cmp eax, 5` at 0x1348466) */
int scriptKind(int type)
{
    switch (type) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 6;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 7;
    case 8:
        return 8;
    default:
        return -1;
    }
}

/* derived name: Lua's lua_next without its assertions (hksi_lua_next,
 * FUN_013bcf40, holds the state's assertion and is priced 340 at the link,
 * over its threshold of 175), read out of line as scriptKind: the key on the stack's top replaced by the next key of the
 * table at an index and its value pushed (1), or popped past the last entry
 * (0). Stage 1 sees a call, so a loop over it is rotated there (FUN_01348360:
 * the first call before the loop, 0x13485d2, the next one at its end,
 * 0x1348771) */
int nextEntryAt(lua_State *s, int index)
{
    HksObject *table;
    if (index > LUA_REGISTRYINDEX)
        table = index > 0 ? s->base + index - 1 : s->top + index;
    else if (index == LUA_REGISTRYINDEX)
        table = &s->global->registry;
    else if (index == LUA_GLOBALSINDEX)
        table = &s->globalTable;
    else {
        HksObject *base = s->base;
        if (index == LUA_ENVIRONINDEX) {
            s->environment.value.pointer =
                static_cast<HksCClosure *>(base[-1].value.pointer)->environment;
            s->environment.type = 5;
            table = &s->environment;
        } else {
            table = static_cast<HksCClosure *>(base[-1].value.pointer)->upvalues +
                    (LUA_GLOBALSINDEX - index - 1);
        }
    }
    HksObject *key = s->top - 1;
    FUN_00db9700(s, table, key, s->top);
    s->top = key + 2;
    if ((key->type & 0xf) == 0) {
        s->top = key;
        return 0;
    }
    return 1;
}

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived names: FUN_013493e0's operation over an array of counted
 * references (a jump table of seven at 0x1559904): -3 empties it, -2
 * removes the first element equal to the reference, -1 the element at the
 * index, 0 assigns the reference to the element at the index, 1 inserts it
 * at the index (appended at the count), 2 appends it, 3 appends it unless
 * an element equals it. An index outside the array changes nothing. The
 * base inlines every member (no call but the allocator's slots, memmove and
 * the release's FUN_00c14bc0). FUN_00c8bd40 and FUN_013a6f60 call it. It is
 * defined in this unit: FUN_00c8bd40 releases its temporary after the call
 * with no second load of it (0xc8beeb), the reference known only read here
 * at the unit stage */
// NONMATCHING: module-only, and its push holds FUN_00b16e40's push out of line (round 1496D). The base
// inlines push here (no call to 0xb16e40), but this second user of Array05943280::push keeps one shared
// out-of-line instance in the module: in a mini with func_00503fb0.cpp, func_00c14bc0.cpp, leaf_0138e360.cpp,
// leaf_00c7aac0.cpp and leaf_00b16e40.cpp, FUN_00b16e40 is a 5-byte jump (base 192 bytes) and this body 106/382,
// 1311 bytes for 1509 (without leaf_00b16e40.cpp it was 382/382). Round 1500D: with leaf_00b16e40.cpp as push's
// explicit instantiation and leaf_013907f0.cpp calling it, FUN_00b16e40 is equal at 192 and this body is still
// 106/382, 1311 bytes (push called). Round 1504D: case 3 as addUnique() (its own append, no push call) in the
// same mini is 64/384, 1517 bytes: the count is then not held in r13 from the entry (sunk into the dispatch,
// eax), so contains() and push() inlined (382/382 with push's only user) stays the base's source; what makes
// the base inline push here and keep FUN_00b16e40's calls elsewhere (no last-call bonus: 3.7.1's
// InlineCost.cpp:1114 gives it to local functions only) is the open question
void FUN_013ab5f0(Object0134f620 *values, const Ref00503fb0<Object016b9108> &value, int operation,
                  int index)
{
    const int count = values->size();
    switch (operation) {
    case -3:
        values->clear(0);
        break;
    case -2: {
        const int found = values->indexOf(value);
        if (found >= 0)
            values->removeAt(found);
        break;
    }
    case -1:
        if (index >= 0 && index < count)
            values->removeAt(index);
        break;
    case 0:
        if (index >= 0 && index < count)
            values->at(index) = value;
        break;
    case 1:
        values->insert(index, value);
        break;
    case 2:
        values->add(value);
        break;
    case 3:
        if (!values->contains(value))
            values->push(value);
        break;
    }
}

/* derived names: reads the reader's argument into the property's array of
 * counted references (the reader holding the operation and the element): an
 * object, read starting from the element at `element` for the operation 0,
 * of the property's class or one derived from it, changes the array by the
 * operation (FUN_013ab5f0); with no object, a table read with an operation
 * above 0 appends each value under a number key that is an object of that
 * class. In this unit: nextEntryAt is inlined at the unit stage (its loop
 * is not rotated, the lookup at its head once, 0xc8c049) and the table's
 * type is compared with 5 itself (`cmp eax, 5` before the 9 and 10 test,
 * no scriptKind range check) */
// NONMATCHING: module-only, one instruction (rounds 1471D, 1483D). In a mini with func_00503fb0.cpp,
// func_00c14bc0.cpp, leaf_0138e360.cpp and leaf_00c7aac0.cpp: 1360 bytes for 1360, every instruction the base's but
// the release after FUN_013ab5f0, whose dead-mark test reads `[r15+8]` where the base reads `[rbx]` (the address
// formed before the call; the loop's release after add() has it). FUN_013ab5f0's body must be in the module: with
// it the release reads no second copy of the temporary (its parameter read only), without it 1377 bytes. Defining
// FUN_013ab5f0 in this unit (round 1483D) left the one instruction as it was
void FUN_00c8bd40(ArgumentReader00c8c290 *reader, Object0134f620 *values)
{
    Object016b9108 *object =
        reader->operation == 0 && reader->element >= 0 && reader->element < (int)values->size()
            ? Ref00503fb0<Object016b9108>(values->at(reader->element)).get()
            : 0;
    FUN_00c8c290(reader, &object);
    if (object) {
        if (object->isKindOf(D_5945a38->type(reader->property->className)))
            FUN_013ab5f0(values, Ref00503fb0<Object016b9108>(object), reader->operation,
                         reader->element);
        return;
    }
    if (typeAtUnchecked(reader->state, reader->index) != 5 || reader->operation <= 0)
        return;
    pushNil(reader->state);
    while (nextEntryAt(reader->state, reader->index - 1)) {
        HksObject *key;
        if (!indexToHksObjectUnchecked(reader->state, -2, &key) &&
            FUN_00db70c0(reader->state, key)) {
            Object016b9108 *read = 0;
            FUN_00c8c290(reader, &read);
            if (read && read->isKindOf(D_5945a38->type(reader->property->className)))
                values->add(Ref00503fb0<Object016b9108>(read));
        }
        pop(reader->state, 1);
    }
}

extern const char
    D_151e502; /* derived name: the key of the table of user values (leaf_00c89360.cpp) */
extern const char D_151e534; /* derived name: the key of a second table of the registry's */

/* derived name: Lua's lua_pushlightuserdata (leaf_00c89360.cpp's) */
static inline void pushLightUserdata(lua_State *state, const void *pointer)
{
    HksObject *top = state->top;
    top->value.pointer = const_cast<void *>(pointer);
    top->type = 2;
    state->top = top + 1;
}

/* derived name: the key on the stack's top replaced by the value a table
 * holds at it (FUN_00db7fd0), type and value by field (leaf_00c89360.cpp's) */
static inline void getTableValue(lua_State *state, const HksObject &table)
{
    HksObject result = FUN_00db7fd0(state, table.type, table.value.pointer, state->top - 1);
    HksObject *slot = state->top - 1;
    slot->type = result.type;
    slot->value = result.value;
}

/* derived name: Lua's lua_type(state, -1): the tag of the value on the
 * stack's top, -1 for an empty frame */
static inline int topType(lua_State *state)
{
    const HksObject *value = state->top - 1;
    return value >= state->base ? value->type & 0xf : -1;
}

/* derived name: whether the value on the stack's top is a table or a
 * structure (tags 5 and 12) */
static inline bool topIsTable(lua_State *state)
{
    const int type = topType(state);
    return type == 5 || type == 12;
}

/* derived name: Lua's lua_touserdata(state, -1): a light user value (2) as it
 * is, a full one's (7) data past its block, else null; the index made an
 * address first, null for an empty frame, as topPointer() has it (0xc8b4f5:
 * `cmovb rax, rcx`, then 2 tested first) */
static inline void *topUserdata(lua_State *state)
{
    const HksObject *value = state->top - 1;
    if (!(value >= state->base))
        value = 0;
    if (!value)
        return 0;
    switch (value->type & 0xf) {
    case 2:
        return value->value.pointer;
    case 7:
        return static_cast<HksUserdata *>(value->value.pointer) + 1;
    default:
        return 0;
    }
}

/* derived name: Lua's lua_settop (leaf_00ad11a0.cpp's): nil pushed up to the
 * frame's base plus the index, which becomes the top; a negative index
 * counts from the top */
static inline void setTopAt(lua_State *state, int index)
{
    HksObject *top = state->top;
    if (index >= 0) {
        HksObject *newTop = state->base + index;
        for (; top < newTop; ++top)
            top->type = 0;
        state->top = newTop;
    } else {
        state->top = top + (index + 1);
    }
}

/* derived names: how many of the script's values stand for the object
 * (what "Soldier_DebugGetReferenceCount" pushes second, leaf_00479df0.cpp):
 * one when the table of user values (FUN_00c89360) holds one for it, and one
 * for each value of the registry's second table (0x151e534) that is a user
 * value of the object; the stack left as it was. 0 for a null object. */
// NONMATCHING: 25/256 single-file, 991 bytes against 990 (round 2070C, 6 compiles); every instruction's
// form is the base's but these, register names aside. Settled by the bytes: it lives in this unit (the
// lua_next loop is not rotated and is unswitched on the index: nextEntryAt inline at the unit stage),
// the user-value test is lua_type's (`mov al, 1; ... setne`), lua_touserdata makes the index an address
// or null first. Left, in order: (1) the count's 0 is stored before the first table test in the base
// (0xc8b33f) and the object spilled to [rbp-0x40] on each arm, the build stores the 0 on the arm without
// the table; (2) the address-or-null is `mov rax, rbx; cmovb rax, rcx` in the base, `cmovae` here (the
// select's operand order); (3) the null test is threaded into the light user value's arm only in the base
// (0xc8b51a), after the join here, and the full user value's arm is laid after the loop's back edge.
int FUN_00c8b2d0(lua_State *state, Object016b9108 *object) /* derived name */
{
    if (!object)
        return 0;
    const int top = argumentCount(state);
    pushLightUserdata(state, &D_151e502);
    getTableValue(state, state->global->registry);
    int count = 0;
    if (topIsTable(state)) {
        pushLightUserdata(state, object);
        getTableValue(state, state->top[-2]);
        count = topType(state) != 0;
    }
    pushLightUserdata(state, &D_151e534);
    getTableValue(state, state->global->registry);
    if (topIsTable(state)) {
        const int table = argumentCount(state);
        pushNil(state);
        while (nextEntryAt(state, table)) {
            const PropertyHandle00c91760 *handle =
                static_cast<const PropertyHandle00c91760 *>(topUserdata(state));
            if (handle && handle->object == object)
                count++;
            state->top--;
        }
    }
    setTopAt(state, top);
    return count;
}

/* derived name: Lua's lua_getfield without its assertion (hksi_lua_getfield,
 * tlg_hks_string.h): the table at an index read before the key is pushed,
 * the key replaced by its value */
static inline void getField(lua_State *s, int index, const char *k) /* derived name */
{
    const HksObject table = *indexToHksObjectFastUnasserted(s, index);
    pushString(s, k);
    const HksObject field = FUN_00db8210(s, table, s->top[-1]);
    HksObject *top = s->top - 1;
    *top = field;
    s->top = top + 1;
}

/* derived names: Lua's lua_isnil, lua_isnumber and lua_tointeger without
 * their assertions: nil by the value's own tag (0xc8f53a: `test byte [rsi],
 * 0xf`, with none of lua_type's tests of 9 and 10), the number truncated
 * where it is read (`xor eax, eax` outside the frame, 0xc8fa4f) */
static inline bool isNilAtUnchecked(lua_State *s, int index) /* derived name */
{
    HksObject *value;
    if (indexToHksObjectUnchecked(s, index, &value))
        return false;
    return (value->type & 0xf) == 0;
}

static inline int isNumberAtUnchecked(lua_State *s, int index) /* derived name */
{
    HksObject *value;
    if (indexToHksObjectUnchecked(s, index, &value))
        return 0;
    return FUN_00db70c0(s, value);
}

static inline int integerAtUnchecked(lua_State *s, int index) /* derived name */
{
    HksObject *value;
    if (indexToHksObjectUnchecked(s, index, &value))
        return 0;
    return (int)FUN_00db6f40(s, value);
}

/* derived name: Lua's lua_touserdata without its assertion */
static inline void *userdataAtUnchecked(lua_State *s, int index) /* derived name */
{
    HksObject *value;
    if (indexToHksObjectUnchecked(s, index, &value))
        return 0;
    return userdataOf(value);
}

/* derived name: reads the reader's argument as a vector, by its type: a
 * number (alone in the frame, the four lanes; else the first of up to four
 * numbers, a lane each), a string of up to four words, a table (its fields
 * X, Y, Z and W, then, without a W, the numbers at its integer keys, the
 * first after the last field found) or a userdata, copied whole. A lane that
 * is not given is left as it was. In this unit: nextEntryAt is inlined at the
 * unit stage (its loop is not rotated, the lookup at its head once,
 * 0xc8f94c), as in FUN_00c8bd40. */
void FUN_00c8edb0(ArgumentReader00c8c290 *reader, Float4A *vector)
{
    switch (typeAtUnchecked(reader->state, reader->index)) {
    case 3: {
        vector->x = numberAtUnchecked(reader->state, reader->index);
        const int count = argumentCount(reader->state);
        if (count == 1) {
            vector->y = numberAtUnchecked(reader->state, reader->index);
            vector->z = numberAtUnchecked(reader->state, reader->index);
            vector->w = numberAtUnchecked(reader->state, reader->index);
        } else {
            if (count >= 2 && typeAtUnchecked(reader->state, reader->index + 1) == 3)
                vector->y = numberAtUnchecked(reader->state, reader->index + 1);
            if (count >= 3 && typeAtUnchecked(reader->state, reader->index + 2) == 3)
                vector->z = numberAtUnchecked(reader->state, reader->index + 2);
            if (count >= 4 && typeAtUnchecked(reader->state, reader->index + 3) == 3)
                vector->w = numberAtUnchecked(reader->state, reader->index + 3);
        }
        break;
    }
    case 4: {
        const Words00c90d90 words(stringAtUnchecked(reader->state, reader->index));
        if (words.count > 0)
            vector->x = atof(words[0]);
        if (words.count > 1)
            vector->y = atof(words[1]);
        if (words.count > 2)
            vector->z = atof(words[2]);
        if (words.count > 3)
            vector->w = atof(words[3]);
        break;
    }
    case 5: {
        int found = 0;
        getField(reader->state, reader->index, "X");
        if (!isNilAtUnchecked(reader->state, -1)) {
            vector->x = numberAtUnchecked(reader->state, -1);
            found = 1;
        }
        pop(reader->state, 1);
        getField(reader->state, reader->index, "Y");
        if (!isNilAtUnchecked(reader->state, -1)) {
            vector->y = numberAtUnchecked(reader->state, -1);
            found = 2;
        }
        pop(reader->state, 1);
        getField(reader->state, reader->index, "Z");
        if (!isNilAtUnchecked(reader->state, -1)) {
            vector->z = numberAtUnchecked(reader->state, -1);
            found = 3;
        }
        pop(reader->state, 1);
        getField(reader->state, reader->index, "W");
        if (!isNilAtUnchecked(reader->state, -1)) {
            vector->w = numberAtUnchecked(reader->state, -1);
            pop(reader->state, 1);
            return;
        }
        pop(reader->state, 1);
        /* the table one further from the top, under the key */
        pushNil(reader->state);
        while (nextEntryAt(reader->state, reader->index - 1)) {
            if (isNumberAtUnchecked(reader->state, -2)) {
                switch (found + integerAtUnchecked(reader->state, -2)) {
                case 1:
                    vector->x = numberAtUnchecked(reader->state, -1);
                    break;
                case 2:
                    vector->y = numberAtUnchecked(reader->state, -1);
                    break;
                case 3:
                    vector->z = numberAtUnchecked(reader->state, -1);
                    break;
                case 4:
                    vector->w = numberAtUnchecked(reader->state, -1);
                    break;
                default:
                    pop(reader->state, 2);
                    return;
                }
            }
            pop(reader->state, 1);
        }
        break;
    }
    case 7:
        *vector = *static_cast<const Float4A *>(userdataAtUnchecked(reader->state, reader->index));
        break;
    }
}
