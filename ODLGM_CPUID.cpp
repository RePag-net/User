/******************************************************************************
MIT License

Copyright(c) 2025 René Pagel

Filename: ODLGM_CPUID.cpp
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
//---------------------------------------------------------------------------
CODLGM_CPUID* dlgmCPUID;
//---------------------------------------------------------------------------
void __vectorcall fnCPUID_WM_Paint(CODialog* pDialog, PAINTSTRUCT& stPaint)
{
  HFONT hFont = CreateFontIndirect(&pDialog->lfSchrift);
  SelectObject(stPaint.hdc, hFont);
  SetBkMode(stPaint.hdc, TRANSPARENT);
  SetTextColor(stPaint.hdc, RGB(230, 230, 230));
  TextOut(stPaint.hdc, 10, 10, "Vorhandener Prozessor", 22);
  TextOut(stPaint.hdc, 10, 55, "verfügbare Befehlssätze", 24);
  DeleteObject(hFont);
}
//---------------------------------------------------------------------------
void __vectorcall fnCPUID_WM_Command(HWND hWndDlg, unsigned int uiMessage, WPARAM wParam, LPARAM lParam)
{
  switch(LOWORD(wParam)){
    case IDE_CPUID_KSCHLIESSEN  : dlgmCPUID->SetzSichtbar(false, NULL, IDE_CPUID_KSCHLIESSEN);
                                  break;
                        default : DefWindowProc(hWndDlg, uiMessage, wParam, lParam);
  }
}
//---------------------------------------------------------------------------
void __vectorcall CODLGM_CPUID::CODLGM_CPUIDV(void)
{
  CODialogV("DLGM_CPUID", true, WndProc_DLGM_CPUID); FensterStil(WS_POPUP | WS_CAPTION); ErweitertStil(WS_EX_TOOLWINDOW | WS_EX_TOPMOST); FensterTitel("CPU-Instructions");
  stHintergrundfarbe.ucRot = 80; stHintergrundfarbe.ucGrun = 80; stHintergrundfarbe.ucBlau = 80;
  pfnWM_Paint = fnCPUID_WM_Paint;
  pfnWM_Command = fnCPUID_WM_Command;

  CPUID(&stBefehlssatze, cProzessor);  
  COStringA asBefehlssatze;

  if(stBefehlssatze.cx87){ asBefehlssatze += "x87 FPU"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cMMX){ asBefehlssatze += "MMX"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cSSE){ asBefehlssatze += "SSE"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cSSE_2){ asBefehlssatze += "SSE2"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cSSE_3){ asBefehlssatze += "SSE3"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cSSSE_3){ asBefehlssatze += "SSSE3"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cSSE_41){ asBefehlssatze += "SSE4.1"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cSSE_42){ asBefehlssatze += "SSE4.2"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cFMA){ asBefehlssatze += "FMA"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cCLMUL){ asBefehlssatze += "CLMUL"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cAVX){ asBefehlssatze += "AVX"; asBefehlssatze += "\n"; }
	if(stBefehlssatze.cAVX2){ asBefehlssatze += "AVX2"; asBefehlssatze += "\n"; }
	if(stBefehlssatze.cSHA){ asBefehlssatze += "SHA"; asBefehlssatze += "\n"; }
	if(stBefehlssatze.cAES){ asBefehlssatze += "AES"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cRDRAND){ asBefehlssatze += "RDRAND"; asBefehlssatze += "\n"; }
  if(stBefehlssatze.cRDSEED){ asBefehlssatze += "RDSEED"; asBefehlssatze += "\n"; }

  cProzessor[4] = 0;
  tzProzessor = COTextZeileV("tzProzessor_DLGM_CPUID", IDE_TZPROZESSOR);
  tzProzessor->Hintergrundfarbe(100, 100, 100);
  tzProzessor->Schriftfarbe(255, 255, 255);
  tzProzessor->Schriftart(lfSchrift);
  if(!StrCompare(cProzessor, "ntel")) tzProzessor->Text("Intel");
  else tzProzessor->Text("AMD");

  tbBefehlssatze = COTextBoxV("tbBefehlssatze_DLGM_CPUID", IDE_TBBEFEHLSSATZE);
  tbBefehlssatze->Hintergrundfarbe(100, 100, 100);
  tbBefehlssatze->Schriftfarbe(255, 255, 255);
  tbBefehlssatze->Schriftart(lfSchrift);
  tbBefehlssatze->Text(asBefehlssatze.c_Str());

  kSchliessen = COKnopfV("kSchliessen_DLGM_CPUID", IDE_CPUID_KSCHLIESSEN); kSchliessen->Beschriftung("Schliessen");
}
//---------------------------------------------------------------------------
LRESULT CALLBACK WndProc_DLGM_CPUID(_In_ HWND hWndDlg, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam)
{
  switch(uiMessage){
    case WM_CREATE    : dlgmCPUID->tzProzessor->ErstellFenster(hWndDlg, 20, 150, 10, 30);
                        dlgmCPUID->tbBefehlssatze->ErstellFenster(hWndDlg, 160, 150, 10, 75);
                        dlgmCPUID->kSchliessen->ErstellFenster(hWndDlg, 25, 85, 73, 245);
                        return NULL;
    case WM_NCDESTROY : VMFreiV(dlgmCPUID);
                        return NULL;
  }
  return CallWindowProc(dlgmCPUID->pfnWndProc_Dialog, hWndDlg, uiMessage, wParam, lParam);
}
//---------------------------------------------------------------------------