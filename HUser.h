#pragma once
#include "targetver.h"

//#define WIN32_LEAN_AND_MEAN             // Selten verwendete Komponenten aus Windows-Headern ausschlieﬂen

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