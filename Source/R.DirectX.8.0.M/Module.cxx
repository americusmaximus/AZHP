/*
Copyright (c) 2023 - 2026 Americus Maximus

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

#include "Graphics.Basic.hxx"
#include "Mathematics.Basic.hxx"
#include "Module.hxx"
#include "RendererValues.hxx"
#include "Settings.hxx"

using namespace Mathematics;
using namespace Renderer;
using namespace RendererModuleValues;
using namespace Settings;

namespace RendererModule
{
    // 0x60001000
    // a.k.a. THRASH_about
    DLLAPI RendererModuleDescriptor* STDCALLAPI AcquireDescriptor(void)
    {
        ModuleDescriptor.Version = RendererVersion;

        ModuleDescriptor.Caps = RENDERER_MODULE_CAPS_UNKNOWN | RENDERER_MODULE_CAPS_WINDOWED | RENDERER_MODULE_CAPS_LINE_WIDTH
            | (((State.Device.Capabilities.IsPowerOfTwoTexturesHeight & 1) << 3) | ((State.Device.Capabilities.IsPowerOfTwoTexturesWidth & 1) << 2) | ((State.Device.Capabilities.IsSquareOnlyTextures & 1) << 1));

        ModuleDescriptor.MinimumTextureWidth = State.Device.Capabilities.MinTextureWidth;
        ModuleDescriptor.MaximumTextureWidth = State.Device.Capabilities.MaxTextureWidth;
        ModuleDescriptor.MultipleTextureWidth = State.Device.Capabilities.MultipleTextureWidth;
        ModuleDescriptor.MinimumTextureHeight = State.Device.Capabilities.MinTextureHeight;
        ModuleDescriptor.MaximumTextureHeight = State.Device.Capabilities.MaxTextureHeight;
        ModuleDescriptor.MultipleTextureHeight = State.Device.Capabilities.MultipleTextureHeight;
        ModuleDescriptor.MaximumSimultaneousTextures = State.Device.Capabilities.MaximumSimultaneousTextures;

        ModuleDescriptor.SubType = State.Device.SubType;

        ModuleDescriptor.Signature = RENDERER_MODULE_SIGNATURE_D3D8;

        ModuleDescriptor.Size = sizeof(RendererModuleDescriptor2);
        ModuleDescriptor.ClipAlign = 0;
        ModuleDescriptor.DXV = RENDERER_MODULE_VERSION_DX8;
        ModuleDescriptor.Author = RENDERER_MODULE_AUTHOR;
        ModuleDescriptor.ActiveTextureFormatStatesCount = MAX_USABLE_TEXTURE_FORMAT_COUNT;
        ModuleDescriptor.TextureFormatStates = RendererTextureFormatStates;
        ModuleDescriptor.ActiveUnknownValuesCount = MAX_ACTIVE_UNKNOWN_COUNT;
        ModuleDescriptor.UnknownValues = UnknownArray06;
        ModuleDescriptor.Capabilities.Capabilities = ModuleDescriptorDeviceCapabilities;

        strcpy(ModuleDescriptor.Name, RENDERER_MODULE_NAME);

        AcquireRendererModuleDescriptor((RendererModuleDescriptor*)&ModuleDescriptor, ENVIRONMENT_SECTION_NAME);

        return (RendererModuleDescriptor*)&ModuleDescriptor;
    }

    // 0x600012d0
    // a.k.a. THRASH_clearwindow
    DLLAPI u32 STDCALLAPI ClearGameWindow(void)
    {
        return ClearRendererViewPort(State.ViewPort.X0,
            State.ViewPort.Y0, State.ViewPort.X1, State.ViewPort.Y1, State.Window.IsWindow);
    }

    // 0x600013f0
    // a.k.a. THRASH_clip
    DLLAPI u32 STDCALLAPI ClipGameWindow(const s32 x0, const s32 y0, const s32 x1, const s32 y1)
    {
        State.ViewPort.X0 = x0;
        State.ViewPort.Y0 = y0;
        State.ViewPort.X1 = x1 - x0;
        State.ViewPort.Y1 = y1 - y0;

        RenderPackets();
        AttemptRenderPackets();

        D3DVIEWPORT8 vp;
        ZeroMemory(&vp, sizeof(D3DVIEWPORT8));

        vp.X = x0;
        vp.Y = y0;
        vp.Width = x1 - x0;
        vp.Height = y1 - y0;
        vp.MinZ = 0.0f;
        vp.MaxZ = 1.0f;

        if (State.DX.Device->SetViewport(&vp) != D3D_OK)
        {
            BeginRendererScene();

            return RENDERER_MODULE_FAILURE;
        }

        BeginRendererScene();

        return RENDERER_MODULE_SUCCESS;
    }

    // 0x60001630
    // a.k.a. THRASH_createwindow
    // NOTE: Never being called by the application.
    DLLAPI u32 STDCALLAPI CreateGameWindow(const u32 width, const u32 height, const u32 format, const u32 options)
    {
        // TODO NOT IMPLEMENTED

        return RENDERER_MODULE_FAILURE;
    }

    // 0x60001840
    // a.k.a. THRASH_destroywindow
    // NOTE: Never being called by the application.
    DLLAPI u32 STDCALLAPI DestroyGameWindow(const u32 indx)
    {
        // TODO NOT IMPLEMENTED

        return RENDERER_MODULE_FAILURE;
    }

    // 0x60002aa0
    // a.k.a. THRASH_drawline
    DLLAPI void STDCALLAPI DrawLine(RVX* a, RVX* b)
    {
        State.Data.Counters.Lines++;

        if (AreRenderPacketsComplete(D3DPT_LINELIST, 2)) { RenderScene(); }

        if (State.Data.Packets.Count == 0)
        {
            State.Data.Packets.Packets[0].Type = D3DPT_LINELIST;
            State.Data.Packets.Packets[0].Count = 1;
            State.Data.Packets.Packets[0].Size = 2;

            State.Data.Packets.Count = 1;
        }
        else if (State.Data.Packets.Packets[State.Data.Packets.Count].Type == D3DPT_LINELIST)
        {
            State.Data.Packets.Packets[State.Data.Packets.Count].Count++;
            State.Data.Packets.Packets[State.Data.Packets.Count].Size += 2;
        }
        else
        {
            State.Data.Packets.Packets[State.Data.Packets.Count].Type = D3DPT_LINELIST;
            State.Data.Packets.Packets[State.Data.Packets.Count].Count = 1;
            State.Data.Packets.Packets[State.Data.Packets.Count].Size = 2;

            State.Data.Packets.Count++;
        }

        BYTE* lock = NULL;
        State.Data.Vertexes.Buffer->Lock(State.Data.Vertexes.Count * RendererVertexSize,
            RendererVertexSize * 2, &lock, D3DLOCK_NOOVERWRITE);

        RTLVX* va = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 0));
        RTLVX* vb = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 1));

        CopyMemory(va, a, RendererVertexSize);
        CopyMemory(vb, b, RendererVertexSize);

        UpdateVertex(va);
        UpdateVertex(vb);

        State.Data.Vertexes.Buffer->Unlock();

        State.Data.Vertexes.Count += 2;
    }

    // 0x60002be0
    // a.k.a. THRASH_drawlinemesh
    DLLAPI void STDCALLAPI DrawLineMesh(const u32 count, RVX* vertexes, const u32* indexes)
    {
        State.Data.Counters.Lines += count;

        u32 indxA = 0, indxB = 1;

        for (u32 x = 0; x < count; x++)
        {
            if (indexes != NULL)
            {
                switch (RendererIndexSize)
                {
                case RENDERER_MODULE_INDEX_SIZE_1:
                {
                    indxA = ((u8*)indexes)[x * 2 + 0];
                    indxB = ((u8*)indexes)[x * 2 + 1]; break;
                }
                case RENDERER_MODULE_INDEX_SIZE_2:
                case RENDERER_MODULE_INDEX_SIZE_8:
                {
                    indxA = ((u16*)indexes)[x * 2 + 0];
                    indxB = ((u16*)indexes)[x * 2 + 1]; break;
                }
                case RENDERER_MODULE_INDEX_SIZE_4:
                {
                    indxA = ((u32*)indexes)[x * 2 + 0];
                    indxB = ((u32*)indexes)[x * 2 + 1]; break;
                }
                }
            }

            RVX* a = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxA));
            RVX* b = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxB));

            DrawLine(a, b);

            if (indexes == NULL) { indxA += 2; indxB += 2; }
        }
    }

    // 0x60003000
    // a.k.a. THRASH_drawlinestrip
    DLLAPI void STDCALLAPI DrawLineStrip(const u32 count, RVX* vertexes)
    {
        RTLVX* points = (RTLVX*)vertexes;

        for (u32 x = 0; x < count; x++) { DrawLine((RVX*)&points[x + 0], (RVX*)&points[x + 1]); }
    }

    // 0x60002c70
    // a.k.a. THRASH_drawlinestrip
    // NOTE: Never being called by the application.
    DLLAPI void STDCALLAPI DrawLineStrips(const u32 count, RVX* vertexes, const u32* indexes)
    {
        State.Data.Counters.Lines++;

        if (count <= 1) { return; }

        if ((count % 2) == 0)
        {
            if (AreRenderPacketsComplete(D3DPT_LINESTRIP, count + 1)) { RenderScene(); }

            State.Data.Packets.Packets[State.Data.Packets.Count].Type = D3DPT_LINESTRIP;
            State.Data.Packets.Packets[State.Data.Packets.Count].Count = count;
            State.Data.Packets.Packets[State.Data.Packets.Count].Size = count + 1;

            State.Data.Packets.Count++;

            BYTE* lock = NULL;
            State.Data.Vertexes.Buffer->Lock(State.Data.Vertexes.Count * RendererVertexSize,
                RendererVertexSize * (count + 1), &lock, D3DLOCK_NOOVERWRITE);

            u32 indx = 0;
            for (u32 x = 0; x < count + 1; x++)
            {
                if (indexes != NULL)
                {
                    switch (RendererIndexSize)
                    {
                    case RENDERER_MODULE_INDEX_SIZE_1: { indx = ((u8*)indexes)[x]; break; }
                    case RENDERER_MODULE_INDEX_SIZE_2:
                    case RENDERER_MODULE_INDEX_SIZE_8: { indx = ((u16*)indexes)[x]; break; }
                    case RENDERER_MODULE_INDEX_SIZE_4: { indx = ((u32*)indexes)[x]; break; }
                    }
                }

                RTLVX* src = (RTLVX*)((addr)vertexes + (addr)(RendererVertexSize * indx));
                RTLVX* dst = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * x));

                CopyMemory(dst, src, RendererVertexSize);
                UpdateVertex(dst);

                if (indexes == NULL) { indx++; }
            }

            State.Data.Vertexes.Buffer->Unlock();

            State.Data.Vertexes.Count += count + 1;
        }
    }

    // 0x60002dc0
    // a.k.a. THRASH_drawpoint
    DLLAPI void STDCALLAPI DrawPoint(RVX* vertex)
    {
        State.Data.Counters.Points++;

        if (AreRenderPacketsComplete(D3DPT_POINTLIST, 1)) { RenderScene(); }

        if (State.Data.Packets.Count == 0)
        {
            State.Data.Packets.Packets[0].Type = D3DPT_POINTLIST;
            State.Data.Packets.Packets[0].Count = 1;
            State.Data.Packets.Packets[0].Size = 1;

            State.Data.Packets.Count = 1;
        }
        else if (State.Data.Packets.Packets[State.Data.Packets.Count].Type == D3DPT_POINTLIST)
        {
            State.Data.Packets.Packets[State.Data.Packets.Count].Count++;
            State.Data.Packets.Packets[State.Data.Packets.Count].Size++;
        }
        else
        {
            State.Data.Packets.Packets[State.Data.Packets.Count].Type = D3DPT_POINTLIST;
            State.Data.Packets.Packets[State.Data.Packets.Count].Count = 1;
            State.Data.Packets.Packets[State.Data.Packets.Count].Size = 1;

            State.Data.Packets.Count = State.Data.Packets.Count + 1;
        }

        BYTE* lock = NULL;
        State.Data.Vertexes.Buffer->Lock(State.Data.Vertexes.Count * RendererVertexSize,
            RendererVertexSize, &lock, D3DLOCK_NOOVERWRITE);

        CopyMemory(lock, vertex, RendererVertexSize);

        UpdateVertex((RTLVX*)lock);

        State.Data.Vertexes.Buffer->Unlock();

        State.Data.Vertexes.Count++;
    }

    // 0x60002ec0
    // a.k.a. THRASH_drawpointmesh
    DLLAPI void STDCALLAPI DrawPointMesh(const u32 count, RVX* vertexes, const u32* indexes)
    {
        State.Data.Counters.Points += count;

        u32 indx = 0;
        for (u32 x = 0; x < count; x++)
        {
            if (indexes != NULL)
            {
                switch (RendererIndexSize)
                {
                case RENDERER_MODULE_INDEX_SIZE_1: { indx = ((u8*)indexes)[x]; break; }
                case RENDERER_MODULE_INDEX_SIZE_2:
                case RENDERER_MODULE_INDEX_SIZE_8: { indx = ((u16*)indexes)[x]; break; }
                case RENDERER_MODULE_INDEX_SIZE_4: { indx = ((u32*)indexes)[x]; break; }
                }
            }

            DrawPoint((RVX*)((addr)vertexes + (addr)(RendererVertexSize * indx)));

            if (indexes == NULL) { indx++; }
        }
    }

    // 0x60003030
    // a.k.a. THRASH_drawpointstrip
    DLLAPI void STDCALLAPI DrawPointStrip(const u32 count, RVX* vertexes)
    {
        RTLVX* points = (RTLVX*)vertexes;

        for (u32 x = 0; x < count; x++) { DrawPoint((RVX*)&points[x]); }
    }

    // 0x60002790
    // a.k.a. THRASH_drawquad
    DLLAPI void STDCALLAPI DrawQuad(RVX* a, RVX* b, RVX* c, RVX* d)
    {
        State.Data.Counters.Quads++;

        if (AreRenderPacketsComplete(D3DPT_TRIANGLELIST, 6)) { RenderScene(); }

        if (State.Data.Packets.Count == 0)
        {
            State.Data.Packets.Packets[0].Type = D3DPT_TRIANGLELIST;
            State.Data.Packets.Packets[0].Count = 2;
            State.Data.Packets.Packets[0].Size = 6;

            State.Data.Packets.Count = 1;
        }
        else if (State.Data.Packets.Packets[State.Data.Packets.Count].Type == D3DPT_TRIANGLELIST)
        {
            State.Data.Packets.Packets[State.Data.Packets.Count].Count += 2;
            State.Data.Packets.Packets[State.Data.Packets.Count].Size += 6;
        }
        else
        {
            State.Data.Packets.Packets[State.Data.Packets.Count].Type = D3DPT_TRIANGLELIST;
            State.Data.Packets.Packets[State.Data.Packets.Count].Count = 2;
            State.Data.Packets.Packets[State.Data.Packets.Count].Size = 6;

            State.Data.Packets.Count++;
        }

        BYTE* lock = NULL;
        State.Data.Vertexes.Buffer->Lock(State.Data.Vertexes.Count * RendererVertexSize,
            RendererVertexSize * 6, &lock, D3DLOCK_NOOVERWRITE);

        {
            RTLVX* va = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 0));
            RTLVX* vb = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 1));
            RTLVX* vc = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 2));

            CopyMemory(va, a, RendererVertexSize);
            CopyMemory(vb, b, RendererVertexSize);
            CopyMemory(vc, c, RendererVertexSize);

            UpdateVertex(va);
            UpdateVertex(vb);
            UpdateVertex(vc);
        }

        {
            RTLVX* va = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 3));
            RTLVX* vc = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 4));
            RTLVX* vd = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 5));

            CopyMemory(va, a, RendererVertexSize);
            CopyMemory(vc, c, RendererVertexSize);
            CopyMemory(vc, d, RendererVertexSize);

            UpdateVertex(va);
            UpdateVertex(vc);
            UpdateVertex(vd);
        }

        State.Data.Vertexes.Buffer->Unlock();

        State.Data.Vertexes.Count += 6;
    }

    // 0x600029b0
    // a.k.a. THRASH_drawquadmesh
    DLLAPI void STDCALLAPI DrawQuadMesh(const u32 count, RVX* vertexes, const u32* indexes)
    {
        State.Data.Counters.Quads += count;

        u32 indxA = 0, indxB = 1, indxC = 2, indxD = 3;

        for (u32 x = 0; x < count; x++)
        {
            if (indexes != NULL)
            {
                switch (RendererIndexSize)
                {
                case RENDERER_MODULE_INDEX_SIZE_1:
                {
                    indxA = ((u8*)indexes)[x * 4 + 0];
                    indxB = ((u8*)indexes)[x * 4 + 1];
                    indxC = ((u8*)indexes)[x * 4 + 2];
                    indxD = ((u8*)indexes)[x * 4 + 3]; break;
                }
                case RENDERER_MODULE_INDEX_SIZE_2:
                case RENDERER_MODULE_INDEX_SIZE_8:
                {
                    indxA = ((u16*)indexes)[x * 4 + 0];
                    indxB = ((u16*)indexes)[x * 4 + 1];
                    indxC = ((u16*)indexes)[x * 4 + 2];
                    indxD = ((u16*)indexes)[x * 4 + 3]; break;
                }
                case RENDERER_MODULE_INDEX_SIZE_4:
                {
                    indxA = ((u32*)indexes)[x * 4 + 0];
                    indxB = ((u32*)indexes)[x * 4 + 1];
                    indxC = ((u32*)indexes)[x * 4 + 2];
                    indxD = ((u32*)indexes)[x * 4 + 3]; break;
                }
                }
            }

            RVX* a = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxA));
            RVX* b = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxB));
            RVX* c = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxC));
            RVX* d = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxD));

            DrawQuad(a, b, c, d);

            if (indexes == NULL)
            {
                indxA += 4; indxB += 4; indxC += 4; indxD += 4;
            }
        }
    }

    // 0x60001960
    // a.k.a. THRASH_drawsprite
    // NOTE: Never being called by the application.
    DLLAPI void STDCALLAPI DrawSprite(RVX* a, RVX* b)
    {
        RTLVX2 c, d;

        CopyMemory(&c, b, RendererVertexSize);
        CopyMemory(&d, b, RendererVertexSize);

        c.XYZ.Y = ((RTLVX*)a)->XYZ.Y;
        c.UV1.Y = ((RTLVX*)a)->UV.Y;

        d.XYZ.X = ((RTLVX*)a)->XYZ.X;
        d.UV1.X = ((RTLVX*)a)->UV.X;

        DrawQuad(a, (RVX*)&c, b, (RVX*)&d);
    }

    // 0x600019e0
    // a.k.a. THRASH_drawspritemesh
    // NOTE: Never being called by the application.
    DLLAPI void STDCALLAPI DrawSpriteMesh(const u32 count, RVX* vertexes, const u32* indexes)
    {
        for (u32 x = 0; x < count; x++)
        {
            u32 indxA = 0, indxB = 0;

            switch (RendererIndexSize)
            {
            case RENDERER_MODULE_INDEX_SIZE_1:
            {
                indxA = ((u8*)indexes)[x * 2 + 0];
                indxB = ((u8*)indexes)[x * 2 + 1]; break;
            }
            case RENDERER_MODULE_INDEX_SIZE_2:
            case RENDERER_MODULE_INDEX_SIZE_8:
            {
                indxA = ((u16*)indexes)[x * 2 + 0];
                indxB = ((u16*)indexes)[x * 2 + 1]; break;
            }
            case RENDERER_MODULE_INDEX_SIZE_4:
            {
                indxA = ((u32*)indexes)[x * 2 + 0];
                indxB = ((u32*)indexes)[x * 2 + 1]; break;
            }
            }

            DrawSprite((RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxA)),
                (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxB)));
        }
    }

    // 0x60002290
    // a.k.a. THRASH_drawtri
    DLLAPI void STDCALLAPI DrawTriangle(RVX* a, RVX* b, RVX* c)
    {
        if (State.Settings.Cull == RENDERER_CULL_MODE_NONE
            || (AcquireNormal((f32x3*)a, (f32x3*)b, (f32x3*)c) & RENDERER_CULL_MODE_COUNTER_CLOCK_WISE) != State.Settings.Cull)
        {
            State.Data.Counters.Triangles++;

            if (AreRenderPacketsComplete(D3DPT_TRIANGLELIST, 3)) { RenderScene(); }

            if (State.Data.Packets.Count == 0)
            {
                State.Data.Packets.Packets[0].Type = D3DPT_TRIANGLELIST;
                State.Data.Packets.Packets[0].Count = 1;
                State.Data.Packets.Packets[0].Size = 3;

                State.Data.Packets.Count = 1;
            }
            else if (State.Data.Packets.Packets[State.Data.Packets.Count].Type == D3DPT_TRIANGLELIST)
            {
                State.Data.Packets.Packets[State.Data.Packets.Count].Count++;
                State.Data.Packets.Packets[State.Data.Packets.Count].Size += 3;
            }
            else
            {
                State.Data.Packets.Packets[State.Data.Packets.Count].Type = D3DPT_TRIANGLELIST;
                State.Data.Packets.Packets[State.Data.Packets.Count].Count = 1;
                State.Data.Packets.Packets[State.Data.Packets.Count].Size = 3;

                State.Data.Packets.Count++;
            }

            BYTE* lock = NULL;
            State.Data.Vertexes.Buffer->Lock(State.Data.Vertexes.Count * RendererVertexSize,
                RendererVertexSize * 3, &lock, D3DLOCK_NOOVERWRITE);

            RTLVX* va = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 0));
            RTLVX* vb = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 1));
            RTLVX* vc = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * 2));

            CopyMemory(va, a, RendererVertexSize);
            CopyMemory(vb, b, RendererVertexSize);
            CopyMemory(vc, c, RendererVertexSize);

            UpdateVertex(va);
            UpdateVertex(vb);
            UpdateVertex(vc);

            State.Data.Vertexes.Buffer->Unlock();

            State.Data.Vertexes.Count += 3;
        }
    }

    // 0x60002fd0
    // a.k.a. THRASH_drawtrifan
    DLLAPI void STDCALLAPI DrawTriangleFan(const u32 count, RVX* vertexes)
    {
        const RTLVX* points = (RTLVX*)vertexes;

        for (u32 x = 0; x < count; x++) { DrawTriangle(vertexes, (RVX*)&points[x + 1], (RVX*)&points[x + 2]); }
    }

    // 0x60002650
    // a.k.a. THRASH_drawtrifan
    DLLAPI void STDCALLAPI DrawTriangleFans(const u32 count, RVX* vertexes, const u32* indexes)
    {
        State.Data.Counters.Fans++;

        if (AreRenderPacketsComplete(D3DPT_TRIANGLEFAN, count + 2)) { RenderScene(); }

        State.Data.Packets.Packets[State.Data.Packets.Count].Type = D3DPT_TRIANGLEFAN;
        State.Data.Packets.Packets[State.Data.Packets.Count].Count = count;
        State.Data.Packets.Packets[State.Data.Packets.Count].Size = count + 2;

        State.Data.Packets.Count++;

        BYTE* lock = NULL;
        State.Data.Vertexes.Buffer->Lock(State.Data.Vertexes.Count * RendererVertexSize,
            RendererVertexSize * (count + 2), &lock, D3DLOCK_NOOVERWRITE);

        u32 indx = 0;
        for (u32 x = 0; x < count + 2; x++)
        {
            if (indexes != NULL)
            {
                switch (RendererIndexSize)
                {
                case RENDERER_MODULE_INDEX_SIZE_1: { indx = ((u8*)indexes)[x]; break; }
                case RENDERER_MODULE_INDEX_SIZE_2:
                case RENDERER_MODULE_INDEX_SIZE_8: { indx = ((u16*)indexes)[x]; break; }
                case RENDERER_MODULE_INDEX_SIZE_4: { indx = ((u32*)indexes)[x]; break; }
                }
            }

            RTLVX* src = (RTLVX*)((addr)vertexes + (addr)(RendererVertexSize * indx));
            RTLVX* dst = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * x));

            CopyMemory(dst, src, RendererVertexSize);
            UpdateVertex(dst);

            if (indexes == NULL) { indx++; }
        }

        State.Data.Vertexes.Buffer->Unlock();

        State.Data.Vertexes.Count += count + 2;
    }

    // 0x60002460
    // a.k.a. THRASH_drawtrimesh
    DLLAPI void STDCALLAPI DrawTriangleMesh(const u32 count, RVX* vertexes, const u32* indexes)
    {
        State.Data.Counters.Triangles += count;

        u32 indxA = 0, indxB = 1, indxC = 2;

        for (u32 x = 0; x < count; x++)
        {
            if (indexes != NULL)
            {
                switch (RendererIndexSize)
                {
                case RENDERER_MODULE_INDEX_SIZE_1:
                {
                    indxA = ((u8*)indexes)[x * 3 + 0];
                    indxB = ((u8*)indexes)[x * 3 + 1];
                    indxC = ((u8*)indexes)[x * 3 + 2]; break;
                }
                case RENDERER_MODULE_INDEX_SIZE_2:
                case RENDERER_MODULE_INDEX_SIZE_8:
                {
                    indxA = ((u16*)indexes)[x * 3 + 0];
                    indxB = ((u16*)indexes)[x * 3 + 1];
                    indxB = ((u16*)indexes)[x * 3 + 2]; break;
                }
                case RENDERER_MODULE_INDEX_SIZE_4:
                {
                    indxA = ((u32*)indexes)[x * 3 + 0];
                    indxB = ((u32*)indexes)[x * 3 + 1];
                    indxB = ((u32*)indexes)[x * 3 + 2]; break;
                }
                }
            }

            RVX* a = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxA));
            RVX* b = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxB));
            RVX* c = (RVX*)((addr)vertexes + (addr)(RendererVertexSize * indxC));

            DrawTriangle(a, b, c);

            if (indexes == NULL) { indxA += 3; indxB += 3; indxC += 3; }
        }
    }

    // 0x60002f80
    // a.k.a. THRASH_drawtristrip
    DLLAPI void STDCALLAPI DrawTriangleStrip(const u32 count, RVX* vertexes)
    {
        u32 offset = 0;

        for (u32 x = 0; x < count; x += 2)
        {
            {
                RTLVX* a = &((RTLVX*)vertexes)[offset + 0];
                RTLVX* b = &((RTLVX*)vertexes)[offset + 1];
                RTLVX* c = &((RTLVX*)vertexes)[offset + 2];

                DrawTriangle((RVX*)a, (RVX*)b, (RVX*)c);
            }

            if (x + 2 < count) { return; }

            {
                RTLVX* a = &((RTLVX*)vertexes)[offset + 0];
                RTLVX* b = &((RTLVX*)vertexes)[offset + 3];
                RTLVX* c = &((RTLVX*)vertexes)[offset + 2];

                DrawTriangle((RVX*)a, (RVX*)b, (RVX*)c);
            }

            offset += 2;
        }
    }

    // 0x60002510
    // a.k.a. THRASH_drawtristrip
    DLLAPI void STDCALLAPI DrawTriangleStrips(const u32 count, RVX* vertexes, const u32* indexes)
    {
        State.Data.Counters.Strips++;

        if (AreRenderPacketsComplete(D3DPT_TRIANGLESTRIP, count + 2)) { RenderScene(); }

        State.Data.Packets.Packets[State.Data.Packets.Count].Type = D3DPT_TRIANGLESTRIP;
        State.Data.Packets.Packets[State.Data.Packets.Count].Count = count;
        State.Data.Packets.Packets[State.Data.Packets.Count].Size = count + 2;

        State.Data.Packets.Count++;

        BYTE* lock = NULL;
        State.Data.Vertexes.Buffer->Lock(State.Data.Vertexes.Count * RendererVertexSize,
            RendererVertexSize * (count + 2), &lock, D3DLOCK_NOOVERWRITE);

        u32 indx = 0;
        for (u32 x = 0; x < count + 2; x++)
        {
            if (indexes != NULL)
            {
                switch (RendererIndexSize)
                {
                case RENDERER_MODULE_INDEX_SIZE_1: { indx = ((u8*)indexes)[x]; break; }
                case RENDERER_MODULE_INDEX_SIZE_2:
                case RENDERER_MODULE_INDEX_SIZE_8: { indx = ((u16*)indexes)[x]; break; }
                case RENDERER_MODULE_INDEX_SIZE_4: { indx = ((u32*)indexes)[x]; break; }
                }
            }

            RTLVX* src = (RTLVX*)((addr)vertexes + (addr)(RendererVertexSize * indx));
            RTLVX* dst = (RTLVX*)((addr)lock + (addr)(RendererVertexSize * x));

            CopyMemory(dst, src, RendererVertexSize);
            UpdateVertex(dst);

            if (indexes == NULL) { indx++; }
        }

        State.Data.Vertexes.Buffer->Unlock();
        State.Data.Vertexes.Count += count + 2;
    }

    // 0x60001300
    // a.k.a. THRASH_flushwindow
    DLLAPI u32 STDCALLAPI FlushGameWindow(void)
    {
        if (!State.Scene.IsActive) { return RENDERER_MODULE_FAILURE; }

        if (State.DX.Device != NULL)
        {
            RenderPackets();
            State.Scene.IsActive = State.DX.Device->EndScene() != D3D_OK;
        }

        return State.Scene.IsActive;
    }
    
    // 0x600030d0
    // a.k.a. THRASH_getstate
    DLLAPI u32 STDCALLAPI AcquireState(const u32 state)
    {
        const s32 indx = AcquireRendererStateIndex(state & RENDERER_MODULE_SELECT_STATE_MASK);

        return indx >= 0 ? State.Renderer.States[indx].Values[MAKETEXTURESTAGEVALUE(state)] : indx;
    }

    // 0x60001800
    // a.k.a. THRASH_getwindowtexture
    DLLAPI RendererTexture* STDCALLAPI AcquireGameWindowTexture(const u32 indx)
    {
        return (indx >= MIN_WINDOW_INDEX
            || indx < (State.Window.Count + MIN_WINDOW_INDEX)
            || State.Windows[indx].Texture == NULL)
            ? NULL : &State.Windows[indx].Details;
    }

    // 0x60003060
    // a.k.a. THRASH_idle
    DLLAPI void STDCALLAPI Idle(void) { return; }

    // 0x60003740
    // a.k.a. THRASH_init
    DLLAPI u32 STDCALLAPI Init(void)
    {
        InitializeSettings();

        if (State.DX.Instance == NULL)
        {
            State.DX.Instance = Direct3DCreate8(D3D_SDK_VERSION);

            if (State.DX.Instance == NULL) { return RENDERER_MODULE_FAILURE; }
        }

        AcquireRendererDeviceCount();
        AcquireRendererDeviceFormats();
        InitializeRendererStates();

        if (State.Lambdas.Lambdas.Execute != NULL)
        {
            State.Lambdas.Lambdas.Execute(RENDERER_MODULE_WINDOW_MESSAGE_INITIALIZE_DEVICE,
                (RENDERERMODULEEXECUTECALLBACK)InitializeRendererDeviceExecute);
            State.Lambdas.Lambdas.Execute(RENDERER_MODULE_WINDOW_MESSAGE_INITIALIZE_SURFACES,
                (RENDERERMODULEEXECUTECALLBACK)InitializeRendererDeviceSurfacesExecute);
        }

        atexit(ReleaseRendererModule);

        for (u32 x = 0; x < MAX_OUTPUT_FOG_ALPHA_COUNT; x++)
        {
            RendererFogAlphas[x] = MAX_OUTPUT_FOG_ALPHA_VALUE - x;
        }

        for (u32 x = 0; x < MAX_WINDOW_COUNT; x++)
        {
            State.Windows[x].Texture = NULL;
            State.Windows[x].Stencil = NULL;

            ZeroMemory(&State.Windows[x].Details, sizeof(RendererTexture));
        }

        State.DX.IsInit = TRUE;

        return State.Devices.Count;
    }

    // 0x60004f10
    // a.k.a. THRASH_is
    DLLAPI u32 STDCALLAPI Is(void)
    {
        return RENDERER_MODULE_DX8_ACCELERATION_AVAILABLE;
    }

    // 0x600014c0
    // a.k.a. THRASH_lockwindow
    DLLAPI RendererModuleWindowLock* STDCALLAPI LockGameWindow(void)
    {
        if (State.Window.Surface == NULL || State.Window.Index == 1
            || State.Window.Index == 3 || MIN_WINDOW_INDEX <= State.Window.Index) {
            return NULL;
        }

        if (State.Lock.IsActive) { UnlockGameWindow(NULL); }

        if (State.Scene.IsActive) { AttemptRenderPackets(); }

        if (State.Lambdas.Lambdas.LockWindow != NULL) { State.Lambdas.Lambdas.LockWindow(TRUE); }

        IDirect3DSurface8* surface = State.DX.Surfaces.Surfaces[State.Window.Index];

        D3DLOCKED_RECT lock;
        ZeroMemory(&lock, sizeof(D3DLOCKED_RECT));

        if (surface->LockRect(&lock, NULL, D3DLOCK_NONE) == D3D_OK)
        {
            D3DSURFACE_DESC desc;
            ZeroMemory(&desc, sizeof(D3DSURFACE_DESC));

            surface->GetDesc(&desc);

            State.Lock.State.Data = lock.pBits;
            State.Lock.State.Stride = lock.Pitch;
            State.Lock.State.Format = AcquireRendererDeviceFormat(desc.Format);
            State.Lock.State.Width = desc.Width;
            State.Lock.State.Height = desc.Height;

            State.Lock.Surface = surface;

            State.Lock.IsActive = TRUE;

            return &State.Lock.State;
        }

        return NULL;
    }

    // 0x60001310
    // a.k.a. THRASH_pageflip
    DLLAPI void STDCALLAPI ToggleGameWindow(void)
    {
        FlushGameWindow();

        if (State.Lock.IsActive) { LOGERROR("pageflip called while buffer was locked\n"); }

        ToggleRenderer();

        State.Data.Counters.Triangles = 0;
        State.Data.Counters.Quads = 0;
        State.Data.Counters.Lines = 0;
        State.Data.Counters.Strips = 0;
        State.Data.Counters.Fans = 0;
        State.Data.Counters.Points = 0;

        BeginRendererScene();
    }

    // 0x60003070
    // a.k.a. THRASH_readrect
    DLLAPI u32 STDCALLAPI ReadRectangle(const u32 x, const u32 y, const u32 width, const u32 height, u32* pixels)
    {
        return ReadRectangles(x, y, width, height, pixels, 0);
    }

    // 0x60004f20
    // a.k.a. THRASH_readrect
    // NOTE: Never being called by the application.
    DLLAPI u32 STDCALLAPI ReadRectangles(const u32 x, const u32 y, const u32 width, const u32 height, u32* pixels, const u32 stride)
    {
        const RendererModuleWindowLock* state = LockGameWindow();

        if (state == NULL) { return RENDERER_MODULE_FAILURE; }

        const u32 multiplier = state->Format == RENDERER_PIXEL_FORMAT_A8R8G8B8
            ? 4 : (state->Format == RENDERER_PIXEL_FORMAT_R8G8B8 ? 3 : 2);

        const u32 length = stride != 0 ? stride : multiplier * width;

        for (u32 xx = 0; xx < height; xx++)
        {
            const addr offset = (xx * state->Stride) + (state->Stride * y) + (multiplier * x);

            CopyMemory(&pixels[xx * length], (void*)((addr)state->Data + (addr)offset), length);
        }

        return UnlockGameWindow(NULL);
    }

    // 0x60003a00
    // a.k.a. THRASH_restore
    DLLAPI u32 STDCALLAPI RestoreGameWindow(void)
    {
        if (!State.DX.IsInit) { return RENDERER_MODULE_FAILURE; }

        HWND hwnd = NULL;

        if (State.Lambdas.Lambdas.Execute != NULL)
        {
            if (GetWindowThreadProcessId(State.Window.Parent.HWND, NULL) != GetCurrentThreadId())
            {
                hwnd = State.Lambdas.Lambdas.AcquireWindow();

                State.Mutexes.Surface = CreateEventA(NULL, FALSE, FALSE, NULL);

                SetForegroundWindow(hwnd);
                PostMessageA(hwnd, RENDERER_MODULE_WINDOW_MESSAGE_INITIALIZE_SURFACES, 0, 0);

                if (WaitForSingleObject(State.Mutexes.Surface, 10000) == WAIT_OBJECT_0)
                {
                    State.DX.IsInit = FALSE;

                    return RENDERER_MODULE_SUCCESS;
                }
            }
        }

        InitializeRendererDeviceSurfacesExecute(0, hwnd, RENDERER_MODULE_WINDOW_MESSAGE_INITIALIZE_DEVICE, 0, 0, 0);

        State.DX.IsInit = FALSE;

        return RENDERER_MODULE_SUCCESS;
    }

    // 0x60003800
    // a.k.a. THRASH_selectdisplay
    DLLAPI u32 STDCALLAPI SelectDevice(const s32 indx)
    {
        if (!State.Device.IsInit)
        {
            s32 actual = indx;

            if (State.Lambdas.Lambdas.AcquireWindow != NULL || State.Window.HWND != NULL)
            {
                const char* value = getenv(RENDERER_MODULE_DISPLAY_ENVIRONMENT_PROPERTY_NAME);

                if (value != NULL) { actual = atoi(value); }
            }

            State.Device.Index = DEFAULT_DEVICE_INDEX;

            if ((DEFAULT_DEVICE_INDEX - 1) < indx && indx < State.Devices.Count) { State.Device.Index = indx; }

            strncpy(ModuleDescriptor.DeviceName, State.Devices.Enumeration.Names[indx], MAX_RENDERER_MODULE_DEVICE_LONG_NAME_LENGTH);

            State.Device.IsInit = TRUE;
        }

        return RENDERER_MODULE_SUCCESS;
    }

    // 0x60005490
    // a.k.a. THRASH_setstate
    DLLAPI u32 STDCALLAPI SelectState(const u32 state, void* value)
    {
        // TODO NOT IMPLEMENTED

        return RENDERER_MODULE_FAILURE;
    }

    // 0x60001a50
    // a.k.a. THRASH_settexture
    DLLAPI u32 STDCALLAPI SelectTexture(RendererTexture* tex)
    {
        // TODO NOT IMPLEMENTED

        return RENDERER_MODULE_FAILURE;
    }

    // 0x600038b0
    // a.k.a. THRASH_setvideomode
    DLLAPI u32 STDCALLAPI SelectVideoMode(const s32 mode, const u32 pending, const u32 depth)
    {
        s32 actual = mode;

        if (actual < 0 || ModuleDescriptor.Capabilities.Count <= actual
            || !ModuleDescriptor.Capabilities.Capabilities[actual].IsActive) {
            actual = 1;
        } // TODO

        if (depth == 1) { State.DX.Surfaces.Bits = GRAPHICS_BITS_PER_PIXEL_16; } // TODO
        else if (depth == 2) { State.DX.Surfaces.Bits = GRAPHICS_BITS_PER_PIXEL_32; } // TODO
        else { State.DX.Surfaces.Bits = 0; }

        u32 result = RENDERER_MODULE_FAILURE;

        if (State.Lambdas.Lambdas.Execute != NULL)
        {
            if (GetWindowThreadProcessId(State.Window.Parent.HWND, NULL) != GetCurrentThreadId())
            {
                State.Window.HWND = NULL;
                State.Window.HWND = State.Lambdas.Lambdas.AcquireWindow();

                State.Mutexes.Device = CreateEventA(NULL, FALSE, FALSE, NULL);

                SetForegroundWindow(State.Window.HWND);
                PostMessageA(State.Window.HWND,
                    RENDERER_MODULE_WINDOW_MESSAGE_INITIALIZE_DEVICE, actual, pending);

                result = WaitForSingleObject(State.Mutexes.Device, 10000) == WAIT_OBJECT_0;
            }
        }
        else
        {
            InitializeRendererDeviceExecute(0, State.Window.HWND,
                RENDERER_MODULE_WINDOW_MESSAGE_INITIALIZE_DEVICE, actual, pending, NULL);
        }

        BeginRendererScene();

        InitializeRendererModuleState(actual, pending, depth, ENVIRONMENT_SECTION_NAME);
        SelectBasicRendererState(RENDERER_MODULE_STATE_62, (void*)(DAT_6001eee0 + 1));

        InitializeRendererState();

        SelectGameWindow(2); // TODO

        UnlockGameWindow(NULL);

        SelectRendererStateValue(RENDERER_MODULE_STATE_SELECT_WINDOW_LOCK_STATE, LockGameWindow());

        return result;
    }

    // 0x60001380
    // a.k.a. THRASH_sync
    DLLAPI u32 STDCALLAPI SyncGameWindow(const u32 type)
    {
        switch (type)
        {
        case RENDERER_MODULE_SYNC_NORMAL:
        {
            LockGameWindow();
            UnlockGameWindow(NULL);
            break;
        }
        case RENDERER_MODULE_SYNC_VBLANK:
        {
            if (State.DX.Device != NULL)
            {
                D3DRASTER_STATUS status;
                ZeroMemory(&status, sizeof(D3DRASTER_STATUS));

                while (State.DX.Device->GetRasterStatus(&status) == D3D_OK)
                {
                    if (status.InVBlank) { return RENDERER_MODULE_FAILURE; }
                }
            }

            break;
        }
        }

        return RENDERER_MODULE_FAILURE;
    }

    // 0x600077c0
    // a.k.a. THRASH_talloc
    DLLAPI RendererTexture* STDCALLAPI AllocateTexture(const u32 width, const u32 height, const u32 format, const u32 options, const u32 state)
    {
        // TODO NOT IMPLEMENTED

        return NULL;
    }

    // 0x60007950
    // a.k.a. THRASH_tfree
    DLLAPI u32 STDCALLAPI ReleaseTexture(RendererTexture* tex)
    {
        // TODO NOT IMPLEMENTED

        return RENDERER_MODULE_FAILURE;
    }

    // 0x60007a80
    // a.k.a. THRASH_treset
    DLLAPI u32 STDCALLAPI ResetTextures(void)
    {
        // TODO NOT IMPLEMENTED

        return RENDERER_MODULE_FAILURE;
    }

    // 0x600079e0
    // a.k.a. THRASH_tupdate
    DLLAPI RendererTexture* STDCALLAPI UpdateTexture(RendererTexture* tex, const u32* pixels, const u32* palette)
    {
        // TODO NOT IMPLEMENTED

        return NULL;
    }

    // 0x60007a20
    // a.k.a. THRASH_tupdaterect
    DLLAPI RendererTexture* STDCALLAPI UpdateTextureRectangle(RendererTexture* tex, const u32* pixels, const u32* palette, const s32 x, const s32 y, const s32 width, const s32 height, const s32 size, const s32 level)
    {
        // TODO NOT IMPLEMENTED

        return RENDERER_MODULE_FAILURE;
    }
    
    // 0x600015c0
    // a.k.a. THRASH_unlockwindow
    DLLAPI u32 STDCALLAPI UnlockGameWindow(const RendererModuleWindowLock* state)
    {
        if (State.Lock.IsActive && State.Lock.Surface != NULL)
        {
            if (State.Lock.Surface->UnlockRect() != D3D_OK) { return RENDERER_MODULE_FAILURE; }

            ZeroMemory(&State.Lock.State, sizeof(RendererModuleWindowLock));

            State.Lock.Surface = NULL;

            State.Lock.IsActive = FALSE;

            if (State.Lambdas.Lambdas.LockWindow != NULL) { State.Lambdas.Lambdas.LockWindow(FALSE); }

            BeginRendererScene();
        }

        return RENDERER_MODULE_SUCCESS;
    }

    // 0x60001160
    // a.k.a. THRASH_window
    DLLAPI u32 STDCALLAPI SelectGameWindow(const u32 indx)
    {
        if (State.DX.Device == NULL) { return RENDERER_MODULE_FAILURE; }

        if (State.Window.Index == indx) { return RENDERER_MODULE_SUCCESS; }

        SelectRendererStateValue(RENDERER_MODULE_STATE_SELECT_GAME_WINDOW_INDEX, (void*)indx);

        State.Window.IsWindow = FALSE;

        if (indx == 3 || indx == 5) // TODO
        {
            State.Window.IsWindow = TRUE;

            return RENDERER_MODULE_SUCCESS;
        }

        if (indx == 1) { return RENDERER_MODULE_FAILURE; } // TODO

        IDirect3DSurface8* surface = NULL;
        IDirect3DSurface8* stencil = NULL;

        if (indx < 1) // TODO
        {
            if (indx < MIN_WINDOW_INDEX) // TODO
            {
                State.Window.IsWindow = FALSE;

                return RENDERER_MODULE_FAILURE;
            }

            if (State.Window.Count + MIN_WINDOW_INDEX <= indx) // TODO
            {
                State.Window.IsWindow = FALSE;

                return RENDERER_MODULE_FAILURE;
            }

            State.Windows[indx].Texture->GetSurfaceLevel(0, &surface);

            stencil = State.Windows[indx].Stencil;
        }
        else if (indx < MIN_WINDOW_INDEX) // TODO
        {
            surface = State.DX.Surfaces.Surfaces[indx];
            stencil = State.DX.Surfaces.Surfaces[3]; // TODO
        }

        if (surface == NULL) { return RENDERER_MODULE_FAILURE; }

        if (State.Window.IsStencil) { stencil = State.Window.Stencil; }

        ModifyRendererSurface(State.Window.Surface, 2);

        if (State.Window.Stencil != NULL) { ModifyRendererSurface(State.Window.Stencil, 2); }

        if (State.DX.Device->SetRenderTarget(surface, stencil) != D3D_OK) { return RENDERER_MODULE_STENCIL_FAIL_REPLACE; }

        State.Window.Index = indx;

        State.Window.Surface = surface;
        State.Window.Stencil = stencil;

        ModifyRendererSurface(State.Window.Surface, 1);

        if (State.Window.Stencil != NULL) { ModifyRendererSurface(State.Window.Stencil, 1); }

        return RENDERER_MODULE_SUCCESS;
    }

    // 0x600030a0
    // a.k.a. THRASH_writerect
    DLLAPI u32 STDCALLAPI WriteRectangle(const u32 x, const u32 y, const u32 width, const u32 height, const u32* pixels)
    {
        return WriteRectangles(x, y, width, height, pixels, 0);
    }

    // 0x60004fd0
    // a.k.a. THRASH_writerect
    // NOTE: Never being called by the application.
    DLLAPI u32 STDCALLAPI WriteRectangles(const u32 x, const u32 y, const u32 width, const u32 height, const u32* pixels, const u32 stride)
    {
        const RendererModuleWindowLock* state = LockGameWindow();

        if (state == NULL) { return RENDERER_MODULE_FAILURE; }

        const u32 multiplier = state->Format == RENDERER_PIXEL_FORMAT_A8R8G8B8
            ? 4 : (state->Format == RENDERER_PIXEL_FORMAT_R8G8B8 ? 3 : 2);

        const u32 length = multiplier * width;

        for (u32 xx = 0; xx < height; xx++)
        {
            const addr offset = (xx * state->Stride) + (state->Stride * y) + (multiplier * x);

            CopyMemory((void*)((addr)state->Data + (addr)offset), &pixels[xx * length], length);
        }

        return UnlockGameWindow(NULL);
    }
}
