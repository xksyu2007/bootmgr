#include "shared.h"
#include "privilege/privilege.h"
#include "boot_set/boot_set.h"

namespace {
    void PressToExit() {
        std::cout << "Press ENTER to exit." << std::endl;
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cin.get();
    }

    const std::string HEADLINE =        "Bootmgr Copyright (C) 2026 XksyU\n"
                                        "Licensed under GNU GENERAL PUBLIC LICENSE v3\n";
    const std::string COMMANDLINE =     "Type in reboot code.\n"
                                        "After submited, Your computer will reboot in 3s.\n"
                                        "1: UEFI firmware settings\n"
                                        "2: Windows advanced boot options\n"
                                        "3: Select the firmware for the next boot\n"
                                        "4: Windows Secure Load Mode\n"
                                        "5: Advacned Features\n"
                                        "Code: ";
    const std::string ADVANCEDLINE =    "Type in the feature code.\n"
                                        "CAUTION : EDIT FOLLOWING SETTINGS IS DANGEROUS!"
                                        "1: Edit BCD configs\n"
                                        "2: Edit UEFI boot list and order\n"
                                        "Code: ";
}

int main() {
    using namespace xksyu::bootmgr;
    if(!SetPrivilege()) {
        PressToExit();
        return EXIT_FAILURE;
    }
    std::cout << HEADLINE << COMMANDLINE;
    UINT16 code;
    std::cin >> code;
    switch (code) {
    case 1:
        if(!BootToFirmware()) {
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
    case 3:
        if(!BootFirmwareSelect()) {
            PressToExit();
            return EXIT_FAILURE;
        }
        break;
    case 4:
        if(!BootToSecureLoad()) {
            PressToExit();
            return EXIT_FAILURE;
        }
        break;
    case 5:
        {
            std::cout << ADVANCEDLINE;
            UINT16 adv_code;
            std::cin >> adv_code;
            switch (adv_code) {
            case 1:
                /* TO DO : bcd configs fc */
                break;
            case 2:
                /* TO DO : uefi boot fc */
                break;
            default:
                std::cerr << "\nInvalid code." << std::endl;
            }
        }
    default:
        std::cerr << "\nInvalid code." << std::endl;
    }
    PressToExit();
}

