# EdkPractice: Mucking about with UEFI

Just a personal lab for playing around with EDK II. Nothing fancy, just technical experiments to see how things work under the hood of a firmware.

## What's going on here?
The first bit of research is **EdkMemMap**. Instead of a boring "Hello World", I wanted to see how the firmware actually carves up the system RAM before the OS takes over.

### Current Experiment: EdkMemMap
*   Poking at `GetMemoryMap()` to see the full list of memory descriptors.
*   Sorting through types like `BootServicesCode` vs `ConventionalMemory`.
*   Printing out physical addresses and how many pages each bit has.
*   Counting up the total "Conventional" RAM to see how much is actually left for us.

## Build Notes (The Mac Struggle)
Building this on a Mac is a bit of a headache. Here’s what's needed:

1.  **NASM is a must**: The core EDK2 libs need it for assembly.
    `brew install nasm`
2.  **Submodules**: EDK2 is tucked away in the `edk2/` folder as a submodule.
    `git submodule update --init --recursive`
3.  **The Build Dance**:
    *   Go into `edk2`, run `make -C BaseTools`.
    *   Set `PACKAGES_PATH` to include both the root and the `edk2` folder.
    *   Source `edksetup.sh`.
    *   Run the `build` command. (I'm using `X64` and currently fighting with `XCODE5`/`CLANGPDB` toolchains).

## Future ideas
*   Maybe PCI enumeration next?
*   Messing with NVRAM variables.
*   Whatever else looks interesting in `MdePkg`.

---
*Just some personal research notes.*