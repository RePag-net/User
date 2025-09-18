#include "HUser.h"
#include "TUser.h"
//---------------------------------------------------------------------------
DWORD WINAPI thTransferData(void* pvParam)
{
	dlgTransferData = VMBlock(VMDialog(), dlgTransferData); dlgTransferData->CODLGTransferDataV();
	dlgTransferData->ErstellFenster(((STTHTransferData*)pvParam)->pstTransferData->hWndDBTabelle, 100, 335, CW_USEDEFAULT, CW_USEDEFAULT);
	dlgTransferData->heMessageLoop = ((STTHTransferData*)pvParam)->pstTransferData->heMessageLoop;
	((STTHTransferData*)pvParam)->pstTransferData->hWndElement = dlgTransferData->HWND_Element();
	dlgTransferData->pstTransferData = ((STTHTransferData*)pvParam)->pstTransferData;

	dlgTransferData->SetzSichtbar(true, DLG_MITTEVERTICAL | DLG_OBEN, NULL);
	DestroyWindow(dlgTransferData->HWND_Element());
	HANDLE hThread = ((STTHTransferData*)pvParam)->hThread;
	VMFrei(pvParam);
	CloseHandle(hThread);
	return NULL;
}
//---------------------------------------------------------------------------