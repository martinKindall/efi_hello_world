#include <efi.h>
#include <efilib.h>

EFI_STATUS efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    
    // 1. Initialize the GNU-EFI library
    InitializeLib(ImageHandle, SystemTable);

    uefi_call_wrapper(SystemTable->ConOut->ClearScreen, 1, SystemTable->ConOut);

    // 3. Print to the screen
    // Note: UEFI uses "Wide Characters" (L"String"), not standard ASCII.
    Print(L"Hello, Bare Metal World!\n");
    Print(L"Running on x86_64 hardware.\n");
    Print(L"Press [q] to exit...\n");

    EFI_INPUT_KEY key;
    EFI_STATUS status;
    
    // Flush the input buffer
    uefi_call_wrapper(SystemTable->ConIn->Reset, 2, SystemTable->ConIn, FALSE);

    while (1) {
        status = uefi_call_wrapper(SystemTable->ConIn->ReadKeyStroke, 2, SystemTable->ConIn, &key);
        
        if (status == EFI_SUCCESS) {
            Print(L"Key pressed: '%c'.\n", key.UnicodeChar);

            if (key.UnicodeChar == L'q') break;
        }
    }

    return EFI_SUCCESS;
}
