#include "../shared.h"

namespace {
    const std::string TEXTLINE =    "Type in the mode code of Secure Mode.\n"
                                    "1: Desktop GUI\n"
                                    "2: Desktop GUI with network\n"
                                    "3: Command Shell\n"
                                    "Code: ";
}

namespace xksyu::bootmgr {
    bool BootToSecureLoad() {
        std::string r = RunCmdWithResult("bcdedit /copy {current} /d \"Safe Mode (one-time)\"");
        const size_t guid_start = r.find('{');
        const size_t guid_end = r.find('}', guid_start);
        if (guid_start == std::string::npos || guid_end == std::string::npos) {
            return false;
        }
        const std::string guid = r.substr(guid_start, guid_end - guid_start + 1);

        std::cout << TEXTLINE;
        UINT16 code;
        std::cin >> code;

        const std::string base_cmd = "bcdedit /set " + guid + " ";
        bool sucess;
        switch (code) {
        case 1:
            sucess = RunCmdNoResult(base_cmd + "safeboot minimal");
            break;
        case 2:
            sucess = RunCmdNoResult(base_cmd + "safeboot network");
            break;
        case 3:
            sucess = RunCmdNoResult(base_cmd + "safeboot minimal")
              && RunCmdNoResult(base_cmd + "safebootalternateshell yes");
            break;
        default:
            std::cerr << "\nInvalid code." << std::endl;
            return false;
        }

        if (!sucess
            || !RunCmdNoResult("bcdedit /bootsequence " + guid)
            || !RunCmdNoResult("reg add HKLM\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\RunOnce "
                    "/v *CleanSafeBoot /t REG_SZ /d \"bcdedit /delete " + guid + "\" /f")
        ) {
            return false;
        }

        wchar_t stdwm_text[] = L"REBOOT - Secure Load";
        if(InitiateShutdownW(nullptr, stdwm_text,
                3, SHUTDOWN_RESTART,
                SHTDN_REASON_MAJOR_OPERATINGSYSTEM | SHTDN_REASON_MINOR_RECONFIG | SHTDN_REASON_FLAG_PLANNED
            ) != ERROR_SUCCESS
        ) {
            AtErrOut("Submit request to reboot to secure load mode FAILED.");
            return false;
        }
        return true;
    }
}