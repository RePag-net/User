#pragma once
//---------------------------------------------------------------------------
class CODLGTransferData : public CODialog
{
  friend LRESULT CALLBACK WndProc_DLG_TransferData(_In_ HWND hWndDlg, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

  private:
    COBalken* baTransfer;
    COKnopf* kAbbrechen;
    void __vectorcall WM_Create(_In_ HWND hWndDlg);

  protected:

  public:
    void __vectorcall CODLGTransferDataV(void);
    void __vectorcall PositionMaxData(_In_ ULONG ulBytes);
    void __vectorcall Position(_In_ ULONG ulPosition);
    STTransferData* pstTransferData;

};
//---------------------------------------------------------------------------
extern CODLGTransferData* dlgTransferData;
