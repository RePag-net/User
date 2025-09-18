/******************************************************************************
MIT License

Copyright(c) 2025 René Pagel

Filename: User.cpp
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
#include "HUser.h"
#include "ODLGM_CPUID.h"
#include "TUser.h"
//------------------------------------------------------------------------------------------------------------------------------------------
void __vectorcall CPUInstructions(_In_ HWND hWnd)
{
  dlgmCPUID = VMBlock(VMDialog(), dlgmCPUID); dlgmCPUID->CODLGM_CPUIDV();
  dlgmCPUID->ErstellFenster(hWnd, 320, 190, CW_USEDEFAULT, CW_USEDEFAULT);
  dlgmCPUID->SetzSichtbar(true, DLG_LINKS | DLG_OBEN, NULL);
  DestroyWindow(dlgmCPUID->HWND_Element());
}
//------------------------------------------------------------------------------------------------------------------------------------------
void __vectorcall TransferData_Visible(_In_ STTransferData* pstTransferData, _In_ ULONG ulMaxPos)
{
	STTHTransferData* thstTransferData = (STTHTransferData*)VMBlock(sizeof(STTHTransferData));
	thstTransferData->pstTransferData = pstTransferData;
	thstTransferData->hThread = CreateThread(NULL, 0, thTransferData, thstTransferData, CREATE_SUSPENDED, NULL);
	SetThreadPriority(thstTransferData->hThread, THREAD_PRIORITY_ABOVE_NORMAL);
	ResumeThread(thstTransferData->hThread);
	WaitForSingleObject(pstTransferData->heMessageLoop, INFINITE);
	dlgTransferData->PositionMaxData(ulMaxPos);
}
//---------------------------------------------------------------------------
void __vectorcall TransferData_Unvisible(void)
{
	dlgTransferData->SetzSichtbar(false, NULL, NULL);
}
//---------------------------------------------------------------------------
void __vectorcall TransferData_Position(_In_ ULONG ulPosData)
{
	dlgTransferData->Position(ulPosData);
}
//---------------------------------------------------------------------------
STTransferData* __vectorcall TransferData(HWND hWndElement)
{
	STTransferData* vstTransferData = (STTransferData*)VMBlock(sizeof(STTransferData));
	vstTransferData->heMessageLoop = CreateEvent(NULL, false, false, NULL);
	InitializeCriticalSectionAndSpinCount(&vstTransferData->csAbbruch, 1000);
	vstTransferData->bAbbruch = false;
	vstTransferData->hWndDBTabelle = hWndElement;
	vstTransferData->pfnVisible = TransferData_Visible;
	vstTransferData->pfnUnvisible = TransferData_Unvisible;
	vstTransferData->pfnPosition = TransferData_Position;
	return vstTransferData;
}
//---------------------------------------------------------------------------
void __vectorcall CloseTransferData(STTransferData* pstTransferData)
{
	CloseHandle(pstTransferData->heMessageLoop); DeleteCriticalSection(&pstTransferData->csAbbruch); VMFrei(pstTransferData);
}