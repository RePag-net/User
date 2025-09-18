#pragma once
#include "ODLGTransferDaten.h"
//---------------------------------------------------------------------------
typedef struct STTHTransferData
{
  HANDLE hThread;
  STTransferData* pstTransferData;
} STTHTransferData;
DWORD WINAPI thTransferData(void* pvParam);
//---------------------------------------------------------------------------