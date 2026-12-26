# AutoZone Hot Pursuit
![Auto Zone](./Extras/Logo.png)

## Project
AZHP is an open source implementation of Electronic Arts' [Need For Speed: Hot Pursuit](https://en.wikipedia.org/wiki/Need_for_Speed_III:_Hot_Pursuit) from 1998 and the Modern Patch v1.6.1.

## Goals
There are multiple goals this project tries to achieve:
1. Learn how games were made in an era when things had to be done in the code, and not through fancy game engines like today.
2. Have a fully playable game implemented end-to-end, including resource management, audio, and video rendering, as well as support of large screen resolutions.
3. Eventually, to support 64-bit compilation for modern systems, and provide an avenue for development of modern renderer implementations such as DirectX or Vulkan.
4. Also, eventually, to support modern input devices that do not comply with DirectInput, and even port to Linux or Mac.

## Requirements & Dependencies
1. [Microsoft Visual Studio](https://visualstudio.microsoft.com/downloads/)
2. [Microsoft DirectX 8 SDK](https://archive.org/details/dx8sdk)
3. [Microsoft DirectX 9 SDK](https://www.microsoft.com/en-us/download/details.aspx?id=6812)

## Notes
The original game was compiled by Watcom C/C++ compiler, it contains the following sting: `WATCOM C/C++32 Run-Time system. (c) Copyright by WATCOM International Corp. 1988-1995. All rights reserved.`.

Examination of the game files, indicates that three calling conventions were used.
1. The game was compiled with Watcom compiler, and uses watcom calling convention internally and stdcall to call renderer and sound modules.
2. The sound module was compiled with Watcom compiler, `eacsnd.dll`, uses watcom calling convention internally and exports methods with stdcall convention.
3. The original DirectX 5 renderers were also compiled with Watcom compiler with the Watcom calling convention internally and stdcall for callbacks to the game itself.

### Compatibility, Code Style & Standards
In order to be able to run the code not only in the modern operating systems, but also in legacy environments, such as Windows XP, the code base has to abstain from usage of modern C++ language features.

Modern Visual Studio makes the binary dependent on modern runtime libraries that are not available in the legacy systems, therefore the game won't work. In order to make the code work on legacy systems please see [detailed instructions on compatibility](COMPATIBILITY.MD).

### Sound Module
The sound system module, `eacsnd.dll`, is a module that is used by the game to manage sound and sound effects playback. The module is only responsible for playback, and has no insight into anything else. The module calls functions back from the main game to acquire data, signal events, or log messages.

Based on the structure sizes, the original module uses DirectSound version prior to 7, since no other inputs or hints were given, I selected version 5 for the project, and it aligns well with the release dates.

The original game requires the sound system to be present, no graceful error handling is happening if the file is missing. Moreover, the game mostly expects the module to be valid as well, it does not perform checks whether all required methods were imported correctly, and just assumes they were.

One more thing regarding the callbacks, some are required to be called during the `Serve` call, without it the game goes into endless loop when player attempts to start a race.

### Renderer Modules
The renderer modules were implemented with minor changes, such as omission of write-only variables, making calls to functions when result is not used, as well as addition of configuration file and reading values from it, which is useful in a few cases.

The majority of the game textures - the environmental textures - are 8-bit palette textures, which aren't supported by the modern software I have, therefore I added conversion of palette-based textures to regular ARBG textures.

#### DirectX 5
The original game shipped with two DirectX 5 renderers with slightly different design and capabilities. I added all of them as well as the patched version from the modern patch for completeness.
I had to make some changes in the code so that, on my environment, a failure to create 24-bit depth surface leads to an attempt to create 16-bit surface. This change prevents the crash of the game.
Having said all this, it is great that other renderers are available and do work. Here is the outline of DirectX 5 renderers:

1. `DirectX 5 3DS` is a renderer based on the original unversioned file `d3da.dll` that came with the original game in 1998 and was located in `3dSetup` folder. Even though it was capable to render the game it was not intended to do so.
2. `DirectX 5 A` is a renderer based on the original file `d3da.dll` version: 1998.08.10.1148 (6552.8.16.4424) that came with the original game in 1998.
3. `DirectX 5 M` is a a renderer based on the DirectX 5 renderer `dx5a.dll` from the modern patch. Since the patch is a binary patch to the `DirectX 5 A`, I untangled it as well, for completeness.

#### DirectX 6
The original game had no DirectX 6 renderer, thus the one you see here is a renderer from the modern patch.

1. `DirectX 6 M` is a renderer based is based on the original file `d3da.dll` version: 1999.01.15.1121 (6553.1.21.4385) that came with Need For Speed: High Stakes in 1999. See [Need For Speed High Stakes](https://github.com/americusmaximus/AZHS) `DirectX 6 3DS` renderer details for additional information.

![AutoZone DirectX 6 Renderer](./Extras/DirectX6M.png)

#### DirectX 7
The original game had no DirectX 7 renderer, thus the one you see here is a renderer from the modern patch.

1. `DirectX 7 M` is a renderer based is based on the original file `d3da.dll` version: 2001.01.18.1651 (8193.1.24.5713) that came with Need For Speed: High Stakes in 2001 with the patch 4.50. See [Need For Speed High Stakes](https://github.com/americusmaximus/AZHS) details for additional information.

![AutoZone DirectX 7 Renderer](./Extras/DirectX7M.png)

#### DirectX 8
The original game had no DirectX 8 renderer, thus the one you see here is a renderer from the modern patch.

Note on performance. On the hardware available to me DirectX 8 renderer has the worst performance in comparison to DirectX 6, 7, and even the software renderer. It is likely caused by the lack of DirectX 8 support by the modern hardware drivers and, therefore, performance degradation during software emulation.

1. `DirectX 8 M` is a renderer based is based on the DirectX 8 renderer that came with the modern game patch and significantly resembles the renderer in [Motor City Online](https://github.com/americusmaximus/AZMCO).

![AutoZone DirectX 8 Renderer](./Extras/DirectX8M.png)

#### Software Renderer
The original game was shipped with the software renderer on top of basic DirectDraw 2D graphics capabilities. The software rendering is the default renderer which is selected during the installation of the game from the CD, although the installer offers graphics capabilities test in order to select hardware-accelerated renderers.

The re-implementation renderers contain various fixes for the correctness of triangle drawing. A separate note deserves the fact that the game can pass a function pointer to the renderer to change the default function for drawing a horizontal line of pixels, which is bizarre, ignoring this capability doesn't seem to affect anything. Moreover, it seems like the software renderer `softtriz.dll` that was shipped with [Motor City Online](https://github.com/americusmaximus/AZMCO) is the predecessor to the original `softtria.dll` given it is smaller in size and simpler in implementation.

1. `Software A` is re-implementation of the original unversioned software renderer `softtria.dll` that was shipped with the game as well as with the demo version of the game.

![AutoZone Software Renderer](./Extras/SoftwareA.png)

## Similar Projects
### Successors
1. [Need For Speed High Stakes](https://github.com/americusmaximus/AZHS)
2. [Motor City Online](https://github.com/americusmaximus/AZMCO)

## Tools
1. [Vivianne](https://github.com/TheXDS/Vivianne) - a tool for viewing car models from .viv files.

## Thanks
1. [My Abandonware](https://www.myabandonware.com/) for providing [Need For Speed: Hot Pursuit](https://www.myabandonware.com/game/need-for-speed-iii-hot-pursuit-a4b).
3. [VEG.BY](https://veg.by/en/projects/nfs3/) for providing modern patch for the game.
4. [GamePressure](https://www.gamepressure.com/download.asp?ID=82122) for providing demo version of the game.

## Legal
1. This is not a complete game. Please purchase software you like!
2. The source code in this repository is mostly produced by reverse engineering the original binaries. There are a couple of exceptions for reverse engineering under DMCA -- documentation, interoperability, fair use. See goals section for the interoperability and fair use cases. The documentation is needed to support those. Also please see an article about [software preservation](https://en.wikipedia.org/wiki/Digital_preservation).
3. Need For Speed, Need For Speed: High Stakes, DirectX, OpenGL, Vulkan, and others are trademarks of their respective owners.






