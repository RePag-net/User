#include "HUser.h"

#pragma comment(lib, "Ws2_32")
#pragma comment(lib, "gdiplus")

#pragma comment(lib, "CompSys")
#pragma comment(lib, "ADT")
#pragma comment(lib, "ProgDlg")
#pragma comment(lib, "StdElem")

//---------------------------------------------------------------------------
BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ulreason, LPVOID lpReserved)
{
  switch(ulreason){
		case DLL_PROCESS_ATTACH :
    case DLL_THREAD_ATTACH  :
		case DLL_THREAD_DETACH  :
		case DLL_PROCESS_DETACH : break;
  }
  return true;
}
//---------------------------------------------------------------------------
