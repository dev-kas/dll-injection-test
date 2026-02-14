#include <iostream>
#include <vector>
#include <windows.h>

int __cdecl FakeRand() { return 0; }

void InstallIATHook() {
  uintptr_t baseAddress = (uintptr_t)GetModuleHandle(NULL);
  PIMAGE_DOS_HEADER dosHeader = (PIMAGE_DOS_HEADER)baseAddress;
  PIMAGE_NT_HEADERS ntHeaders =
      (PIMAGE_NT_HEADERS)(baseAddress + dosHeader->e_lfanew);

  PIMAGE_IMPORT_DESCRIPTOR importDescriptor =
      (PIMAGE_IMPORT_DESCRIPTOR)(baseAddress +
                                 ntHeaders->OptionalHeader
                                     .DataDirectory
                                         [IMAGE_DIRECTORY_ENTRY_IMPORT]
                                     .VirtualAddress);

  bool found = false;

  while (importDescriptor->Name != 0) {
    PIMAGE_THUNK_DATA originalFirstThunk =
        (PIMAGE_THUNK_DATA)(baseAddress + importDescriptor->OriginalFirstThunk);
    PIMAGE_THUNK_DATA firstThunk =
        (PIMAGE_THUNK_DATA)(baseAddress + importDescriptor->FirstThunk);

    while (originalFirstThunk->u1.AddressOfData != 0) {

      if (!(originalFirstThunk->u1.Ordinal & IMAGE_ORDINAL_FLAG)) {
        PIMAGE_IMPORT_BY_NAME importByName =
            (PIMAGE_IMPORT_BY_NAME)(baseAddress +
                                    originalFirstThunk->u1.AddressOfData);

        if (strcmp(importByName->Name, "rand") == 0) {
          std::cout << "Found rand()! Hijacking..." << std::endl;

          DWORD oldProtect;
          VirtualProtect(&firstThunk->u1.Function, sizeof(uintptr_t),
                         PAGE_READWRITE, &oldProtect);
          firstThunk->u1.Function = (uintptr_t)&FakeRand;
          VirtualProtect(&firstThunk->u1.Function, sizeof(uintptr_t),
                         oldProtect, &oldProtect);

          found = true;
        }
      }
      originalFirstThunk++;
      firstThunk++;
    }
    importDescriptor++;
  }

  if (found)
    std::cout << "Hook Complete. The numbers are now rigged." << std::endl;
  else
    std::cout << "Failed to find rand()" << std::endl;
}

DWORD WINAPI HookThread(LPVOID lpParam) {
  std::cout << std::endl << "Hook.dll injected successfully!" << std::endl;
  std::cout << "The game process ID is: " << GetCurrentProcessId() << std::endl;

  InstallIATHook();

  return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call,
                      LPVOID lpReserved) {
  switch (ul_reason_for_call) {
  case DLL_PROCESS_ATTACH:
    CreateThread(NULL, 0, HookThread, NULL, 0, NULL);
    break;
  case DLL_THREAD_ATTACH:
  case DLL_THREAD_DETACH:
  case DLL_PROCESS_DETACH:
    break;
  }
  return TRUE;
}
