/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object016b9b20.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_physicsshapemesh.h"
#include "tlg_game_stream00c24ff0.h"
#include "tlg_game_string01331840.h"

extern bool D_5946608; /* derived name: picks the collision filter */

void FUN_00c24d20(Buffer00d650e0 *self, unsigned size, unsigned alignment); /* derived name */
void FUN_00cf6380(void *, Object016b9b20 *resource);                        /* derived name */
void FUN_00cf65a0(Object016b9b20 *resource);                                /* derived name */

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

/* derived name: the physics mesh of a shape made from its renderable's
 * geometry, once for each part: the resource is named after the geometry,
 * its "_gbuf" cut and "_pbuf_" with the part's index added; one that is
 * there already is taken. Else, for a geometry of format 1 with indices and
 * vertices of 0x20 bytes, the vertices, the triangles and one entry are
 * written behind a header, each at a multiple of 32 bytes, and the block
 * becomes the new resource's data. No direct caller (its address stands in
 * two data words); the first argument is handed on. */
// NONMATCHING: 4337 bytes for 4428, 874 of 980 instructions aligned, 65 places (round 2442E). 0xcfde9a to 0xcfdf5f:
// the base holds FUN_00cf65a0 in line, ours calls it. The function's file is leaf_00cf6380.cpp, between FUN_00cf65a0
// and FUN_00cfe210 (inferred from the addresses and from its two helpers in line); that file's own model of
// D_5938c40 has to give way to tlg_game_object013b3a80.h's first. 0xcfdced: the stream's block is loaded once and
// kept to the end, ours loads it again behind the calls (+0xf25, +0xffc): no cause measured.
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

    float boxMin[3] = {0.0f, 0.0f, 0.0f};
    float boxMax[3] = {0.0f, 0.0f, 0.0f};
    for (unsigned i = 0; i < vertexCount; ++i) {
        Vertex00cfcfe0 vertex;
        vertex.x = from[i].x;
        vertex.y = from[i].y;
        vertex.z = from[i].z;
        vertices.push(vertex);
        boxMin[0] = boxMin[0] < from[i].x ? boxMin[0] : from[i].x;
        boxMin[1] = boxMin[1] < from[i].y ? boxMin[1] : from[i].y;
        boxMin[2] = boxMin[2] < from[i].z ? boxMin[2] : from[i].z;
        boxMax[0] = boxMax[0] > from[i].x ? boxMax[0] : from[i].x;
        boxMax[1] = boxMax[1] > from[i].y ? boxMax[1] : from[i].y;
        boxMax[2] = boxMax[2] > from[i].z ? boxMax[2] : from[i].z;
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
    entry.boxMin[0] = boxMin[0];
    entry.boxMin[1] = boxMin[1];
    entry.boxMin[2] = boxMin[2];
    entry.boxMin[3] = 0.0f;
    entry.boxMax[0] = boxMax[0];
    entry.boxMax[1] = boxMax[1];
    entry.boxMax[2] = boxMax[2];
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
    memcpy(resource->data.block, stream.begin(), unsigned(resource->data.count));
    FUN_00cf6380(self, resource);
}
