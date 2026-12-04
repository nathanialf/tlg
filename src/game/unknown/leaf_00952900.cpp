/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived names: a counted object of FUN_0094a290's list: slot 21 is the
 * pass the job runs; slots 3 to 20 not traced */
class Element00951ff0 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual void slot13(); /* derived name; not traced */
    virtual void slot14(); /* derived name; not traced */
    virtual void slot15(); /* derived name; not traced */
    virtual void slot16(); /* derived name; not traced */
    virtual void slot17(); /* derived name; not traced */
    virtual void slot18(); /* derived name; not traced */
    virtual void slot19(); /* derived name; not traced */
    virtual void slot20(); /* derived name; not traced */
    virtual void slot21(); /* derived name: the job's pass (`call [rax+0xa8]` at 0x952050) */
};

/* derived names: the list's array: its block first; an element read at a
 * signed index (`movsxd rcx, ebx` under the unsigned counter at 0x952024) */
struct List00951ff0 { /* derived name */

    Element00951ff0 *at(int index) const
    {
        return elements[index];
    }

    Element00951ff0 **elements; /* +0x0 */
};

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16b0f70 (stored by FUN_0094a290 at +0x30 of FUN_00d680b0's job, with
 * the job's function FUN_00951ff0): slot 0 the complete destructor, slot 1
 * the deleting one (operator delete of the object). The job stores a word
 * at +0x8, the list at +0x10 and the range at +0x18 (0x94c926 to
 * 0x94c93a). */
class Object00952900 /* derived name */
{
  public:
    virtual ~Object00952900();

    static void run(Object00952900 *task); /* derived name */

  private:
    u64 unknown8;
    List00951ff0 *list; /* +0x10 */
    unsigned begin;     /* +0x18 */
    unsigned end;       /* +0x1c */
};

Object00952900::~Object00952900() {}

/* derived name: FUN_00951ff0, the job's function: each object of the range
 * held by a counted reference while its slot 21 runs; the end read once */
void Object00952900::run(Object00952900 *task)
{
    const unsigned end = task->end;
    for (unsigned i = task->begin; i < end; ++i) {
        Ref00503fb0<Element00951ff0> element(task->list->at(i));
        if (element.get())
            element.get()->slot21();
    }
}
