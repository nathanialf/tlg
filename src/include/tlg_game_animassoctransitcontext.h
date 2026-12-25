/* src/include/tlg_game_animassoctransitcontext.h: the change from one
 * animation association to the next over time (game region;
 * docs/TARGETS.md). */
#ifndef TLG_GAME_ANIMASSOCTRANSITCONTEXT_H
#define TLG_GAME_ANIMASSOCTRANSITCONTEXT_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* The name and the three m_ fields' names are the executable's: FUN_006e1f00
 * registers "AnimAssocTransitContext.m_PrevData" at +0x1c20,
 * "AnimAssocTransitContext.m_CurrentData" at +0x1c28 (both kind 0xc) and
 * "AnimAssocTransitContext.m_TransitionTime" at +0x1c34 (kind 0x4) of its
 * class, so the context lies at +0x1c20 there. The two fields the
 * registration does not name carry derived names, from FUN_01367c70's use of
 * them. */
struct AnimAssocTransitContext {
    AtomicRef0045c470<Object016b9108> m_PrevData;    /* +0x0: the one left */
    AtomicRef0045c470<Object016b9108> m_CurrentData; /* +0x8: the one taken */
    float m_ElapsedTime; /* derived name */          /* +0x10: since the last change */
    float m_TransitionTime;                          /* +0x14 */
    int m_Changed; /* derived name */                /* +0x18: 1 once a new one is taken, else 0 */
};

#endif
