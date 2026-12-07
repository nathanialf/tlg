/* Havok Script's auxiliary library (vm-aux.cpp, the file its assertions name:
 * HKS_VM_AUX_FILE). */
#include "tlg_hks.h"

extern const char D_15b97bf[7];  /* "buffer" */
extern const char D_15bcf10[19]; /* "hksi_luaL_addvalue" */
extern const char D_15b96ea[55]; /* the buffer parameter's message */
extern const char D_15b8c8e[10]; /* "s != NULL" */
extern const char D_15b9124[16]; /* "hksi_lua_insert" */
extern const char D_15b8c98[44]; /* the state parameter's message */
extern const char D_15be7df[27]; /* "too many results to unpack" */

/* derived name: an optional integer argument, the default when it is
 * absent (FUN_00dc0440, leaf_00dc0440.cpp) */
int FUN_00dc0440(lua_State *s, int argument, int def);

/* hksi_luaL_addvalue (the name from its assertion message): the string on
 * the stack's top added to the buffer; what fits is copied at once and the
 * value popped; else the value is put below the buffer's pieces, the buffer
 * flushed, the rest of the string added and the value removed */
// NONMATCHING: 921/921, 65/225 (round 1354E): the index is size + ~lvl as the
// base's; the insert's two offsets fold into one here (select(index > 0,
// size + 1, 0) - index, then the moves count from it), the base keeps
// size + (1 - index) and -index apart under `cmovg` (InstCombine's
// select-of-subs fold, which needs both arms a sub of index: the base's
// positive arm reached it as an add). Next: what form the insert's body had
// when it was inlined here (its own optimised body inlined late keeps the
// add); the remove's copy loop follows.
void FUN_00dd30b0(luaL_Buffer *buffer)
{
    if (!(buffer != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbc75657, D_15b97bf, D_15bcf10, D_15b96ea, HKS_VM_AUX_FILE, 162);
        __builtin_trap();
    }
    size_t len;
    const char *s = toLString(buffer->L, -1, &len);
    size_t n = buffer->buffer + sizeof buffer->buffer - buffer->p;
    if (n > len)
        n = len;
    if (n) {
        memcpy(buffer->p, s, n);
        buffer->p += n;
        s += n;
        len -= n;
    }
    if (len == 0) {
        hksi_lua_pop(buffer->L, 1);
        return;
    }
    lua_State *L = buffer->L;
    if (!(L != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x3238a, D_15b8c8e, D_15b9124, D_15b8c98, HKS_LUA_IMPL_FILE, 898);
        __builtin_trap();
    }
    const int index = argumentCount(L) - (buffer->lvl + 1);
    hksi_lua_insert(L, index);
    FUN_00ddb460(buffer);
    hksi_luaL_addlstring(buffer, s, len);
    hksi_lua_remove(buffer->L, index);
}

/* derived name: Lua's luaB_unpack, the base library's "unpack": the values
 * of a table (or a structure) from the second argument (1 when absent) to
 * the third (the table's length when absent) pushed, their count returned;
 * an empty range pushes none, a count past an int's range is the error */
// NONMATCHING: 359 bytes for 359, 85/103 single-unit (round 1403E, 2 compiles; the loop as Lua's
// lua_rawgeti calls or with the top kept in a local: the same). Left: hksi_hksL_checktable's two tests
// come out as one `or` of the 5 and 12 compares before one test of 9 and 10, the base keeps each compare
// beside the 9/10 test in its own branch (`test dl, al; jne`, `and cl, al; jne`); and the stack's top is
// read once before the room test and again only after the growth call in the base (load PRE), read in
// the test (`add rax, [r14+0x48]`) and again after the merge here. Lead for the second: whether the
// helper's `n > 0` test is still standing when GVN runs (a third predecessor without the load stops PRE)
int FUN_00dedbc0(lua_State *s)
{
    hksi_hksL_checktable(s, 1);
    int i = FUN_00dc0440(s, 2, 1);
    const int e = FUN_00dc0440(s, 3, hksi_lua_objlen(s, 1));
    if (i > e)
        return 0;
    const int n = e - i + 1;
    if (n <= 0) {
        FUN_00dbe320(s, D_15be7df);
    } else {
        hksi_lua_checkstack(s, n);
        do
            hksi_lua_rawgeti(s, 1, i);
        while (i++ < e);
    }
    return n;
}
