/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_game_array.h"

/* derived names: a command of the queue below: a kind and a value, made
 * zero first (`mov qword [..], 0` before the two fields) */
struct Command003e7ee0 { /* derived name */
    int kind;
    int value;
};

/* derived names: a queue of at most 64 commands (+0x88), their count
 * after them (+0x288) */
struct Queue003e7ee0 { /* derived name */

    /* the next command made zero and handed back, null when the queue is
     * full */
    Command003e7ee0 *add() /* derived name */
    {
        if (count >= 64)
            return 0;
        return new (&commands[count++]) Command003e7ee0();
    }

    u8 unknown0[0x88];
    Command003e7ee0 commands[64]; /* +0x88 */
    int count;                    /* +0x288 */
};

/* derived names: the first base of the class below, 0x240 bytes with its
 * vtable (not traced) */
class Head003e7ee0 /* derived name */
{
  public:
    virtual ~Head003e7ee0();
    u8 unknown8[0x238];
};

/* derived names: the second base of the class below (at +0x240): slots 9
 * and 10 open and close what the commands are added under (`lea r12,
 * [rbx+0x240]; call [rax+0x48]`, then `call [rax+0x50]`) */
class Scope003e7ee0 /* derived name */
{
  public:
    virtual ~Scope003e7ee0();
    virtual void slot2(); /* derived name */
    virtual void slot3(); /* derived name */
    virtual void slot4(); /* derived name */
    virtual void slot5(); /* derived name */
    virtual void slot6(); /* derived name */
    virtual void slot7(); /* derived name */
    virtual void slot8(); /* derived name */
    virtual void open();  /* derived name; slot 9 */
    virtual void close(); /* derived name; slot 10 */
};

/* derived names: an object the commands go to: its queue at +0x3b0 */
class Target003e7ee0 : public Head003e7ee0, public Scope003e7ee0 /* derived name */
{
  public:
    /* a command of kind 1 with the value added under the scope, none for a
     * value of 0 */
    void post(int value) /* derived name */
    {
        open();
        if (value) {
            if (Command003e7ee0 *command = queue->add()) {
                command->kind = 1;
                command->value = value;
            }
        }
        close();
    }

    u8 unknown248[0x168];
    Queue003e7ee0 *queue; /* +0x3b0 */
};

/* derived names: an entry of the list below: a weight at +0x60 and a value
 * for each of the three targets from +0x68 */
struct Entry003e7ee0 { /* derived name */
    u8 unknown0[0x60];
    float weight; /* +0x60 */
    u8 unknown64[0x4];
    int values[3]; /* +0x68 */
};

/* derived names: the caller FUN_003eadc0's object: its entries at +0x38
 * and the sum of their weights at +0xa0 */
struct Owner003e7ee0 { /* derived name */
    u8 unknown0[0x38];
    Array05943280<Entry003e7ee0 *> entries; /* +0x38 */
    u8 unknown50[0x50];
    float weight; /* +0xa0 */
};

/* derived name: each entry's value for one target posted to it */
static void postValues(Owner003e7ee0 *self, const Array05943280<Target003e7ee0 *> &targets,
                       int which) /* derived name */
{
    const unsigned count = self->entries.size();
    for (unsigned i = 0; i < count; ++i)
        targets.at(which)->post(self->entries.at(i)->values[which]);
}

/* derived name: each entry's value for each of the three targets the mask
 * names (bits 0 to 2) posted to it, then the entries' weights summed
 * (FUN_003eadc0 passes its +0x80, or 7) */
// NONMATCHING: 685 bytes for 1050 (4 compiles, round 1629B). Each post is the base's, the weights'
// sum too. Left: (1) the base peels each target's first entry into a copy of the body of its own
// (the target the null test loaded, entry 0 read as `mov rax, [rax]`), the loop from 1 after `cmp
// r13d, 1; je`; the build enters its one loop body after the target's reload (`jmp` into it);
// which pass made the copy is not found; (2) the mask's bit is tested before the target here (`test
// dl, 1`), after it in the base (`mov ecx, edx; and ecx, 1; je`, cookbook 36787's form)
void FUN_003e7ee0(Owner003e7ee0 *self, const Array05943280<Target003e7ee0 *> &targets,
                  unsigned mask) /* derived name */
{
    Target003e7ee0 *first = targets.at(0);
    const int firstWanted = mask & 1;
    if (first && firstWanted)
        postValues(self, targets, 0);
    Target003e7ee0 *second = targets.at(1);
    const int secondWanted = mask & 2;
    if (second && secondWanted)
        postValues(self, targets, 1);
    Target003e7ee0 *third = targets.at(2);
    const int thirdWanted = mask & 4;
    if (third && thirdWanted)
        postValues(self, targets, 2);
    float weight = 0.0f;
    for (unsigned i = 0; i < self->entries.size(); ++i)
        weight += self->entries.at(i)->weight;
    self->weight = weight;
}
