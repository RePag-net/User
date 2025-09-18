/******************************************************************************
MIT License

Copyright(c) 2025 René Pagel

Filename: ODLGM_CPUID.h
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
//---------------------------------------------------------------------------
class CODLGM_CPUID : public CODialog
{
  friend LRESULT CALLBACK WndProc_DLGM_CPUID(_In_ HWND hWndDlg, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

private:
  struct STBefehlssatze
  {
    char cx87;
    char cMMX;
    char cSSE;
    char cSSE_2;
    char cSSE_3;
    char cSSSE_3;
    char cSSE_41;
    char cSSE_42;
    char cFMA;
    char cCLMUL;
    char cAVX;
		char cAVX2;
		char cSHA;
    char cAES;
    char cRDRAND;
    char cRDSEED;
  };
  STBefehlssatze stBefehlssatze = {0};
  char cProzessor[5];
  COKnopf* kSchliessen;
  COTextZeile* tzProzessor;
  COTextBox* tbBefehlssatze;

protected:

public:
  void __vectorcall CODLGM_CPUIDV(void);

};
//---------------------------------------------------------------------------
extern CODLGM_CPUID* dlgmCPUID;