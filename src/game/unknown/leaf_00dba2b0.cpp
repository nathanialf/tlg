/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: a value's type checked against the one expected, the error
 * raised with the formatted message when they differ (leaf_00ddc540.cpp) */
void FUN_00ddc540(lua_State *s, int expectedType, const void *expected, int actualType,
                  const void *actual, const char *format, va_list arguments);

/* derived names: the head of a structure's slot (tlg_hks.h's HksStructSlot,
 * whose bytes from +0x8 are not named there) as the check of a stored value
 * reads it: the type a slot holds at +0xa and, for a slot of structures
 * (type 12), the number of their type at +0x8, counted from 1 among the
 * global's structure types (the array at +0x1d8 of the global) */
struct HksSlotType00dba2b0 { /* derived name */
    HksString *name;
    u16 structure; /* +0x8 */
    u8 type;       /* +0xa */
};

/* FUN_00dba2b0: a value checked against the type of the structure's slot
 * it is stored in, a structure against the slot's structure type; the
 * message and its arguments are the error's when the types differ.
 * derived name */
// NONMATCHING: 229 bytes for 229, 52/57 single-unit (round 933E, 1 compile): registers of the structure
// type's read only. The base holds the global in r8, the type's number in eax and the types in rcx
// (`mov r8, [rdi+0x10]; movzx eax, word [rcx+8]; dec eax; mov rcx, [r8+0x1d8]; mov rax, [rcx+rax*8]`); this
// build the global in rax, the number in ecx, the types in rax. In the base rax is not free at the global's
// load (or the number is assigned before the global: RegAllocGreedy.cpp enqueue orders one-block ranges by
// their start, so the number's range is not a one-block range there or has a hint to the expected type's
// register). Lead: what joins the number to the expected type's value (0 in eax from the entry).
void FUN_00dba2b0(lua_State *s, const HksStructSlot *slot, const HksObject *value,
                  const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    const HksSlotType00dba2b0 *slotType = reinterpret_cast<const HksSlotType00dba2b0 *>(slot);
    const HksStructType *expected = 0;
    const int expectedType = slotType->type;
    if (expectedType == 12) {
        HksStructType **types = *reinterpret_cast<HksStructType ***>(s->global->unknown1d8);
        const u32 number = slotType->structure - 1;
        expected = types[number];
    }
    const HksStructType *actual = 0;
    const int actualType = value->type & 0xf;
    if (actualType == 12)
        actual = value->value.structure->type;
    FUN_00ddc540(s, expectedType, expected, actualType, actual, format, arguments);
    va_end(arguments);
}
