/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_job0137c420.h"

/* derived names: allocates a 16-byte job of the class whose vtable is at
 * 0x16ccba8 (config/vtables.derived.base.txt), value-initialized (zeroed,
 * then the vtable stored), and passes it with the object to FUN_0137c420,
 * which queues it (seven more functions of this shape follow, 0x137c640 to
 * 0x137c910, each with its own class and its vtable's row; 0x137c760 between
 * them picks one of two classes). The jobs are tlg_game_job0137c420.h's
 * Job0137c420; the classes have no destructor of their own (slot 0 an empty
 * destructor, slot 1 the deleting one, as the linker folded them), so this
 * file emits the vtables. */
class Object0137c3e0 : public Job0137c420 /* derived name */
{
};

class Object0137c640 : public Job0137c420 /* derived name */
{
};

class Object0137c6a0 : public Job0137c420 /* derived name */
{
};

class Object0137c700 : public Job0137c420 /* derived name */
{
};

class Object0137c760 : public Job0137c420 /* derived name */
{
};

class Object016ccac8 : public Job0137c420 /* derived name */
{
};

class Object0137c7f0 : public Job0137c420 /* derived name */
{
};

class Object0137c850 : public Job0137c420 /* derived name */
{
};

class Object0137c8b0 : public Job0137c420 /* derived name */
{
};

class Object0137c910 : public Job0137c420 /* derived name */
{
};

void FUN_0137c3e0(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c3e0());
}

void FUN_0137c640(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c640());
}

void FUN_0137c6a0(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c6a0());
}

void FUN_0137c700(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c700());
}

/* The job FUN_0137c760 queues depends on its argument: the class whose
 * vtable is at 0x16cca90 when it is set, else the one at 0x16ccac8. */
// NONMATCHING: FoldTwoEntryPHINode, the vtable's phi: the base allocates once,
// branches over the two vtables' `lea` and stores once at the join; this
// build (D54's rule installed, the same in both builds) makes the phi a
// select (`cmove`). The stores are sunk into one in both.
void FUN_0137c760(Object0137c420 *self, int which) /* derived name */
{
    Job0137c420 *job;
    if (which)
        job = new Object0137c760();
    else
        job = new Object016ccac8();
    FUN_0137c420(self, job);
}

void FUN_0137c7f0(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c7f0());
}

void FUN_0137c850(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c850());
}

void FUN_0137c8b0(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c8b0());
}

void FUN_0137c910(Object0137c420 *self) /* derived name */
{
    FUN_0137c420(self, new Object0137c910());
}
