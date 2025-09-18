/******************************************************************************
MIT License

Copyright(c) 2025 René Pagel

Filename: ODLGTransferDaten.cpp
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
#include "ODLGTransferDaten.h"
//---------------------------------------------------------------------------
CODLGTransferData* dlgTransferData = nullptr;
//---------------------------------------------------------------------------
void __vectorcall fnTransferDaten_WM_Paint(CODialog* pDialog, PAINTSTRUCT& stPaint)
{
  HFONT hFont = CreateFontIndirect(&pDialog->lfSchrift);
  SelectObject(stPaint.hdc, hFont);
  SetBkMode(stPaint.hdc, TRANSPARENT);
  SetTextColor(stPaint.hdc, RGB(230, 230, 230));
  TextOut(stPaint.hdc, 10, 10, "Transfer Data", 14);
  DeleteObject(hFont);
}
//---------------------------------------------------------------------------
void __vectorcall fnTransferDaten_WM_Command(HWND hWndDlg, unsigned int uiMessage, WPARAM wParam, LPARAM lParam)
{
  CODLGTransferData* pdlgTarnsferData = ((CODLGTransferData*)GetWindowLongPtr(hWndDlg, GWLP_USERDATA));
  switch(LOWORD(wParam)){
    case IDE_TRANSFERDATEN_KABBRECHEN : EnterCriticalSection(&pdlgTarnsferData->pstTransferData->csAbbruch);
                                        pdlgTarnsferData->pstTransferData->bAbbruch = true;
                                        LeaveCriticalSection(&pdlgTarnsferData->pstTransferData->csAbbruch);
                                        ((CODLGTransferData*)GetWindowLongPtr(hWndDlg, GWLP_USERDATA))->SetzSichtbar(false, NULL, IDE_TRANSFERDATEN_KABBRECHEN);
                                        break;
    default: DefWindowProc(hWndDlg, uiMessage, wParam, lParam);
  }
}
//---------------------------------------------------------------------------
void __vectorcall CODLGTransferData::CODLGTransferDataV(void)
{
  CODialogV(VMDialog(), "DLG_TransferDaten", true, WndProc_DLG_TransferData); FensterStil(WS_POPUP); ErweitertStil(WS_EX_TOOLWINDOW | WS_EX_CLIENTEDGE);
  //FensterTitel("Transfer Data");
  stHintergrundfarbe.ucRot = 80; stHintergrundfarbe.ucGrun = 80; stHintergrundfarbe.ucBlau = 80;
  pfnWM_Paint = fnTransferDaten_WM_Paint;
  pfnWM_Command = fnTransferDaten_WM_Command;

  baTransfer = COBalkenV("baTransfer_DLG_TransferDaten", IDE_TRANSFERDATEN_BATRANSFER);
  baTransfer->Hintergrundfarbe(100, 100, 100);
  baTransfer->ErweitertStil(WS_EX_STATICEDGE);
  baTransfer->SetzPosition_Min(0);

  kAbbrechen = COKnopfV("kAbbrechen_DLG_TransferDaten", IDE_TRANSFERDATEN_KABBRECHEN); kAbbrechen->Beschriftung("Abbrechen");
}
//---------------------------------------------------------------------------
LRESULT CALLBACK WndProc_DLG_TransferData(_In_ HWND hWndDlg, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam)
{
  CODLGTransferData* dlgTransferData = ((CODLGTransferData*)GetWindowLongPtr(hWndDlg, GWLP_USERDATA));

  switch(uiMessage){
    case WM_CREATE    : ((CODLGTransferData*)((LPCREATESTRUCT)lParam)->lpCreateParams)->WM_Create(hWndDlg);
                        return NULL;
    case WM_NCDESTROY : VMFreiV(dlgTransferData);
                        return NULL;
  }

  if(dlgTransferData) return CallWindowProc(dlgTransferData->pfnWndProc_Dialog, hWndDlg, uiMessage, wParam, lParam);
  else return DefWindowProc(hWndDlg, uiMessage, wParam, lParam);
}
//---------------------------------------------------------------------------
void __vectorcall CODLGTransferData::WM_Create(_In_ HWND hWndDlg)
{
  baTransfer->ErstellFenster(hWndDlg, 20, 300, 10, 30);
  kAbbrechen->ErstellFenster(hWndDlg, 25, 85, 225, 60);
}
//---------------------------------------------------------------------------
void __vectorcall CODLGTransferData::PositionMaxData(_In_ ULONG ulBytes)
{
  baTransfer->SetzPosition_Max(ulBytes);
}
//---------------------------------------------------------------------------
void __vectorcall CODLGTransferData::Position(_In_ ULONG ulPosition)
{
  baTransfer->SetzPosition(ulPosition);
}
//---------------------------------------------------------------------------