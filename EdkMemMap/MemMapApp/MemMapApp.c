#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseLib.h>

CHAR16 *MemoryTypes[] = {
    L"ReservedMemoryType",
    L"LoaderCode",
    L"LoaderData",
    L"BootServicesCode",
    L"BootServicesData",
    L"RuntimeServicesCode",
    L"RuntimeServicesData",
    L"ConventionalMemory",
    L"UnusableMemory",
    L"ACPIReclaimMemory",
    L"ACPIMemoryNVS",
    L"MemoryMappedIO",
    L"MemoryMappedIOPortSpace",
    L"PalCode",
    L"PersistentMemory",
    L"MaxMemoryType"
};

EFI_STATUS
EFIAPI
UefiMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS                  Status;
  UINTN                       MemoryMapSize = 0;
  EFI_MEMORY_DESCRIPTOR       *MemoryMap = NULL;
  UINTN                       MapKey;
  UINTN                       DescriptorSize;
  UINT32                      DescriptorVersion;
  UINTN                       Index;
  UINT64                      TotalPages = 0;

  Print(L"EdkMemMap: Starting Memory Map Research...\n\n");

  // 1. Get the required buffer size
  Status = gBS->GetMemoryMap(&MemoryMapSize, NULL, &MapKey, &DescriptorSize, &DescriptorVersion);
  
  // 2. Add some extra space and allocate
  MemoryMapSize += 2 * DescriptorSize;
  MemoryMap = AllocatePool(MemoryMapSize);
  if (MemoryMap == NULL) {
    Print(L"Error: Could not allocate memory for map.\n");
    return EFI_OUT_OF_RESOURCES;
  }

  // 3. Get the actual memory map
  Status = gBS->GetMemoryMap(&MemoryMapSize, MemoryMap, &MapKey, &DescriptorSize, &DescriptorVersion);
  if (EFI_ERROR(Status)) {
    Print(L"Error: GetMemoryMap failed (%r)\n", Status);
    FreePool(MemoryMap);
    return Status;
  }

  // 4. Analyze and Print
  Print(L"Type                     | Physical Start   | Pages\n");
  Print(L"-------------------------|------------------|------------\n");

  for (Index = 0; Index < (MemoryMapSize / DescriptorSize); Index++) {
    EFI_MEMORY_DESCRIPTOR *Desc = (EFI_MEMORY_DESCRIPTOR *)((UINT8 *)MemoryMap + (Index * DescriptorSize));
    
    CHAR16 *TypeName = (Desc->Type < EfiMaxMemoryType) ? MemoryTypes[Desc->Type] : L"Unknown";
    
    Print(L"%-24s | %016LX | %LX\n", TypeName, Desc->PhysicalStart, Desc->NumberOfPages);
    
    if (Desc->Type == EfiConventionalMemory) {
        TotalPages += Desc->NumberOfPages;
    }
  }

  Print(L"\nResearch Result:\n");
  Print(L"Total Conventional (Available) Memory: %ld MB\n", MultU64x64(TotalPages, 4096) / (1024 * 1024));

  FreePool(MemoryMap);
  return EFI_SUCCESS;
}
