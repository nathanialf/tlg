/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_sndx_text.h"
#include "tlg_types.h"

extern const char D_15251ec[]; /* "" */
extern const char D_14b4213[]; /* "." */
extern const char D_15c3b7a[]; /* " \t" */
extern const char D_15c1b73[]; /* "sndx_finalizer" */

/* derived name: the runtime's tokenizer (0x1ef bytes): copies the first
 * token of the string, up to the delimiter and with the whitespace skipped,
 * into a buffer of the size; the rest of the string */
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);

int sndxStrCmp(const char *a, const char *b); /* derived name: sndx_string.cpp */

/* derived name: finds the named variable in the scope, or adds it: its
 * first token (before the ".") names the group (the finalizer's, 2, or one
 * of the scope's groups); 0, -7 for an unknown group, -4 when full. Its
 * locals stand at the top of their blocks, as in a C file (sndx_buss_fx.c;
 * docs/DECISIONS-3.md D185) */
int FUN_00ec15d0(RecordHalf05a8df90 *context, u32 scopeIndex, const char *name,
                 Variable00ec3c00 **variable) /* derived name */
{
    BussFxSlot00ebff80 *scope;
    u32 count;
    Variable00ec3c00 *found;
    char group[0x20];
    u32 type;
    u32 index;
    Variable00ec3c00 *added;
    size_t length;

    *variable = 0;
    scope = &context->slots[scopeIndex];
    count = scope->variableCount;
    found = scope->variables;
    for (; count; --count, ++found) {
        if (sndxStrCmp(found->name, name) == 0) {
            scope->changed = 1;
            *variable = found;
            return 0;
        }
    }
    FUN_00ed2db0(name, group, sizeof(group), D_14b4213, D_15c3b7a);
    type = scopeIndex;
    index = 0;
    if (sndxStrCmp(group, D_15c1b73) == 0) {
        type = 2;
    } else {
        for (; index < scope->rackNameCount; ++index) {
            if (sndxStrCmp(scope->rackNames[index], group) == 0)
                break;
        }
        if (scope->rackNameCount <= index)
            return -7;
    }
    if (context->variableCapacity <= scope->variableCount)
        return -4;
    scope->changed = 1;
    added = &scope->variables[scope->variableCount++];
    copyName(added->name, name, sizeof(added->name));
    length = nameLength(group);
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
