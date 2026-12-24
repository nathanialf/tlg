/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b9b20.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_physicsshapemesh.h"
#include "tlg_game_stream00c24ff0.h"
#include "tlg_game_string01331840.h"

/* derived names: no direct caller; the first argument is not read. A
 * resource not yet set up (the byte at +0x94) has its view of the data at
 * +0x28 cleared, then, when it holds data, built from the data's header:
 * three pointers from the offsets at +0x0, +0x8 and +0x10, the three counts
 * at +0x4, +0xc and +0x14, a fourth pointer from +0x18 with its count at
 * +0x1c; the resource is handed to slot 5 of the application's queue
 * (tlg_game_object01388080.h) and marked set up. FUN_00cf65a0
 * undoes it: the mark cleared, slot 6 with the resource, the fourth pointer
 * and its count, then the data's buffer reset (its block released unless
 * it is not its own: tlg_game_buffer00d650e0.h, the flags read again after
 * the release) and the view cleared. */

extern bool D_5946608; /* derived name: picks the collision filter */

void FUN_00c24d20(Buffer00d650e0 *self, unsigned size, unsigned alignment); /* derived name */
void FUN_00cf65a0(Object016b9b20 *resource);                                /* derived name */

void FUN_00cf6380(void *, Object016b9b20 *resource) /* derived name */
{
    if (resource->setUp)
        return;
    resource->pointer88 = 0;
    resource->count90 = 0;
    resource->view = View00cf6380();
    if (const Header00cf6380 *header = resource->header()) {
        resource->view = View00cf6380(header);
        resource->pointer88 =
            reinterpret_cast<const u8 *>(reinterpret_cast<u64>(header) + header->offset18);
        resource->count90 = header->count1c;
        D_5938c40->queue->slot5(resource, resource->pointer88, resource->count90);
        resource->setUp = true;
    }
}

/* derived names: the complete destructor (0xcf6440; 0xcf6670 is the deleting
 * one): the set-up undone, then the buffer destroyed (its second reset) and
 * the base's destructor */
Object016b9b20::~Object016b9b20()
{
    FUN_00cf65a0(this);
}

void FUN_00cf65a0(Object016b9b20 *resource) /* derived name */
{
    resource->setUp = false;
    D_5938c40->queue->slot6(resource, resource->pointer88, resource->count90);
    resource->data.reset();
    resource->pointer88 = 0;
    resource->count90 = 0;
    resource->view = View00cf6380();
}

/* derived names: a vertex of the physics mesh, and one of a stream whose
 * elements are 0x20 bytes (0xcfd5e0), its position first */
struct Vertex00cfcfe0 { /* derived name */
    float x;
    float y;
    float z;
};

struct StreamVertex00cfcfe0 { /* derived name */
    float x;
    float y;
    float z;
    u8 unknownc[0x14];
};

/* derived names: the box about the vertices, three floats a corner. That it is one object, the
 * least corner first and nothing beside the six values, is inferred from their order in the
 * base (the slots 0xcfd4c7 to 0xcfd4ef, the stores 0xcfdc90 to 0xcfdcb5) */
struct Box00cfcfe0 { /* derived name */
    Vertex00cfcfe0 least;
    Vertex00cfcfe0 greatest;
};

/* derived name: the physics mesh of a shape made from its renderable's
 * geometry, once for each part: the resource is named after the geometry,
 * its "_gbuf" cut and "_pbuf_" with the part's index added; one that is
 * there already is taken. Else, for a geometry of format 1 with indices and
 * vertices of 0x20 bytes, the vertices, the triangles and one entry are
 * written behind a header, each at a multiple of 32 bytes, and the block
 * becomes the new resource's data. No direct caller (its address stands in
 * two data words); the first argument is handed on. */
