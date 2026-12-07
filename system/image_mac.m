#include "vex.h"
#include "image_mac.h"
#include "nio/vexspoke_memory.h"
#include "re/type/re_type.h"
#pragma push_macro("readonly")
#pragma push_macro("atomic")
#undef readonly
#undef atomic
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#pragma pop_macro("atomic")
#pragma pop_macro("readonly")

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Image_mac
 * ============================================================================
 * Native image-decode OS shim. Decodes a PNG or JPG from memory into a raw
 * RGBA8 pixel buffer using CoreGraphics and ImageIO, auto-detecting the
 * format from the source. Returns a Vexspoke_arena() byte array the caller
 * releases via ImageMac_free(); width and height are written dest-last into
 * outW/outH. Procedural, no own state, no struct.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: Image_mac (system/image_mac.m)
 * ============================================================================
 * detect format (PNG, JPEG, etc)
 *
 * STRUCT FIELDS: none, procedural (operates on caller-owned encoded image
 * Bytes; returns a Vexspoke_arena() RGBA8 buffer the caller releases via ImageMac_free)
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - ImageMac_decode(fileData, fileSize, outW, outH)
 *   - ImageMac_free(rgbaData)
 * ============================================================================
 */


any ImageMac_decode(immutable fileData, bytes fileSize, bytes *outW, bytes *outH) {
    if (!fileData || fileSize == 0)
        return nullptr;

    CGDataProviderRef provider = CGDataProviderCreateWithData(nullptr, fileData, fileSize, nullptr);
    if (!provider)
        return nullptr;

    CGImageSourceRef source = CGImageSourceCreateWithDataProvider(provider, nullptr);
    CGDataProviderRelease(provider);
    
    if (!source)
        return nullptr;

    CGImageRef image = CGImageSourceCreateImageAtIndex(source, 0, nullptr);
    CFRelease(source);

    if (!image)
        return nullptr;

    bytes width = CGImageGetWidth(image);
    bytes height = CGImageGetHeight(image);
    
    bytes bytesPerPixel = 4;
    bytes bytesPerRow = bytesPerPixel * width;
    if (height == 0 || bytesPerRow > SIZE_MAX / height) {
        CGImageRelease(image);
        return nullptr;
    }

    any rgbaData = MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, height * bytesPerRow);
    
    if (rgbaData) {
        CGColorSpaceRef colorSpace = CGColorSpaceCreateDeviceRGB();
        CGContextRef context = CGBitmapContextCreate(rgbaData, width, height, 8, bytesPerRow, colorSpace,
                                                     kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big);
        
        if (context) {
            CGContextDrawImage(context, CGRectMake(0, 0, width, height), image);
            CGContextRelease(context);
        } else {
            MemoryArena_free(Vexspoke_arena(), rgbaData);
            rgbaData = nullptr;
        }
        CGColorSpaceRelease(colorSpace);
    }
    
    CGImageRelease(image);

    if (rgbaData) {
        if (outW)
            *outW = width;
        if (outH)
            *outH = height;
    }
    
    return rgbaData;
}

fn ImageMac_free(any rgbaData)
{
    MemoryArena_free(Vexspoke_arena(), rgbaData);
}
