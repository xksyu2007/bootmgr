#include "../shared.h"
#include "../core/boot_list.h"
#include "../core/toolkits.h"

namespace xksyu::bootmgr {
    bool BootFirmwareSelect() {
        const boot_list bl;
        bl.PrintOrder();

        UINT32 code;
        std::cout << "Type in the index code to reboot. Index:";
        std::cin >> code;
        if (code>=bl.bootlist.size()) {
            throw MakeUsrErr("\nInvalid code.");
        }

        boot_list::SetNextBoot(bl.bootlist[code].id);
        RestartSystem("REBOOT - Target Firmware",
            "Submit request to reboot to target firmware FAILED.");

        return true;
    }
}