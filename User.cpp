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