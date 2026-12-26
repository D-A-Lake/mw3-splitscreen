// Put in front of mw3ss.cpp by build-msvc.cmd: what Visual Studio needs to take the same source as llvm-mingw.
#pragma once
#include <windows.h>
#include <objbase.h>
#include <wincodec.h>
#include <d3d9.h>
#include <intrin.h>
#undef small  // the Windows headers of Visual Studio make macros of these words
#undef near
#undef far
#define near
#define far
#define __builtin_return_address(level) _ReturnAddress()
