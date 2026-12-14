/*
Copyright (c) 2024 - 2026 Americus Maximus

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#pragma once

#ifdef __WATCOMC__
#include <RendererModule.Export.hxx>
#else
#include "RendererModule.Export.hxx"
#endif

#include "DirectDraw.hxx"

#define DEFAULT_DEVICE_AVAIABLE_VIDEO_MEMORY    (16 * 1024 * 1024) /* ORIGINAL: 0x200000 (2 MB) */
#define DEFAULT_RENDERER_MODE                   (-1)
#define DEFAULT_RENDERER_SURFACE_STRIDE         (GRAPHICS_RESOLUTION_640 * sizeof(u16))
#define MAX_ACTIVE_SURFACE_COUNT                8
#define MAX_ACTIVE_UNKNOWN_COUNT                4
#define MAX_ACTIVE_USABLE_TEXTURE_FORMAT_COUNT  9
#define MAX_RENDERER_MATERIAL_COLOR_COUNT       2
#define MAX_UNKNOWN_COLOR_ARRAY_COUNT           16
#define MAX_UNKNOWN_COUNT                       (MAX_ACTIVE_UNKNOWN_COUNT + 2)
#define MAX_USABLE_TEXTURE_FORMAT_COUNT         (MAX_ACTIVE_USABLE_TEXTURE_FORMAT_COUNT + 2)
#define MIN_DEVICE_AVAIABLE_VIDEO_MEMORY        (16 * 1024 * 1024) /* ORIGINAL: 0x8000 (32 KB) */
#define RENDERER_SURFACE_ALIGNMENT_MASK         0xFFFFFF00
#define RENDERER_SURFACE_SIZE_MODIFIER          256
#define RENDERER_PALETTE_COLOR_COUNT            256
#define RENDERER_MAX_PALETTE_COUNT              16
#define RENDERER_MAX_PALETTE_INDEX              15

#define RENDERER_CULL_MODE_CLOCK_WISE           0x00000000
#define RENDERER_CULL_MODE_NONE                 0x00000001
#define RENDERER_CULL_MODE_COUNTER_CLOCK_WISE   0x80000000

#define MAX_RENDERER_LAMBDA_GROUP_COUNT         2
#define MAX_RENDERER_LAMBDA_GROUP_ITEM_COUNT    12
#define MAX_RENDERER_LAMBDA_ITEM_COUNT          8

namespace Renderer
{
    struct RendererTexture
    {
        u32 Width;                      // 0x00
        u32 Height;                     // 0x04
        u16* Data;                      // 0x08
        u16* Pixels;                    // 0x0C
        u16* Palette;                   // 0x10
        u32 Bits;                       // 0x14
        u32 Stride;                     // 0x18
        u32 Format1;                    // 0x1C
        u32 Format2;                    // 0x20
        u32 Size;                       // 0x24
        s32 PaletteCount;               // 0x28
        RendererTexture* Previous;      // 0x2C
    };

    struct DrawTriangleStructure
    {
        u16* Pixels;                    // 0x0
        void* Palette;                  // 0x4
        u32 Modifier;                   // 0x8
        u16* Start;                     // 0xC
        u16* End;                       // 0x10
        s32 CurrentU;                   // 0x14
        s32 CurrentV;                   // 0x18
        s32 StepU;                      // 0x1C
        s32 StepV;                      // 0x20
    };

    typedef void (*DrawHorizontalLineParametrizedFunction)(DrawTriangleStructure* params);
}

