/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <popcntintrin.h>
#include "tlg_game_array01343a80.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_node.h"
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object00d24b20.h"
#include "tlg_game_object00d25a10.h"
#include "tlg_game_object016b8a10.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b8db8.h"
#include "tlg_game_object016ba158.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_object016ba730.h"
#include "tlg_game_object016baa48.h"
#include "tlg_game_object016bd480.h"
#include "tlg_game_objectarray.h"
#include "tlg_game_record05948710.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* the material definition a number names (leaf_00c9aac0.cpp) */
Object016b8b70 *FUN_00c9aac0(u32 number); /* derived name */

/* derived names: a mesh of the object in the order of its kind: 24 bytes of
 * the frame's block (0xd2d58f to 0xd2d5b8) */
struct SortedMesh00d2d0e0 { /* derived name */
    unsigned kind;          /* +0x0: ~0 for a mesh that is not drawn */
    Object016b8a10 *material;
    Object016b8b70 *definition;
};

/* derived names: what is drawn of one mesh: 0x38 bytes of the frame's block,
 * an index and its weight made first (0xd2d810) */
struct Draw00d2d0e0 {           /* derived name */
    Weight00c9ac00 color;       /* +0x0: the material's */
    Object016b9108 *texture;    /* +0x8: the material's first */
    u32 start;                  /* +0x10 */
    u32 numTris;                /* +0x14 */
    Object016b8b70 *definition; /* +0x18 */
    u8 primType;                /* +0x20 */
    u8 materialFlags;           /* +0x21 */
    int unknown24;              /* +0x24: -1 */
    Object016ba158 *mesh;       /* +0x28 */
    int changed;                /* +0x30: the definition's buffers are to be written */
};

/* derived names: the kinds the meshes are sorted by, from the definition's
 * renderPass and blendType (the table at 0x1559bfc) */
enum Kind00d2d0e0 /* derived name */
{
    KIND_DEFERRED = 0,
    KIND_FORWARD = 1,
    KIND_BLENDED = 2,
    KIND_PASS1 = 3,
    KIND_PASS3 = 4,
    KIND_PASS4 = 5,
    KIND_COUNT = 6
};

/* derived names: the constants of one batch the function sets in its
 * record's buffer (0xd2eb0a, 0xd2ed8f, 0xd2ed9a) */
struct Constants00d2d0e0 { /* derived name */
    u8 unknown0[0xd0];
    int baseVertex;            /* +0xd0 */
    int index;                 /* +0xd4: Object016ba730's +0x160, else 0 */
    float shadowBiasCanceller; /* +0xd8 */
};

/* derived names: what is drawn in one go: 0x80 bytes of the frame's block, an
 * empty box made first (0xd2e867 to 0xd2e88a: 1e9 and -1e9, one 32-byte store) */
struct Batch00d2d0e0 { /* derived name */

    Batch00d2d0e0() : boundsMin(1e9f, 1e9f, 1e9f, 1.0f), boundsMax(-1e9f, -1e9f, -1e9f, 1.0f) {}

    Float4A boundsMin;
    Float4A boundsMax;
    Object00b8a230 *geometry;        /* +0x20 */
    Object016b9108 *unknown28;       /* +0x28: one of Object016ba730's pair at +0x1e0 */
    Object016b9108 *unknown30;       /* +0x30: the object's geometry at +0x90 */
    InstanceNode00d25a10 *instances; /* +0x38 */
    Object016baa48 *stream;          /* +0x40 */
    Object016b8db8 *modifier;        /* +0x48 */
    void *unknown50;                 /* +0x50: null here */
    Draw00d2d0e0 *draws;             /* +0x58 */
    int baseVertex;                  /* +0x60 */
    u16 drawCount;                   /* +0x64 */
    u16 flags;                       /* +0x66 */
    Record05948710 *record;          /* +0x68 */
    Object016ba190 *object;          /* +0x70 */
};

static_assert(sizeof(Batch00d2d0e0) == 0x80, "Batch00d2d0e0"); /* 0xd2e87f */

/* an array made in the frame's block. All six byte counts of the draws are
 * worked out in 64 bits and cut to 32 (`and rsi, 0xfffffff8` behind the
 * product, 0xd2d7de, 0xd2d845, 0xd2d8a8, 0xd2d915, 0xd2d978 and 0xd2d9e5), where
 * the sorted meshes' is a product of 32 bits (0xd2d58f); that the cut stands in
 * an operator of the array new is inferred from it */
inline void *operator new[](size_t size, Object00d25a10 *frame)
{
    return frame->allocate(unsigned(size));
}

/* derived name: called for every batch once it is in its list, `early` for a
 * pass below 13 (0xd2ed33); not written */
