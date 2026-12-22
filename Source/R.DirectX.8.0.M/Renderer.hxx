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

#pragma once

#include "DirectX.hxx"
#include "RendererModule.Export.hxx"

#define DEFAULT_DEVICE_INDEX                    0
#define ENVIRONMENT_SECTION_NAME                "DX8"
#define MAX_ACTIVE_SURFACE_COUNT                8
#define MAX_ACTIVE_UNKNOWN_COUNT                10
#define MAX_DEVICE_CAPABILITIES_COUNT           256
#define MAX_ENUMERATE_DEVICE_NAME_COUNT         60 /* ORIGINAL: 10 */
#define MAX_OUTPUT_FOG_ALPHA_COUNT              256
#define MAX_OUTPUT_FOG_ALPHA_VALUE              255
#define MAX_RENDER_PACKET_COUNT                 10000
#define MAX_RENDERER_DEVICE_DEPTH_FORMAT_COUNT  5
#define MAX_RENDERER_DEVICE_FORMAT_COUNT        2
#define MAX_TEXTURE_FORMAT_COUNT                34
#define MAX_TEXTURE_STAGE_COUNT                 8
#define MAX_TEXTURE_STATE_STATE_COUNT           120
#define MAX_USABLE_TEXTURE_FORMAT_COUNT         34
#define MAX_VERTEX_BUFFER_SIZE                  2621400
#define MAX_WINDOW_COUNT                        256
#define MIN_ACTUAL_DEVICE_CAPABILITIES_INDEX    2
#define MIN_SIMULTANEOUS_TEXTURE_COUNT          1
#define MIN_WINDOW_INDEX                        8

#define RENDERER_CULL_MODE_CLOCK_WISE           0x00000000
#define RENDERER_CULL_MODE_NONE                 0x00000001
#define RENDERER_CULL_MODE_COUNTER_CLOCK_WISE   0x80000000

#define MAKEPIXELFORMAT(x) (x & 0xFF)

#if !defined(__WATCOMC__) && _MSC_VER <= 1200
inline void LOGERROR(...) {}
inline void LOGWARNING(...) {}
inline void LOGMESSAGE(...) {}
#else
#define LOGERROR(...) Message(RENDERER_MODULE_MESSAGE_SEVERITY_ERROR, __VA_ARGS__)
#define LOGWARNING(...) Message(RENDERER_MODULE_MESSAGE_SEVERITY_WARNING, __VA_ARGS__)
#define LOGMESSAGE(...) Message(RENDERER_MODULE_MESSAGE_SEVERITY_MESSAGE, __VA_ARGS__)
#endif

namespace Renderer
{

}

namespace RendererModule
{

}
