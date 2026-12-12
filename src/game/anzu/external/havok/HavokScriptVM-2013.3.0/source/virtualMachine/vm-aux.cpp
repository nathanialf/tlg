/* Havok Script's auxiliary library (vm-aux.cpp, the file its assertions name:
 * HKS_VM_AUX_FILE). */
#include "tlg_hks.h"
#include "tlg_hks_memory.h"
#include "tlg_hks_string.h"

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
// NONMATCHING: 921/921, 53/225 in a module with hks_assert.cpp (round 1778C). The function is
// hksi_luaL_addvalue (its assertion's string). The insert's state check (0x3238a, line 898) is the
// insert's own now (tlg_hks.h): with it the unit stage does not inline the insert here, the link
// stage does, and the insert's two offsets stay apart as the base has them (`mov edx, 1; sub edx,
// ebx`, then the sum, the negation and a cmov, 0xdd3167). Left: the base forms the sum in a copy of
// the size, then the negation, `cmovg edx, edi` (0xdd316c to 0xdd3178); here the negation comes
// first (Reassociate moved the insert's `-index` to its entry block, the link stage's InstCombine
// sank it to the head of this block), the sum is formed in place and the cmov is `cmovle`. The
// remove's copy loop is the base's (HKS_SET_OBJECT).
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
// the test (`add rax, [r14+0x48]`) and again after the merge here (that second residual goes with the
// first: under the general reader the whole function is the base's)
// Round 1693E (finding 1690E-2 / 1691E): the two shapes are two inlining histories of ONE check. With
// hksi_hksL_checktable reading the type through hksi_lua_type twice (the general reader, any index) this
// function is equal single-unit (103 instructions, 359 bytes), but the row FUN_00dee3a0 and the drafts FUN_00ddf100 and FUN_00ddedd0
// (the base's three factored sites, `or dl, dil`) then lose their test; a `static inline` forwarder at
// those three sites kept both shapes and was REFUSED (it emits nothing, works only by its linkage through
// the inliner's deferral, Inliner.cpp:351-399). Open: what gives rawset, table.insert and table.maxn the
// check's body run through the unit's passes with the index unknown, under the general reader.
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

extern const char D_15bea8d[99];  /* the assertion's format */
extern const char D_15b986c[20];  /* "targetstate != NULL" */
extern const char D_15b9859[19];  /* "hksi_hks_traceback" */
extern const char D_15b9880[54];  /* the target state parameter's message */
extern const char D_15b98b6[20];  /* "tracedstate != NULL" */
extern const char D_15b98ca[54];  /* the traced state parameter's message */
extern const char D_15b8ee2[101]; /* this file's name, as its assertions pass it */
extern const char D_15b9900[18];  /* "stack traceback:\n" */
extern const char D_15b9912[17];  /* "stack traceback:" */
extern const char D_15b9923[4];   /* "nSl" */
extern const char D_15b9927[6];   /* "\n\t%s:" */
extern const char D_15b992d[4];   /* "%d:" */
extern const char D_15b9931[18];  /* " in function '%s'" */
extern const char D_15b9943[15];  /* " in main chunk" */
extern const char D_15b9952[3];   /* " ?" */
extern const char D_15b9955[21];  /* " in function <%s:%d>" */

/* derived name: hksi_lua_pushfstring (FUN_00d96630, its body not written) */
const char *FUN_00d96630(lua_State *s, const char *format, ...);

/* hksi_hks_traceback (the name from its assertion messages): the traced
 * state's calls from a level, at most ten levels deep, each a line pushed
 * on the target state after "stack traceback:" and joined; only the
 * heading with its newline for a negative level or a thread that died of
 * an error other than a runtime one (-100) or a yield (-2); timed as an API
 * call */
void FUN_00d96830(lua_State *targetstate, lua_State *tracedstate, int level)
{
    if (!(targetstate != 0)) {
        printf(D_15bea8d, 0x1a1ad182, D_15b986c, D_15b9859, D_15b9880, D_15b8ee2, 1268);
        __builtin_trap();
    }
    if (!(tracedstate != 0)) {
        printf(D_15bea8d, 0x1a1ad902, D_15b98b6, D_15b9859, D_15b98ca, D_15b8ee2, 1269);
        __builtin_trap();
    }
    HksApiTimer timer(targetstate);
    int status = 0;
    switch (tracedstate->status) {
    case 3: /* suspended: a yield */
        status = -2;
        break;
    case 4: /* dead: the error it died of, if any */
        status = tracedstate->apiTimerMark;
        break;
    }
    if (level < 0 || !(status == 0 || status == -2 || status == -100)) {
        pushLiteral(targetstate, D_15b9900, 17, 0xa296c90b);
    } else {
        const int top = argumentCount(targetstate);
        hksi_lua_checkstack(targetstate, 4);
        pushLiteral(targetstate, D_15b9912, 16, 0xd64851c1);
        for (; level < 10; ++level) {
            lua_Debug ar;
            if (!hksi_lua_getstack(tracedstate, level, &ar) ||
                !FUN_00d908f0(tracedstate, D_15b9923, &ar))
                break;
            FUN_00d96630(targetstate, D_15b9927, ar.short_src);
            if (ar.currentline > 0)
                FUN_00d96630(targetstate, D_15b992d, ar.currentline);
            if (ar.name && *ar.name)
                FUN_00d96630(targetstate, D_15b9931, ar.name);
            else
                switch (*ar.what) {
                case 'm':
                    pushLiteral(targetstate, D_15b9943, 14, 0x99625d6c);
                    break;
                case 'C':
                case 't':
                    pushLiteral(targetstate, D_15b9952, 2, 0xc1773eed);
                    break;
                default:
                    FUN_00d96630(targetstate, D_15b9955, ar.short_src, ar.unknown38);
                    break;
                }
            FUN_00d94bc0(targetstate, argumentCount(targetstate) - top);
        }
    }
}

