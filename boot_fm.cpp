#include "shared.h"

namespace xksyu::bootmgr {
    bool BootToFirmware() {
        FIRMWARE_TYPE firmwareType;
        if (!GetFirmwareType(&firmwareType)
            || firmwareType != FirmwareTypeUefi) {
            AtErrOut("UNSUPPORT firmware type.");
            return false;
        }

        constexpr auto guid = L"{8BE4DF61-93CA-11D2-AA0D-00E098032B8C}";
        constexpr auto name = L"OsIndications";
        constexpr auto BOOT_TO_FW_UI = 0x0000000000000001ULL;
        UINT64 indications = 0;
        if (GetFirmwareEnvironmentVariableW(
                name, guid, &indications, sizeof(UINT64))
            ) {
            if (const auto err = GetLastError();
                err != ERROR_ENVVAR_NOT_FOUND && err != ERROR_SUCCESS) {
                ErrOut(err, "Read UEFI OsIndications FAILED.");
                return false;
            }
        }
        indications |= BOOT_TO_FW_UI;
        if (SetFirmwareEnvironmentVariableW(name, guid, &indications, sizeof(UINT64))) {
            wchar_t text[] = L"This computer will reboot to UEFI firmware settings in 3s.";
            if(InitiateShutdownW(nullptr, text,
                3, SHUTDOWN_RESTART,
                SHTDN_REASON_MAJOR_OPERATINGSYSTEM | SHTDN_REASON_MINOR_RECONFIG | SHTDN_REASON_FLAG_PLANNED
            ) == ERROR_SUCCESS) {
                return true;
            }
            AtErrOut("Submit request to reboot to UEFI firmware settings FAILED.");
            return false;
        }
        AtErrOut("Write UEFI OsIndications FAILED.");
        return false;
    }
}