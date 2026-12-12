/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

/* derived names: gives one of an object's values a new amount. A value
 * that is already set is combined with it by its rule's kind in the table
 * at 0x1521f00 (0 multiplies, 1 adds, any other leaves it) and held to the
 * rule's bounds; one not yet set takes the amount as it is. The value's
 * bit is then set in both of the object's bit sets. Callers FUN_00eea9c0's
 * neighbours (0xeea9e6, 0xeeaa2c). The rule's other members and the owner
 * are not traced. */
/* a value held between two bounds. derived name */
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (high < value ? high : value);
}

void FUN_00ef01f0(Object00ef01f0 *self, unsigned index, float amount) /* derived name */
{
    float &value = self->values[index];
    if (self->set.test(index)) {
        const Rule00ef01f0 &rule = D_1521f00[index];
        switch (rule.kind) {
        case 0:
            value = clamp(amount * value, rule.min, rule.max);
            break;
        case 1:
            value = clamp(amount + value, rule.min, rule.max);
            break;
        }
    } else {
        value = amount;
    }
    self->changed.set(index, true);
    self->set.set(index, true);
}
