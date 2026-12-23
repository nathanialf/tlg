/* The game's script bindings of vectors and rotations, the C functions whose
 * names FUN_00e80560 gives the VM ("LuaBindings::VectorAdd4", ...): each
 * reads its arguments as userdata (type 7) holding a four-float value at
 * +0x20 and pushes a result. derived names. */
#ifndef TLG_LUA_BINDINGS_H
#define TLG_LUA_BINDINGS_H

#include "tlg_hks.h"
#include "tlg_math.h"

/* derived name: a userdata and the vector or rotation it holds. The value is
 * the aligned vector: its address is handed as it is to the functions over
 * that vector (the rotation's product 0xe800b3, the turned point 0xe7fc13,
 * the angles 0xe7fffc). The bindings that take all four lanes at once read
 * them at a float's alignment (`vmovups` 0xe7f531, 0xe7f5d1, 0xe7f678,
 * 0xe7f770, 0xe7fa44): lane by lane, through the subscript. */
struct LuaVectorUserdata {
    u8 unknown0[0x20]; /* the userdata's header, not traced */
    Float4A value;     /* +0x20 */
};

/* derived names: push a vector and a rotation as new userdata; their bodies
 * are not written. The value they copy is a 16-byte aligned four-float
 * (every caller's local lies at a multiple of 16 from the frame, 0xe7fc50's
 * and 0xe7eee0's with an 8-byte hole below the stack guard). */
void FUN_00c8aa70(lua_State *state, const Float4A *vector);
void FUN_00c8ab10(lua_State *state, const Float4A *rotation);

/* derived names: Lua's lua_newuserdata (FUN_00dba890) and the value a
 * table passed by value holds at a key (FUN_00db7fd0); Lua's
 * lua_setmetatable by its arguments is tlg_hks.h's FUN_00d971b0 */
void *FUN_00dba890(lua_State *state, unsigned long size);
HksObject FUN_00db7fd0(lua_State *state, int type, void *table, const HksObject *key);

/* derived name: the value of a table under a key, both passed by value
 * (FUN_00db8210, its body not written) */
HksObject FUN_00db8210(lua_State *state, HksObject table, HksObject key);

/* derived name: a colour, bytes blue to alpha, and its intensity, as
 * FUN_00c8abb0 reads it */
struct Color00c8abb0 { /* derived name */
    u8 b;
    u8 g;
    u8 r;
    u8 a;
    float intensity; /* +0x4 */

    /* white at full intensity: the word 0xffffffff and 1.0f stored before a
     * constructor's body sets its own colour over them (0x83db71 then
     * 0x83dbeb; 0x343461 to 0x343499 then 0x343511 to 0x343549) */
    Color00c8abb0() : b(255), g(255), r(255), a(255), intensity(1.0f) {}

    /* set byte by byte, then the intensity (FUN_00e57ec0: four `mov byte`
     * stores before the float) */
    Color00c8abb0(u8 r_, u8 g_, u8 b_, u8 a_, float intensity_)
        : b(b_), g(g_), r(r_), a(a_), intensity(intensity_)
    {
    }
};

/* derived name: pushes a colour as a table of R, G, B, A and Intensity with
 * the global Color as its metatable (FUN_00c8abb0) */
void FUN_00c8abb0(lua_State *state, const Color00c8abb0 *color);

/* derived name: the userdata on the stack's top gets the table the registry
 * holds under the key (an address: nothing at it is read) as its metatable.
 * Defined in leaf_00c8a940.cpp, not inline: the link inlines it at every
 * call and the executable keeps no copy. FUN_00c89360 calls it in each arm
 * of its type test, one key for each kind of object: inlined at the link
 * into each arm, the arms are tail-merged by the code generator and each
 * keeps its own read of the stack's top and its key (`mov rcx, [rbx+0x48];
 * lea rax, [key]` at 0xc895cd and 0xc895da) */
void setMetatable(lua_State *state, const char *key); /* derived name */

/* derived name: the value of the userdata an argument holds (its type
 * tested before) */
inline const Float4A &userdataValue(lua_State *state, int argument)
{
    return static_cast<const LuaVectorUserdata *>(state->base[argument - 1].value.pointer)->value;
}

extern const char D_151e4ff; /* derived name: the key of the two-lane values' metatable */
extern const char D_151e500; /* derived name: the key of the vectors' metatable */

/* derived name: Lua's lua_equal by its operands (leaf_00db7700.cpp) */
int FUN_00db7700(lua_State *s, const HksObject *left, const HksObject *right);

/* derived name: Lua's lua_equal(state, -1, -2): both reached, then equal
 * (0xe7e09e: both tests made, then the null-made operands) */
inline int topEqualsBelow(lua_State *state)
{
    HksObject *top;
    HksObject *below;
    const int topOutside = indexToHksObjectSafe(state, -1, &top);
    const int belowOutside = indexToHksObjectSafe(state, -2, &below);
    return topOutside || belowOutside ? 0 : FUN_00db7700(state, top, below);
}

/* derived name: Lua's lua_rawget(state, LUA_REGISTRYINDEX): the key on the
 * stack's top replaced by the registry's value at it (FUN_00db7fd0), type
 * and value by field (as leaf_00c8bc30.cpp's table lookup) */
inline void getRegistryValue(lua_State *state)
{
    const HksObject &registry = state->global->registry;
    HksObject result = FUN_00db7fd0(state, registry.type, registry.value.pointer, state->top - 1);
    HksObject *slot = state->top - 1;
    slot->type = result.type;
    slot->value = result.value;
}

/* derived name: the lanes of the vector argument 1 holds, by its metatable:
 * four for the registry's under 0x151e500, two for its under 0x151e4ff, else
 * none; the metatable and the value compared popped (the metatable pushed
 * only when there is one, the two values popped all the same: FUN_00e7df10,
 * FUN_00e7e230) */
inline unsigned vectorLaneCount(lua_State *state)
{
    getMetatable(state, 1);
    pushLightUserdata(state, const_cast<char *>(&D_151e500));
    getRegistryValue(state);
    unsigned lanes;
    if (topEqualsBelow(state)) {
        lanes = 4;
    } else {
        pop(state, 1);
        pushLightUserdata(state, const_cast<char *>(&D_151e4ff));
        getRegistryValue(state);
        lanes = topEqualsBelow(state) ? 2 : 0;
    }
    pop(state, 2);
    return lanes;
}

#endif
