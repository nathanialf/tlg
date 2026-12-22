/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_types.h"

/* derived names: what a part's controller points at (+0x30): flags at
 * +0x5c */
struct Target004590c0 { /* derived name */
    u8 unknown0[0x5c];
    u32 flags5c; /* +0x5c */
};

/* derived names: a part's controller (+0x50), polymorphic: slot 5 a test,
 * its target at +0x30 and a byte at +0x3c */
class Controller004590c0 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool slot5();

    u8 unknown8[0x28];
    Target004590c0 *target; /* +0x30 */
    u8 unknown38[0x4];
    bool held; /* +0x3c */
};

/* derived names: one of the two parts (+0x40, +0x48 of the body): its
 * controller at +0x50, two flag words at +0x58 and +0x5c, an angle at
 * +0x64 */
struct Part004590c0 { /* derived name */
    u8 unknown0[0x50];
    Controller004590c0 *controller; /* +0x50 */
    u32 flags58;                    /* +0x58 */
    u32 flags5c;                    /* +0x5c */
    u8 unknown60[0x4];
    float angle; /* +0x64 */
};

/* derived names: the body (+0x350): its two parts (+0x40, +0x48) */
struct Body004590c0 { /* derived name */
    u8 unknown0[0x40];
    Part004590c0 *parts[2]; /* +0x40 */

    bool blocks(int index) const; /* derived name */
};

/* derived names: the state at +0x390: a byte at +0x2f */
struct State004590c0 { /* derived name */
    u8 unknown0[0x2f];
    bool enabled; /* +0x2f */
};

/* derived names: the object (FUN_0044f9e0's, the soldier's component,
 * Component0043c0c0) as FUN_004590c0 sees it */
struct Object004590c0 { /* derived name */
    u8 unknown0[0x350];
    Body004590c0 *body; /* +0x350 */
    u8 unknown358[0x38];
    State004590c0 *state; /* +0x390 */
};

/* derived names: whether the part takes part: not while its controller
 * holds it (slot 5 with a target, the controller's byte or the target's
 * bit 0), then with bit 0 of +0x58 and, unless bit 3 of +0x5c, neither bit 8
 * of +0x58 nor the low two bits of +0x5c */
static inline bool isActive(const Part004590c0 *part) /* derived name */
{
    if (!part)
        return false;
    Controller004590c0 *controller = part->controller;
    if (controller->slot5() && controller->target &&
        (controller->held || (controller->target->flags5c & 1)))
        return false;
    if (part->flags5c & 8) {
        if (!(part->flags58 & 1))
            return false;
    } else {
        if (!(part->flags58 & 1))
            return false;
        if ((part->flags58 & 0x100) || (part->flags5c & 3))
            return false;
    }
    return true;
}

/* derived names: whether the part is not yet ready: without bit 7 of +0x58,
 * or its angle (at least 0) less 10 not past 0 or under 180 */
static inline bool isNotReady(const Part004590c0 *part) /* derived name */
{
    if (!part)
        return false;
    if (!(part->flags58 & 0x80))
        return true;
    const float angle = std::max(part->angle, 0.0f) - 10.0f;
    return angle <= 0.0f || angle < 180.0f;
}

/* derived names: whether the part at the index holds the body back: active
 * and not ready */
inline bool Body004590c0::blocks(int index) const
{
    return isActive(parts[index]) && isNotReady(parts[index]);
}

/* derived names: whether the object may go on: its state enabled, and
 * neither of the body's parts active and not ready (7 call sites) */
// NONMATCHING: 16/118, 395 bytes against 367 (three compiles; landed: the body held across the
// part's slot call and the part read again from it (an indexed member of the body), the clamp
// as std::max before the add). Left: the result kept in r14b with `mov r14b, 1` before the
// second part (the base returns through eax, `xor eax, eax` / `mov al, 1` at each exit), and
// `flags58 & 1` computed once into edx where the base tests `al` on each way.
bool FUN_004590c0(const Object004590c0 *self) /* derived name */
{
    if (!self->state)
        return false;
    if (!self->state->enabled)
        return false;
    if (self->body->blocks(0))
        return false;
    if (self->body->blocks(1))
        return false;
    return true;
}
