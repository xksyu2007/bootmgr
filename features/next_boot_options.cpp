#include "../shared.h"
#include "../core/boot_list.h"
#include "../core/toolkits.h"
#include "../core/uefi_vars.h"

namespace xksyu::bootmgr {
    bool BootToFirmware() {
        UefiCheck();

        UINT64 indications = 0;
        if (GetFirmwareEnvironmentVariableW(
                uefi_vars::next_options_name, uefi_vars::env_guid, &indications, sizeof(UINT64))
            ) {
            if (const auto err = GetLastError();
                err != ERROR_ENVVAR_NOT_FOUND && err != ERROR_SUCCESS) {
                throw error_check("Read UEFI OsIndications FAILED.", err);
                }
            }
        indications |= uefi_vars::BOOT_TO_FW_UI;

        if (SetFirmwareEnvironmentVariableW(
            uefi_vars::next_options_name, uefi_vars::env_guid, &indications, sizeof(UINT64))) {
            RestartSystem("REBOOT - UEFI Settings",
                "Submit request to reboot to UEFI firmware settings FAILED.");
            }
        throw MakeErr("Write UEFI OsIndications FAILED.");
    }

    void BootToAdvanced() {
        wchar_t text[] = L"REBOOT - WinRE";
        if(InitiateShutdownW(nullptr, text,
            3, SHUTDOWN_RESTART | SHUTDOWN_RESTART_BOOTOPTIONS,
            SHTDN_REASON_MAJOR_OPERATINGSYSTEM | SHTDN_REASON_MINOR_RECONFIG | SHTDN_REASON_FLAG_PLANNED
        ) != ERROR_SUCCESS) {
            throw MakeErr("Submit request to reboot to advanced boot options FAILED.");
        }
    }

    void BootFirmwareSelect() {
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
    }

    bool BootToSecureLoad() {
        static const std::string TEXTLINE = "Type in the mode code of Secure Mode.\n"
                                            "1: Desktop GUI\n"
                                            "2: Desktop GUI with network\n"
                                            "3: Command Shell\n"
                                            "Code: ";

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