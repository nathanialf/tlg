/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00cf14d0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00cf1630: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00cf1790: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00cf18e0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: four functions set a word of every element of the
 * snooper's locked array (tlg_game_object00cf14d0.h) under the lock and mark
 * the element's flags at +0x20; FUN_00cf1630 and FUN_00cf14d0 are reached by
 * tail calls at 0x72be3a and 0x72beb6 and by the script functions
 * RBSnooper_Resume and RBSnooper_Suspend. */
void FUN_00cf1790(Object00cf14d0 *self) /* derived name */
{
    if (self->unknown48) {
        self->elements.lock.lock();
        for (Element00cf14d0 *element : self->elements) {
            element->unknown58 = 1;
            element->flags20 |= 1;
        }
        self->elements.lock.unlock();
    }
}

void FUN_00cf18e0(Object00cf14d0 *self) /* derived name */
{
    if (self->unknown48) {
        self->elements.lock.lock();
        for (Element00cf14d0 *element : self->elements) {
            element->unknown58 = 0;
            element->flags20 |= 1;
        }
        self->elements.lock.unlock();
    }
}

/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 280 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00cf1630(Object00cf14d0 *self) /* derived name */
{
    if (self->unknown48) {
        self->elements.lock.lock();
        for (Element00cf14d0 *element : self->elements) {
            if (element->unknownb0 != 1) {
                element->unknownb0 = 1;
                element->flags20 |= 0x40;
            }
        }
        self->elements.lock.unlock();
    }
}

void FUN_00cf14d0(Object00cf14d0 *self) /* derived name */
{
    if (self->unknown48) {
        self->elements.lock.lock();
        for (Element00cf14d0 *element : self->elements) {
            if (element->unknownb0 != 0) {
                element->unknownb0 = 0;
                element->flags20 |= 0x40;
            }
        }
        self->elements.lock.unlock();
    }
}

extern Type00503fb0 *D_5946918; /* derived name: the snooper's type */

/* derived names: the script C functions "RBSnooper_Suspend" ("rigid bodies
 * suspend in RBSnoopExt.") and "RBSnooper_Resume" (FUN_00cf1c10's
 * registration, lea at 0xcf1c6b and 0xcf1c88): read the first argument as
 * an object through FUN_00c8c290 and, when it is a snooper, suspend
 * (FUN_00cf14d0) or resume (FUN_00cf1630) it. No results. The kind is
 * tested twice, by the test and by the cast (RBRelocater_Do's form,
 * leaf_00a089f0.cpp); the link inlines both walks of the parents. */
int FUN_00cf2930(lua_State *state) /* derived name: RBSnooper_Suspend */
{
    Object016b9108 *object = objectArgument(state);
    if (object && isA(object, D_5946918))
        FUN_00cf14d0(isA(object, D_5946918) ? static_cast<Object00cf14d0 *>(object) : 0);
    return 0;
}

int FUN_00cf29f0(lua_State *state) /* derived name: RBSnooper_Resume */
{
    Object016b9108 *object = objectArgument(state);
    if (object && isA(object, D_5946918))
        FUN_00cf1630(isA(object, D_5946918) ? static_cast<Object00cf14d0 *>(object) : 0);
    return 0;
}

extern Type00503fb0 *D_5939080; /* derived name: the rigid body's node type */

void FUN_00cf0e60(Object00cf14d0 *snooper, Object016b85e0 *node, int unknown); /* derived name */
void FUN_00cf1190(Object00cf14d0 *snooper, Object016b85e0 *node, int unknown); /* derived name */

/* derived names: the script C functions "RBSnooper_Regist" and
 * "RBSnooper_Unregist" (FUN_00cf1c10's registration, lea at 0xcf1c31 and
 * 0xcf1c4e): read the first two arguments as objects through FUN_00c8c290
 * and, when the first is a snooper and the second a node of the type
 * D_5939080 points to, register the node with the snooper (FUN_00cf0e60)
 * or take it out (FUN_00cf1190), each given 1. No results. Each kind is
 * tested twice, by the test and by the cast. */
// NONMATCHING: 101 lines against 108 in a module probe with func_00503fb0.cpp: the walks are the
// base's, but each cast sets the object on each edge out of its walk where the base sets a flag
// where the walk ends and selects after both (`mov al, 1` ... `test al, al; cmovne rdi, rcx`),
// cookbook 11750's open class (the one-object casts, FUN_00cf2930, keep the base's form)
int FUN_00cf2610(lua_State *state) /* derived name: RBSnooper_Regist */
{
    Object016b9108 *object = 0;
    Object016b9108 *node = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &node);
    if (object && node && isA(object, D_5946918) && isA(node, D_5939080))
        FUN_00cf0e60(isA(object, D_5946918) ? static_cast<Object00cf14d0 *>(object) : 0,
                     isA(node, D_5939080) ? static_cast<Object016b85e0 *>(node) : 0, 1);
    return 0;
}

// NONMATCHING: FUN_00cf2610's residual, 101 lines against 108
int FUN_00cf27a0(lua_State *state) /* derived name: RBSnooper_Unregist */
{
    Object016b9108 *object = 0;
    Object016b9108 *node = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &node);
    if (object && node && isA(object, D_5946918) && isA(node, D_5939080))
        FUN_00cf1190(isA(object, D_5946918) ? static_cast<Object00cf14d0 *>(object) : 0,
                     isA(node, D_5939080) ? static_cast<Object016b85e0 *>(node) : 0, 1);
    return 0;
}
