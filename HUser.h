/******************************************************************************
MIT License

Copyright(c) 2025 René Pagel

Filename: HUser.h
For more information see https://github.com/RePag-net/User

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files(the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions :

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
******************************************************************************/
#pragma once
#include "targetver.h"

//#define WIN32_LEAN_AND_MEAN             // Selten verwendete Komponenten aus Windows-Headern ausschließen

#include <winsock2.h>
#include <Ws2tcpip.h>
#include <gdiplus.h>
using namespace Gdiplus;

#include "Menu.h"
#include "Resource.h"
#include "DNS.h"
#include "Fieldsizes.h"
#include "CompSys.h"
#include "ProgIntern.h"
#include "Cryptography.h"
#include "StdElem.h"
using namespace RePag::GUI;

//---------------------------------------------------------------------------
void __vectorcall CPUID(_In_ void* pvBefehssatze, _In_ void* pvProzessor);
__declspec(dllexport) void __vectorcall CPUInstructions(_In_ HWND hWnd);
__declspec(dllexport) STTransferData* __vectorcall TransferData(HWND hWndElement);
__declspec(dllexport) void __vectorcall CloseTransferData(STTransferData* pstTransferData);