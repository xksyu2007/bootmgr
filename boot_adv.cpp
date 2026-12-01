#include "shared.h"

namespace xksyu::bootmgr {
    bool BootToAdvanced() {
        wchar_t text[] = L"This computer will reboot to advance boot manager in 3s.";
        if(InitiateShutdownW(nullptr, text,
            3, SHUTDOWN_RESTART | SHUTDOWN_RESTART_BOOTOPTIONS,
            SHTDN_REASON_MAJOR_OPERATINGSYSTEM | SHTDN_REASON_MINOR_RECONFIG | SHTDN_REASON_FLAG_PLANNED
        ) == ERROR_SUCCESS) {
            return true;
        }
        AtErrOut("Submit request to reboot to advanced boot options FAILED.");
        return false;
    }
}