void FUN_00d2be90(Object00d25a10 *frame, Object016ba190 *object, Object00d24b20 *view,
                  Batch00d2d0e0 *batch, bool early);

// NONMATCHING: written whole, not equal: the frame's slots and the registers differ from the
// base's from 0xd2d0ed on
/* derived name: a renderable ("RenderExt") entered in the frame's view: its
 * meshes sorted by the pass of their definitions, a draw made for each and a
 * batch or more for each kind, entered in the view's list for the kind.
 * `cascade` is the bit of the sun's cascade the view is for (0xd3c59f; 0 at the
 * other four calls), `distance` the view's distance to the object */
void FUN_00d2d0e0(Object00d25a10 *frame, int pass, Object016ba190 *object, u32 cascade,
                  float distance) /* derived name */
{
    if (!object->node)
        return;

    Object016b8db8 *modifier = static_cast<Object016b8db8 *>(object->held98.get());
    const unsigned flags = object->renderableFlags;
    const Object01343880 *target = modifier ? modifier->unknown38 : 0;
    const bool modified = modifier && target == object;
    const Array01343a80<AtomicRef0045c470<Object016b9108>> *meshes =
        modified ? modifier->slot8() : &object->references68;

    /* the cascade's own meshes, where the object has a set for it (registered "cascadeBatches") */
    Array01343a80<AtomicRef0045c470<Object016b9108>> cascadeMeshes;
    const u32 cascades = object->cascadeFlagSunIndexMask;
    if ((cascades & cascade) >= 2 && object->referencese0.size()) {
        const unsigned index = _mm_popcnt_u32(cascades & (cascade - 1));
        if (object->referencese0.size() > index) {
            const AtomicRef0045c470<Object016b9108> &set = object->referencese0[index];
            const unsigned size = static_cast<ObjectArray *>(set.get())->objects.size();
            if (!size)
                return;
            cascadeMeshes.reserve(size);
            /* the element is made from the object's pointer beside the pass's own
             * reference: the element's raise and that reference's release share the
             * count's address (0xd2d3b2, 0xd2d3b6, 0xd2d3b9), as in FUN_00ce22e0
             * (0xce23b5, 0xce23e7) */
            for (unsigned i = 0; i < static_cast<ObjectArray *>(set.get())->objects.size(); ++i) {
                const AtomicRef0045c470<Object016b9108> mesh(
                    static_cast<ObjectArray *>(set.get())->objects.at(i));
                new (cascadeMeshes.append()) AtomicRef0045c470<Object016b9108>(mesh.get());
            }
            meshes = &cascadeMeshes;
        }
    }

    Object00b8a230 *geometry;
    int baseVertex;
    if (modified) {
        geometry = static_cast<Object00b8a230 *>(modifier->slot6());
        baseVertex = modifier->slot7();
    } else {
        geometry = static_cast<Object00b8a230 *>(object->geometry().get());
        baseVertex = object->baseVertexIndex;
    }

    /* the object's own stream, where it has an element for each of the geometry's */
    Object016baa48 *stream = 0;
    if (!(object->renderableFlags & 0x40)) {
        /* by a counted reference of the stream's own type: its raise and its
         * release share the count's address (0xd2d4e6, 0xd2d4ed), as in
         * FUN_00bc2d20 (0xbc2dc1, 0xbc2dc8) */
        stream =
            Ref00503fb0<Object016baa48>(static_cast<Object016baa48 *>(object->helda8.get())).get();
        if (stream && stream->num != geometry->unknown48->num)
            stream = 0;
    }

    const unsigned count = meshes->size();
    if (!count)
        return;

    unsigned counts[KIND_COUNT] = {};
    SortedMesh00d2d0e0 *sorted = reinterpret_cast<SortedMesh00d2d0e0 *>(
        frame->allocate(count * unsigned(sizeof(SortedMesh00d2d0e0))));
    for (unsigned i = 0; i < count; ++i) {
        const Object016ba158 *mesh = static_cast<Object016ba158 *>(meshes->at(i).get());
        Object016b8a10 *material = mesh->held50.get();
        /* the mesh's own definition, which goes past the test of none
         * (0xd2d60a), else the material's, or none: without a material the way
         * goes to the default with no second test (0xd2d613). One value of one
         * type: the switch's way to its end carries the kind's 0 alone
         * (0xd2d6de, 0xd2d6e6) */
        Object016b8b70 *definition = (mesh->held38.get() ? mesh->held38 : mesh->held28).get();
        if (!definition)
            definition = material ? material->materialDefinition() : 0;
        unsigned kind = KIND_DEFERRED;
        if (!definition) {
            definition = FUN_00c9aac0(0);
        } else {
            switch (definition->renderPass) {
            case 1:
                kind = KIND_PASS1;
                break;
            case 2:
                kind = definition->blendType == 0 ? KIND_FORWARD : KIND_BLENDED;
                break;
            case 3:
                kind = KIND_PASS3;
                break;
            case 4:
                kind = KIND_PASS4;
                break;
            }
        }

        if ((definition->materialFlags & 0x200) ||
            ((definition->materialFlags & 0x800) && (frame->pointer31e20->flags & 0xc))) {
            sorted[i].kind = ~0u;
        } else {
            ++counts[kind];
            sorted[i].material = material;
            sorted[i].definition = definition;
            sorted[i].kind = kind;
        }
    }

    Draw00d2d0e0 *draws[KIND_COUNT];
    for (int i = 0; i < KIND_COUNT; ++i) {
        const unsigned drawCount = counts[i];
        if (drawCount) {
            Draw00d2d0e0 *kindDraws = new (frame) Draw00d2d0e0[drawCount];
            frame->count29de4 += drawCount;
            draws[i] = kindDraws;
        }
    }

    memset(counts, 0, sizeof(counts));
    for (unsigned i = 0; i < count; ++i) {
        const unsigned kind = sorted[i].kind;
        if (kind == ~0u)
            continue;
        Object016b8a10 *material = sorted[i].material;
        Object016b8b70 *definition = sorted[i].definition;
        Draw00d2d0e0 &draw = draws[kind][counts[kind]++];
        Object016ba158 *mesh = static_cast<Object016ba158 *>(meshes->at(i).get());
        draw.primType = u8(mesh->primType);
        draw.start = mesh->start;
        draw.numTris = mesh->numTris;
        draw.definition = definition;
        if (material) {
            draw.materialFlags = u8(material->flags78);
            draw.color = material->weight70;
            draw.texture = material->held40.get();
        }
        draw.unknown24 = -1;
        draw.mesh = mesh;
        Object016bd480 *made = static_cast<Object016bd480 *>(definition->getObject());
        if (made) {
            if (made->isChanged())
                draw.changed = 1;
            else
                draw.changed = 0;
        } else {
            definition->connectedToBatch = 1;
            Object016bd480::make(definition)->FUN_00df9f50(definition);
            draw.changed = 1;
        }
    }

    /* the batches: one for each kind, but one for each draw of the two kinds
     * whose lists are kept in the order of their definitions' renderPriority */
    for (unsigned kind = 0; kind < KIND_COUNT; ++kind) {
        unsigned drawCount = counts[kind];
        if (!drawCount)
            continue;
        unsigned drawn = 0;
        unsigned list = 0; /* read without a sign (0xd2df1a) */
        int more = 0;
        do {
            Draw00d2d0e0 *batchDraws = draws[kind];
            Batch00d2d0e0 *batch = new (frame->allocate(sizeof(Batch00d2d0e0))) Batch00d2d0e0;
            ++frame->count29dd4;

            if (D_5948710[D_5948758].size() <= frame->count31ea4) {
                const unsigned recordsMore = 0x100;
                D_5948710[D_5948758].reserve(D_5948710[D_5948758].size() + recordsMore);
                for (unsigned i = 0; i < recordsMore; ++i) {
                    /* made before the list is named: D_5948758 is read behind
                     * the making (0xd2e950 to 0xd2e9ec) */
                    Record05948710 *made = new Record05948710;
                    D_5948710[D_5948758].push(made);
                }
            }
            /* read, the count raised and stored, then the record stored and used
             * again from its register (0xd2eae1, 0xd2eaee, 0xd2eafb, 0xd2eaff) */
            Record05948710 *record = D_5948710[D_5948758].at(frame->count31ea4);
            ++frame->count31ea4;
            batch->record = record;
            Constants00d2d0e0 *constants = static_cast<Constants00d2d0e0 *>(
                static_cast<JsBuffer *>(record->buffer.get())->memory());
            constants->baseVertex = baseVertex;

            if (!(flags & 0x101020)) {
                Object00d24b20 *view = frame->pointer31e20;
                if (view->view290 && view->view290->unknown40 <= 1) {
                    /* behind the first test of the flags and ahead of the
                     * second, the order the values have ahead of the loop
                     * (0xd2dd38, 0xd2dd3d to 0xd2dd53, 0xd2dd57) */
                    const bool streamedFirst = stream && pass == 0;
                    switch (kind) {
                    case KIND_DEFERRED:
                        if (streamedFirst)
                            view->items6b8.push(batch);
                        else
                            view->passes478[pass].push(batch);
                        break;
                    case KIND_FORWARD:
                        view->items700.push(batch);
                        break;
                    case KIND_PASS1:
                        view->items718.push(batch);
                        break;
                    case KIND_PASS3:
                        list = 1;
                        /* falls through (0xd2df0c) */
                    case KIND_BLENDED: {
                        /* the list's number is read ahead of the key's (0xd2df1a,
                         * 0xd2df31); the key is the kind's first draw's (0xd2df16) */
                        const Array01343a80<u32> &keys = view->keys730[list];
                        const unsigned key = batchDraws->definition->renderPriority;
                        /* behind every key unless one stops the walk: the count is
                         * read ahead of the draws' address (0xd2df41, 0xd2df49) and is
                         * the place where the walk runs out (0xd2df80) */
                        unsigned place = keys.size();
                        batchDraws = &draws[kind][drawn];
                        for (unsigned i = 0; i < keys.size(); ++i) {
                            if (key <= keys.at(i)) {
                                place = i;
                                break;
                            }
                        }
                        frame->pointer31e20->sorted760[list].insertAt(place, batch);
                        frame->pointer31e20->keys730[list].insertAt(place, key);
                        drawCount = 1;
                        ++drawn;
                        more = drawn < counts[kind];
                        break;
                    }
                    case KIND_PASS4:
                        if (streamedFirst)
                            view->items6b8.push(batch);
                        /* the near list's push is the first of the two: its grown
                         * block's store stands once, ahead of the end both share
                         * (0xd2e2f9 to 0xd2e805), the far one's twice (0xd2e3e7,
                         * 0xd2e82b); the test is that of 200 or more (0xd2e25d,
                         * `jae` at 0xd2e265) */
                        else if (!(distance >= 200.0f))
                            view->items6d0.push(batch);
                        else
                            view->items6e8.push(batch);
                        break;
                    }
                } else {
                    view->passes478[pass].push(batch);
                }
            }

            FUN_00d2be90(frame, object, frame->pointer31e20, batch, pass < 13);
            batch->geometry = geometry;
            /* a value of the two ways, stored once behind them (0xd2ed63, 0xd2ed70, 0xd2ed8f) */
            int index;
            if (object->unknown34 == 1) {
                const Object016ba730 *skinned = static_cast<const Object016ba730 *>(object);
                batch->unknown28 = skinned->held1e0[skinned->unknown1f0 ^ 1].get();
                index = skinned->index160;
            } else {
                batch->unknown28 = 0;
                index = 0;
            }
            constants->index = index;
            constants->shadowBiasCanceller = object->shadowBiasCanceller;
            batch->unknown30 = object->held90.get();
            batch->stream = stream;
            batch->instances = 0;
            batch->modifier = modifier;
            batch->unknown50 = 0;
            batch->draws = batchDraws;
            batch->drawCount = u16(drawCount);
            batch->baseVertex = baseVertex;
            batch->flags = 0;
            batch->object = object;
            if (object->shadowBiasCanceller > 0.0f)
                batch->flags |= 0x10;

            if (flags & 0x20) {
                frame->pointer31e20->passes478[19].push(batch);
                batch->flags |= 1;
            }
            if (flags & 0x1000) {
                frame->pointer31e20->passes478[17].push(batch);
                batch->flags |= 1;
            }
            if (flags & 0x100000) {
                frame->pointer31e20->passes478[18].push(batch);
                batch->flags |= 1;
            }
            /* 2 or 3: the bit of the number tested, without a test of its range
             * (0xd2f0df: `mov edx, 0xc; movzx ecx, byte [r12+0x40]; bt rdx, rcx`) */
            if ((u64(1) << object->decalId) & 0xc)
                batch->flags |= 4;
            if (object->renderableFlags & 0x10000)
                batch->flags |= 8;

            /* the last batch of each instance buffer the frame draws from */
            Object016b9108 *instances = object->helda0.get();
            if (instances) {
                InstanceNode00d25a10 *node = frame->pointer29e10;
                while (node && node->buffer != instances)
                    node = node->next;
                if (!node) {
                    node = reinterpret_cast<InstanceNode00d25a10 *>(
                        frame->allocate(sizeof(InstanceNode00d25a10)));
                    if (!frame->pointer29e10)
                        frame->pointer29e10 = node;
                    if (frame->pointer29e18)
                        frame->pointer29e18->next = node;
                    node->next = 0;
                    node->buffer = instances;
                    frame->pointer29e18 = node;
                }
                node->batch = batch;
                batch->instances = node;
            }
            if (object->unknown34 == 1)
                batch->flags |= 2;
            if (instances)
                batch->flags |= 2;
        } while (more);
    }
}
