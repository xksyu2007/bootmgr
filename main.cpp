#include "shared.h"
#include "privilege.h"
#include "boot_set.h"

namespace {
    void PressToExit() {
        std::cout << "Press ENTER to exit." << std::endl;
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cin.get();
    }
}

int main() {
    using namespace xksyu::bootmgr;
    if(!SetPrivilege()) {
        PressToExit();
        return EXIT_FAILURE;
    }
    std::cout << "Bootmgr Copyright (C) 2026 XksyU\nLicensed under GNU GENERAL PUBLIC LICENSE v3\n";
    std::cout << "Type in reboot code.\nYour computer will reboot after 3s.\n1: UEFI firmware settings\n2: Windows advanced boot options\nCode: ";
    UINT16 code;
    std::cin >> code;
    switch (code) {
    case 1:
        if(!BootToFirmwork()) {
            PressToExit();
            return EXIT_FAILURE;
        }
        break;
    case 2:
        if(!BootToAdvanced()) {
            PressToExit();
            return EXIT_FAILURE;
        }
        break;
    default:
        std::cerr << "\nInvalid code." << std::endl;
    }
    PressToExit();
}

