/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_types.h"

#include "tlg_game_viewport0132f5c0.h"
#include "tlg_libc.h"

/* derived names: the screen set up for a rectangle, from its left and top edges to its right and
 * bottom ones: the viewport with the depth range 0 to 1 (y turned over), the transform's control
 * word, the scissor; then the offset of the hardware's screen put near the viewport's centre, in
 * steps of 16 pixels, a multiple of four of them and 508 at most, and the guard bands: how far a
 * triangle may reach from the centre before it is clipped, in halves of the viewport, which is the
 * nearer edge of the pixels the rasteriser holds; the bands for whole triangles dropped are the
 * viewport itself, 1. Each packet is dropped when there is no room for it. */
void FUN_0132f5c0(CommandBuffer01496a80 *buffer, u32 left, u32 top, u32 right, u32 bottom,
                  float zScale, float zOffset)
{
    const s32 width = right - left;
    const s32 height = bottom - top;
    const float xScale = width * 0.5f;
    const float yScale = height * -0.5f;
    const float xOffset = left + width * 0.5f;
    const float yOffset = top + height * 0.5f;
    buffer->setViewport(0.0f, 1.0f, xScale, xOffset, yScale, yOffset, zScale, zOffset);
    buffer->setViewportTransformControl(0x43f);
    buffer->setScissor(left, top, right, bottom);

    int screenX = int(floorf(xOffset * 0.0625f + 0.5f));
    screenX = screenX < 508 ? screenX & ~3 : 508;
    int screenY = int(floorf(yOffset * 0.0625f + 0.5f));
    screenY = screenY < 508 ? screenY & ~3 : 508;
    buffer->setContextRegister(0x8d, (screenX & 0x1ff) | (screenY & 0x1ff) << 16);

    /* the pixels the rasteriser holds, from its own origin */
    float lowest = -32768.0f;
    float highest = 32767.99609375f;
    const float halfWidth = fabsf(xScale);
    const float roomLeft = xOffset - halfWidth - screenX * 16 - lowest;
    const float roomRight = highest - halfWidth - xOffset + screenX * 16;
    const float xRoom = roomLeft < roomRight ? roomLeft : roomRight;
    const float halfHeight = fabsf(yScale);
    const float roomAbove = yOffset - halfHeight - screenY * 16 - lowest;
    const float roomBelow = highest - halfHeight - yOffset + screenY * 16;
    const float yRoom = roomAbove < roomBelow ? roomAbove : roomBelow;
    const float xGuard = xRoom / halfWidth;
    const float yGuard = yRoom / halfHeight;
    if (buffer->remaining() >= 6 || buffer->reserve(buffer, 6, buffer->userData)) {
        u32 *packet = buffer->cursor;
        packet[0] = 0xc0046900;
        packet[1] = 0x2fa;
        float *values = reinterpret_cast<float *>(packet + 2);
        values[0] = yGuard;
        values[1] = 1.0f;
        values[2] = xGuard;
        values[3] = 1.0f;
        buffer->cursor += 6;
    }
}
