#include "HUser.h"
#include "ODLGM_CPUID.h"
//------------------------------------------------------------------------------------------------------------------------------------------
void __vectorcall CPUInstructions(_In_ HWND hWnd)
{
  dlgmCPUID = VMBlock(VMDialog(), dlgmCPUID); dlgmCPUID->CODLGM_CPUIDV();
  dlgmCPUID->ErstellFenster(hWnd, 320, 190, CW_USEDEFAULT, CW_USEDEFAULT);
  dlgmCPUID->SetzSichtbar(true, DLG_LINKS | DLG_OBEN, NULL);
  DestroyWindow(dlgmCPUID->HWND_Element());
}
//------------------------------------------------------------------------------------------------------------------------------------------