extern const char D_15ba1ff[16]; /* "hksi_luaL_error" */
extern const char D_14b3b19[2];  /* "\n" */

/* hksi_luaL_where and hksi_lua_pushvfstring (leaf_00dd41f0.cpp,
 * leaf_00dd44b0.cpp) */
void FUN_00dd41f0(lua_State *s, int level);
const char *FUN_00dd44b0(lua_State *s, const char *format, va_list arguments);

/* hksi_luaL_error (the name from its assertion message), Lua's luaL_error
 * with the traceback: where the running call is, the message formatted, a
 * newline and the state's own traceback joined and raised as a runtime
 * error (-100); timed as an API call */
void FUN_00d9cfb0(lua_State *s, const char *format, ...)
{
    if (!(s != 0)) {
        printf(D_15bea8d, 0x1f092402, D_15b8c8e, D_15ba1ff, D_15b8c98, D_15b8ee2, 501);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    va_list arguments;
    va_start(arguments, format);
    FUN_00dd41f0(s, 0);
    FUN_00dd44b0(s, format, arguments);
    va_end(arguments);
    pushLiteral(s, D_14b3b19, 1, 0x6b36abba);
    FUN_00d96830(s, s, 0);
    FUN_00d94bc0(s, 4);
    FUN_00db3c80(s, -100);
}

extern const char D_15bc388[15]; /* "luaL_findtable" */
extern const char D_15bc397[14]; /* "fname != NULL" */
extern const char D_15bc3a5[34]; /* the name parameter's message */
extern const char D_15bc3c7[12]; /* "szhint >= 0" */
extern const char D_15bc3d3[40]; /* the size hint parameter's message */
extern const char D_15bc3fb[20]; /* "lua_istable(s, idx)" */
extern const char D_15bc40f[37]; /* the index parameter's message */

/* luaL_findtable (the name from its assertion messages; Lua's, lauxlib.c):
 * the table a dotted name reaches from the table at an index, each missing
 * field made a new table (the last one with room for `szhint` fields), left
 * on the stack; null, or the part of the name whose field holds a value that
 * is no table; timed as an API call */
const char *FUN_00dc1650(lua_State *s, int idx, const char *fname, int szhint)
{
    if (!(s != 0)) {
        printf(D_15bea8d, 0xa10d9726, D_15b8c8e, D_15bc388, D_15b8c98, D_15b8ee2, 1338);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    if (!(fname != 0)) {
        printf(D_15bea8d, 0xab090602, D_15bc397, D_15bc388, D_15bc3a5, D_15b8ee2, 1342);
        __builtin_trap();
    }
    if (!(szhint >= 0)) {
        printf(D_15bea8d, 0xab090603, D_15bc3c7, D_15bc388, D_15bc3d3, D_15b8ee2, 1343);
        __builtin_trap();
    }
    if (!isTable(s, idx)) {
        printf(D_15bea8d, 0xdbc0bd10, D_15bc3fb, D_15bc388, D_15bc40f, D_15b8ee2, 1344);
        __builtin_trap();
    }
    hksi_lua_pushvalue(s, idx);
    const char *e;
    do {
        e = strchr(fname, '.');
        if (e == 0)
            e = fname + strlen(fname);
        FUN_013aacc0(s, fname, e - fname);
        hksi_lua_rawget(s, -2);
        if (typeAt(s, -1) == 0) {
            hksi_lua_pop(s, 1);
            FUN_00d91880(s, 0, *e == '.' ? 1 : szhint);
            FUN_013aacc0(s, fname, e - fname);
            hksi_lua_pushvalue(s, -2);
            hksi_lua_settable(s, -4);
        } else if (!isTable(s, -1)) {
            hksi_lua_pop(s, 2);
            return fname;
        }
        hksi_lua_remove(s, -2);
        fname = e + 1;
    } while (*e == '.');
    return 0;
}
