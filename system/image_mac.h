#ifndef SYSTEM_IMAGE_MAC_H
#define SYSTEM_IMAGE_MAC_H

#include "vex.h"

/**
 * Decodes a PNG or JPG from memory into a raw RGBA8 pixel buffer using macOS CoreGraphics.
 * Returns a Vexspoke_arena()-owned byte array that the caller releases via ImageMac_free().
 * Outputs the width and height into outW and outH.
 */
any ImageMac_decode(immutable fileData, bytes fileSize, bytes *outW, bytes *outH);

/**
 * Releases an RGBA8 buffer returned by ImageMac_decode back to Vexspoke_arena().
 * @param rgbaData buffer returned by ImageMac_decode (nullptr is a no-op)
 */
fn ImageMac_free(any rgbaData);

#endif /** SYSTEM_IMAGE_MAC_H */