namespace RendererModule
{
    typedef void(*RendererModuleRendererLambda)(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    // Contains a list of lambdas to draw a triangle based on average alpha value of the triangle's vertexes.
    // Alpha values are in the range of (0..255) >> 5, which results in a range of (0..7) for the lambdas.
    struct RendererModuleRendererLambdaContainer
    {
        RendererModuleRendererLambda Lambdas[MAX_RENDERER_LAMBDA_ITEM_COUNT];
    };

    struct RendererModuleState
    {
        struct
        {
            GUID* ID;       // 0x6003e098
            GUID Value;     // 0x60040090
        } Device;

        struct
        {
            u32 Bits;       // 0x600400c0

            HRESULT Code;   // 0x6003e04c

            IDirectDraw2* Instance; // 0x6003e060

            struct
            {
                u32 Bits;   // 0x600400cc

                IDirectDrawSurface* Main; // 0x6003e064
                IDirectDrawSurface* Back; // 0x6003e068

                IDirectDrawSurface2* Active[MAX_ACTIVE_SURFACE_COUNT]; // 0x6003e06c

                IDirectDrawSurface2* Window; // 0x6003e08c
            } Surfaces;
        } DX;

        struct
        {
            struct
            {
                struct
                {
                    u32 Green;  // 0x6004137c
                    u32 Blue;   // 0x60041380
                    u32 Red;    // 0x60041384
                } Delta;

                u32 Green;      // 0x60041388
                u32 Blue;       // 0x6004138c
                u32 Red;        // 0x60041390
            } Colors;
        } Draw;

        struct
        {
            RendererModuleLambdaContainer Lambdas; // 0x600400a0
        } Lambdas;

        struct
        {
            BOOL IsActive;                  // 0x6003e0b0
            IDirectDrawSurface2* Surface;   // 0x6003e0b4

            RendererModuleWindowLock State; // 0x600400e4
        } Lock;

        HANDLE Mutex;               // 0x6003e090

        struct
        {
            struct
            {
                u32 Stride;         // 0x6003e104
                u32 Length;         // 0x6003e108
                u32 Width;          // 0x6003e10c
                u32 Height;         // 0x6003e110
                void* Surface;      // 0x6003e114
            } Active;

            // Contains doubled material color, example: (color << 16 | color)
            u32 Material;           // 0x6003e11c

            // Contains doubled material colors, example: (color << 16 | color)
            u32 Materials[MAX_RENDERER_MATERIAL_COLOR_COUNT]; // 0x60041340

            struct
            {
                u32* Unknown4;      // 0x60041348
                u32* Unknown3;      // 0x6004134c
                u32* Unknown2;      // 0x60041350
                u32* Unknown1;      // 0x60041354

                u16 UnknownValue1;  // 0x60041358
                u16 UnknownValue2;  // 0x6004135a
                u16 UnknownValue3;  // 0x6004135c
            } Colors;

            struct
            {
                void* Surface;      // 0x6003e0fc
                void* Allocated;    // 0x6003e100
            } Surface;

            struct
            {
                u32 Length;         // 0x6003e0f0
                s32 Width;          // 0x6003e0f4
                s32 Height;         // 0x6003e0f8
            } Settings;

            struct
            {
                RendererModuleRendererLambdaContainer* Active;  // 0x6003e12c
                u32 IndexGroup;     // 0x6003e130

                u32 Index;          // 0x60040118

                RendererModuleRendererLambdaContainer Configuration;    // 0x60040120

                RendererModuleRendererLambdaContainer Lambdas[MAX_RENDERER_LAMBDA_GROUP_COUNT][MAX_RENDERER_LAMBDA_GROUP_ITEM_COUNT];   // 0x60041040
            } Lambdas;
        } Renderer;

        struct
        {
            u32 CooperativeLevel;   // 0x6003e050
            BOOL IsWindowMode;      // 0x6003e054

            u32 MaxAvailableMemory; // 0x6003e05c
        } Settings;

        struct
        {
            s32 X0;                 // 0x6003e0b8
            s32 Y0;                 // 0x6003e0bc
            u32 Width;              // 0x6003e0c0
            u32 Height;             // 0x6003e0c4
            s32 X1;                 // 0x6003e0c8
            s32 Y1;                 // 0x6003e0cc
        } ViewPort;

        struct
        {
            Renderer::RendererTexture* Current; // 0x6003e0d0

            // NOTE. The *U and *V values below are inverted in the codebase.
            // Meaning *U variables hold *V values and vice versa.
            // It is too late to change this now...

            struct
            {
                u16* Pixels;                // 0x6003e0d4
                u16* Palette;               // 0x6003e0d8
                u32 ModifierV;              // 0x6003e0dc
                u32 ModifierU;              // 0x6003e0e0

                f32 WidthRatio1;            // 0x60040100

                f32 WidthAsFloat;           // 0x60040108
                u32 Width;                  // 0x6004010c
                f32 WidthSquaredAsFloat;    // 0x60040110
                u32 Height;                 // 0x60040114
            } Selected;

            u32 V;                          // 0x6004136c
            u32 U;                          // 0x60041370
        } Textures;

        struct
        {
            Renderer::RTLVX* Start;     // 0x60041374
        } Vertexes;

        struct
        {
            u16 Color;                  // 0x6003e358

            u32 DrawMode;               // 0x6003e0a8

            u16 Colors[16];             // 0x60041394
        } Quad;

        struct
        {
            u32 Width;                  // 0x600400c4
            u32 Height;                 // 0x600400c8
            u32 Bits;                   // 0x600400d0

            u32 Stride;                 // 0x600400e0

            HWND HWND;                  // 0x6003e048
        } Window;
    };

    extern RendererModuleState State;
    
    extern Renderer::DrawTriangleStructure DrawTriangleParams;  // 600413b4

    void Message(const char* format, ...);

    void CopyViewPortSurface(void* surface);

    u32 CalculateColor(u32 color, u32 fallback);
    void CalculateVertexColor(s32 x, s32 y, u32 color);
    u32 AcquireWeightedColorValue(u32 color, f32 modifier);

    u32 RendererClearGameWindow(void);
    void* AcquireRendererSurface(void);
    BOOL CALLBACK EnumerateRendererDevices(GUID* uid, LPSTR name, LPSTR description, LPVOID context);
    HRESULT CALLBACK EnumerateRendererDeviceModes(LPDDSURFACEDESC desc, LPVOID context);
    u32 AcquirePixelFormat(const DDPIXELFORMAT* format);
    u32 InitializeRendererDeviceLambdas(void);
    u32 ReleaseRendererWindow(void);
    u32 STDCALLAPI InitializeRendererDeviceExecute(const void*, const HWND hwnd, const u32 msg, const u32 wp, const u32 lp, HRESULT* result);
    u32 STDCALLAPI InitializeRendererDeviceSurfacesExecute(const void*, const HWND hwnd, const u32 msg, const u32 wp, const u32 lp, HRESULT* result);
    u32 STDCALLAPI ReleaseRendererDeviceExecute(const void*, const HWND hwnd, const u32 msg, const u32 wp, const u32 lp, HRESULT* result);
    void ReleaseRendererDeviceSurfaces(void);
    void SelectRendererColorMasks(const u32 bits);
    void SelectRendererSettings(const u32 width, const u32 height, const u32 bits);

    BOOL RendererSetPaletteTexturePixels(Renderer::RendererTexture* tex, const u32* pixels);
    void RendererSetPaletteTexturePalette(Renderer::RendererTexture* tex, const u32* palette);
    void RendererSetTexturePixelsA4R4G4B4(u32* dst, const u16* src, const u32 count);
    BOOL RendererSetTexturePixelsA1R5G6B5(u16* dst, const u16* src, const u32 count);
    void RendererSetTexturePixelsR5G6B5(u16* dst, const u16* src, const u32 count);
    BOOL RendererSetTexturePixelsR5G5B5(u16* dst, const u16* src, const u32 count);

    void SelectIndexedRendererLambdas();
    inline u32 AcquireNormal(const f32x3* a, const f32x3* b, const f32x3* c) { const s32 value = (s32)((b->X - a->X) * (c->Y - a->Y) - (c->X - a->X) * (b->Y - a->Y)); return *(u32*)&value; }
    void SelectRendererLambdas();
    void SelectRendererMaterial(const u32 value);
    void SetRendererShadeMode(const u32 mode);
    void SetRendererUnknownMode1(const u32 mode);
    void SetRendererUnknownMode2(const u32 mode);
    void SetRendererUnknownMode3(const u32 mode);
    void SetRendererUnknownMode4(const u32 mode, const u32 value);
    void SetActiveRendererLambda(RendererModuleRendererLambda lambda);
    void SetRendererDrawHorizontalLineDefaultFunction(Renderer::DrawHorizontalLineParametrizedFunction lambda);

    void DrawTriangleNone(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleVertexColor(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleUnknownMask1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleUnknownMask2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleUnknownMask3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlend1Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlend2Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlend3Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlend4Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlend1Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlend2Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlend3Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlend4Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendTransparentBlack1Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendTransparentBlack2Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendTransparentBlack3Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendTransparentBlack4Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendTransparentBlack1Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendTransparentBlack2Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendTransparentBlack3Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendTransparentBlack4Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendColorMask1Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask2Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask3Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask4Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendColorMask1Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask2Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask3Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask4Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendColorMask1Version3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask2Version3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask3Version3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask4Version3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendColorMask1Version4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask2Version4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask3Version4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask4Version4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTrianglePaletteTextureVersion1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureVersion2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureVersion3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureVersion4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTrianglePaletteTextureNoLastIndexVersion1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureNoLastIndexVersion2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureNoLastIndexVersion3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureNoLastIndexVersion4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTrianglePaletteTextureBlendColorMask1Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureBlendColorMask1Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureBlendColorMask1Version3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTrianglePaletteTextureBlendColorMask1Version4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendColorMask5Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask5Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendColorMask6Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask6Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureBlendColorMask7Version1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureBlendColorMask7Version2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawQuadVertexColor(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c, Renderer::RTLVX* d);
    void DrawQuadColorMask1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c, Renderer::RTLVX* d);
    void DrawQuadTextureDiagonal(Renderer::RTLVX* a, Renderer::RTLVX* c);
    void DrawQuadViewPortTexture(Renderer::RTLVX* vertex);
    void DrawQuadColorMask2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c, Renderer::RTLVX* d);

    void DrawTriangleVertexColor15Bit(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleVertexColor16Bit(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawTriangleTextureVertexColorGradient1(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureVertexColorGradient2(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureVertexColorGradient3(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
    void DrawTriangleTextureVertexColorGradient4(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);

    void DrawHorizontalLineTextureDefault(Renderer::DrawTriangleStructure* params);
    void DrawTriangleTextureDefault(Renderer::RTLVX* a, Renderer::RTLVX* b, Renderer::RTLVX* c);
}
