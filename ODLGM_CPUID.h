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