// NONMATCHING: its place in this file is inferred from its address, between FUN_00cf65a0 and FUN_00cfe210, and from
// the two functions of the file it holds in line (FUN_00cf65a0 at 0xcfde9a, FUN_00cf6380 at 0xcfdf9f). Open: the base
// reads the stream's block once (0xcfdced) for the header, the copy and the stream's destructor (0xcfe04b); here the
// destructor reads it again. The unit stage makes one address of the block out of the growth's and the other arm's
// behind the last write, and through that phi the link no longer sees the local object.
void FUN_00cfcfe0(void *self, PhysicsShapeMesh *shape) /* derived name */
{
    const Object00b8a230 *geometry = shape->RenderExt.get()->geometry().get();
    String01331840 text(geometry->name.string());
    if (const char *suffix = strstr(text.text, "_gbuf"))
        text.truncate(suffix - text.text);
    FUN_01346a00(&text, "_pbuf_%d", shape->RenderExt.get()->shapeIndex);

    if (Object016b9b20 *found = findNamed<Object016b9b20>(Name(text), D_5946c30)) {
        shape->meshBuffer.set(found);
        return;
    }
    if (geometry->format != 1 || !geometry->unknown50 || geometry->unknown48->stride != 0x20)
        return;

    const RenderShape00cfcfe0 *source = geometry->shapes.at(shape->RenderExt.get()->shapeIndex);
    const StreamVertex00cfcfe0 *from =
        static_cast<const StreamVertex00cfcfe0 *>(geometry->unknown48->data());
    const u16 *indices = static_cast<const u16 *>(geometry->unknown50->data());

    Array01343a80<Vertex00cfcfe0> vertices;
    Array01343a80<Triangle00eb28a0> triangles;
    const unsigned vertexCount = source->numVerts;
    const unsigned triangleCount = source->numTriangles;
    vertices.reserve(vertexCount);
    triangles.reserve(triangleCount);

    Box00cfcfe0 box = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
    for (unsigned i = 0; i < vertexCount; ++i) {
        Vertex00cfcfe0 vertex;
        vertex.x = from[i].x;
        vertex.y = from[i].y;
        vertex.z = from[i].z;
        vertices.push(vertex);
        box.least.x = box.least.x < from[i].x ? box.least.x : from[i].x;
        box.least.y = box.least.y < from[i].y ? box.least.y : from[i].y;
        box.least.z = box.least.z < from[i].z ? box.least.z : from[i].z;
        box.greatest.x = box.greatest.x > from[i].x ? box.greatest.x : from[i].x;
        box.greatest.y = box.greatest.y > from[i].y ? box.greatest.y : from[i].y;
        box.greatest.z = box.greatest.z > from[i].z ? box.greatest.z : from[i].z;
    }

    for (unsigned i = 0; i < source->parts.size(); ++i) {
        const RenderPart00cfcfe0 *part = source->parts.at(i);
        const u16 *corners = indices + part->firstIndex;
        const unsigned count = part->triangleCount;
        for (unsigned j = 0; j < count; ++j) {
            Triangle00eb28a0 triangle;
            triangle.unknown6 = 0xffff;
            triangle.unknown8 = 0;
            triangle.unknownc = 2;
            triangle.filter = D_5946608 ? 0xc7001b : 0x5b;
            triangle.a = corners[j * 3];
            triangle.b = corners[j * 3 + 1];
            triangle.c = corners[j * 3 + 2];
            triangles.push(triangle);
        }
    }

    Entry00cfe210 entry;
    entry.boxMin[0] = box.least.x;
    entry.boxMin[1] = box.least.y;
    entry.boxMin[2] = box.least.z;
    entry.boxMin[3] = 0.0f;
    entry.boxMax[0] = box.greatest.x;
    entry.boxMax[1] = box.greatest.y;
    entry.boxMax[2] = box.greatest.z;
    entry.boxMax[3] = 0.0f;
    entry.firstVertex = 0;
    entry.vertexCount = vertexCount;
    entry.firstTriangle = 0;
    entry.triangleCount = triangles.size();
    entry.unknown34 = 2;
    entry.filter = D_5946608 ? 0xc7001b : 0x5b;

    Stream00c24ff0 stream;
    stream.skip(sizeof(Header00cf6380));
    FUN_00c24ff0(&stream);
    /* read once behind the first padding (0xcfd9cc) and used again in the header (0xcfdcff) */
    const unsigned numVerts = source->numVerts;
    const int vertexOffset =
        stream.write(vertices.begin(), size_t(numVerts) * sizeof(Vertex00cfcfe0));
    FUN_00c24ff0(&stream);
    const int triangleOffset =
        stream.write(triangles.begin(), size_t(triangles.size()) * sizeof(Triangle00eb28a0));
    FUN_00c24ff0(&stream);
    const int entryOffset = stream.write(&entry, sizeof(entry));
    FUN_00c24ff0(&stream);

    /* the block read once (0xcfdced, r12), written as the header and copied from at the end (0xcfdf97) */
    Header00cf6380 *header = reinterpret_cast<Header00cf6380 *>(stream.begin());
    header->offset0 = vertexOffset;
    header->count4 = numVerts;
    header->offset8 = triangleOffset;
    header->countc = triangles.size();
    header->offset10 = entryOffset;
    header->count14 = 1;
    header->offset18 = 0;
    header->count1c = 0;

    shape->meshBuffer.set(static_cast<Object016b9b20 *>(D_5945a38->object(Name(text), D_5946c30)));
    Object016b9b20 *resource = shape->meshBuffer.get();
    FUN_00cf65a0(resource);
    resource->data.reset();
    FUN_00c24d20(&resource->data, stream.size(), stream.alignment);
    memcpy(resource->data.block, header, unsigned(resource->data.count));
    FUN_00cf6380(self, resource);
}

/* derived names: an object over a resource, the id it looks for and the
 * index of the entry found */
struct Object00cfe210 { /* derived name */
    u8 unknown0[0xc8];
    Object016b9b20 *resource; /* +0xc8 */
    int id;                   /* +0xd0 */
    unsigned index;           /* +0xd4: the count when the id is not there */
};

/* derived name: sets the object's resource up (FUN_00cf6380) and finds the
 * entry with the object's id in its view's third table (no direct caller;
 * the first argument is not read) */
void FUN_00cfe210(void *owner, Object00cfe210 *object) /* derived name */
{
    Object016b9b20 *resource = object->resource;
    FUN_00cf6380(owner, resource);
    const unsigned count = resource->view.count20;
    const Entry00cfe210 *entries = resource->view.pointer10;
    object->index = count;
    for (unsigned i = 0; i < count; ++i) {
        if (entries[i].id == object->id) {
            object->index = i;
            return;
        }
    }
}
