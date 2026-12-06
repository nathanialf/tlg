/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a parameter of a sound's data: how a value is applied
 * (bits 16 to 18 of its flags) and its name, a self-relative offset at +0x4
 * (0 for none) */
struct Parameter00ec3c00 { /* derived name */
    u32 flags;
    s32 nameOffset; /* +0x4 */
};

/* derived names: what the parameter's value is looked up in (FUN_00ec1250
 * passes the same two words) */
struct Scope00ec3c00 { /* derived name */
    struct VariableContext00ec15d0 *context;
    u32 scopeIndex;
};

/* derived names: the variable FUN_00ec15d0 finds: its default value (when
 * +0x4a is set) and its value (once +0x4b is set) */
struct Variable00ec3c00 { /* derived name */
    char name[0x40];
    const char *member; /* +0x40: the name after its group's "." */
    u8 type;            /* +0x48: the scope, 2 for the finalizer's */
    u8 group;           /* +0x49 */
    bool hasDefault;    /* +0x4a */
    bool set;           /* +0x4b */
    f32 defaultValue;   /* +0x4c */
    f32 value;          /* +0x50 */
    u8 unknown54[4];
};

extern const char D_15251ec[]; /* "" */
extern const char D_14b4213[]; /* "." */
extern const char D_15c3b7a[]; /* " \t" */
extern const char D_15c1b73[]; /* "sndx_finalizer" */

/* derived name: the runtime's tokenizer (0x1ef bytes): copies the first
 * token of the string, up to the delimiter and with the whitespace skipped,
 * into a buffer of the size; the rest of the string */
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);

/* derived names: one scope's variables (0xb0 bytes each): the names of the
 * groups a variable may belong to (+0x68, their count at +0x74) and the
 * variables (+0x88, their count at +0x90), with a flag set when one is
 * found or added (+0x94) */
struct VariableScope00ec15d0 { /* derived name */
    u8 unknown0[0x68];
    const char **groupNames; /* +0x68 */
    u32 unknown70;
    u32 groupCount; /* +0x74 */
    u8 unknown78[0x10];
    Variable00ec3c00 *variables; /* +0x88 */
    u32 variableCount;           /* +0x90 */
    u32 changed;                 /* +0x94 */
    u8 unknown98[0x18];
};

struct VariableContext00ec15d0 { /* derived name */
    VariableScope00ec15d0 scopes[2];
    u8 unknown160[0x2c];
    u32 variableCapacity; /* +0x18c */
};

/* derived name: the runtime's inline string compare */
static inline int sndxStrCmp(const char *a, const char *b) /* derived name */
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return static_cast<u8>(*a) - static_cast<u8>(*b);
}

/* derived name: finds the named variable in the scope, or adds it: its
 * first token (before the ".") names the group (the finalizer's, 2, or one
 * of the scope's groups); 0, -7 for an unknown group, -4 when full */
// NONMATCHING: register allocation from the canary's pointer on (the base keeps it in r11, in rbx
// across the tokenizer, the build reloads it at the end; frame 0x48 against 0x38); the type's phi
// narrowed to a byte (the base's `mov r8d, 2`); the empty group list's -7 not threaded past the
// post-loop compare; the terminator's store through index+copy, the base's a pointer phi
int FUN_00ec15d0(VariableContext00ec15d0 *context, u32 scopeIndex, const char *name,
                 Variable00ec3c00 **variable) /* derived name */
{
    *variable = 0;
    VariableScope00ec15d0 *scope = &context->scopes[scopeIndex];
    if (u32 count = scope->variableCount) {
        Variable00ec3c00 *found = scope->variables;
        do {
            if (sndxStrCmp(found->name, name) == 0) {
                scope->changed = 1;
                *variable = found;
                return 0;
            }
            ++found;
        } while (--count);
    }
    char group[0x20];
    FUN_00ed2db0(name, group, sizeof(group), D_14b4213, D_15c3b7a);
    u32 type;
    u32 index;
    if (sndxStrCmp(group, D_15c1b73) == 0) {
        type = 2;
        index = 0;
    } else {
        for (index = 0; index < scope->groupCount; ++index) {
            if (sndxStrCmp(scope->groupNames[index], group) == 0)
                break;
        }
        if (scope->groupCount <= index)
            return -7;
        type = scopeIndex;
    }
    if (scope->variableCount >= context->variableCapacity)
        return -4;
    scope->changed = 1;
    Variable00ec3c00 *added = &scope->variables[scope->variableCount++];
    char *copy = added->name;
    if (copy)
        copy[sizeof(added->name) - 1] = '\0';
    size_t i;
    for (i = 0; name[i]; ++i) {
        if (i == sizeof(added->name) - 1)
            break;
        copy[i] = name[i];
    }
    if (i != sizeof(added->name) - 1)
        copy[i] = '\0';
    size_t length = 0;
    if (*group) {
        do
            ++length;
        while (group[length]);
    }
    added->member = added->name + length + 1;
    added->type = static_cast<u8>(type);
    added->group = static_cast<u8>(index);
    memset(&added->hasDefault, 0, 10);
    *variable = added;
    return 0;
}

/* derived name: sets the variable the parameter names in the scope to the
 * value applied to its value (or its default before it is set); the lookup's
 * error, else 0 */
int FUN_00ec3c00(const Parameter00ec3c00 *parameter, const Scope00ec3c00 *scope,
                 f32 value) /* derived name */
{
    const char *name =
        parameter->nameOffset
            ? reinterpret_cast<const char *>(parameter->nameOffset +
                                             reinterpret_cast<s64>(&parameter->nameOffset))
            : D_15251ec;
    Variable00ec3c00 *variable;
    const int result = FUN_00ec15d0(scope->context, scope->scopeIndex, name, &variable);
    if (result < 0)
        return result;
    /* the flags: the value added to the current one (0x10000), multiplied
     * by it (0x20000) or taken as a percentage of it (0x40000) */
    if (variable->set) {
        if (parameter->flags & 0x10000)
            value += variable->value;
        else if (parameter->flags & 0x20000)
            value *= variable->value;
        else if (parameter->flags & 0x40000)
            value = value / 100.0f * variable->value;
    } else if (variable->hasDefault) {
        if (parameter->flags & 0x10000)
            value += variable->defaultValue;
        else if (parameter->flags & 0x20000)
            value *= variable->defaultValue;
        else if (parameter->flags & 0x40000)
            value = value / 100.0f * variable->defaultValue;
    }
    variable->value = value;
    variable->set = true;
    return 0;
}
