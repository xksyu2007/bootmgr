#include "shared.h"

namespace xksyu::bootmgr {
    bool BootFirmwareSelect() {
        FIRMWARE_TYPE firmwareType;
        if (!GetFirmwareType(&firmwareType)
            || firmwareType != FirmwareTypeUefi) {
            AtErrOut("UNSUPPORT firmware type.");
            return false;
        }

        constexpr auto guid = L"{8BE4DF61-93CA-11D2-AA0D-00E098032B8C}";
        constexpr auto get_name = L"BootOrder";
        constexpr auto set_name = L"BootNext";
        constexpr auto MAX = 32;
        UINT16 bootlist[MAX];

        if (!GetFirmwareEnvironmentVariableW(
            get_name, guid, bootlist, sizeof(UINT16)*MAX
        )) {
            AtErrOut("Read UEFI BootOrder FAILED.");
            return false;
        }

        auto index = 0;
        UINT16 real_bootlist[MAX];
        for (const auto iter : bootlist) {
            WCHAR iter_name[16];
            swprintf_s(iter_name, 16, L"Boot%04X", iter);
            BYTE buf[2048];

            constexpr auto head_size = sizeof(UINT32) + sizeof(UINT16);
            auto byte_read = GetFirmwareEnvironmentVariableW(
                iter_name, guid, &buf, sizeof(buf)
            );
            if (GetLastError() == ERROR_ENVVAR_NOT_FOUND) {
                continue;
            }
            real_bootlist[index] = iter;
            if (byte_read <= head_size) {
                AtErrOut("Get UEFI Boot### FAILED: No description.");
                return false;
            }
            const auto info = reinterpret_cast<WCHAR*>(buf + head_size);
            const auto max_char_count = (byte_read - head_size) / sizeof(WCHAR);
            const auto real_char_count = wcsnlen(info, max_char_count);
            if (real_char_count == max_char_count) {
                AtErrOut("Read UEFI Boot### FAILED: Incomplete description.");
                return false;
            }

            std::wcout << std::format(L"Index[{}]\t{}\n", index++, info);
        }

        UINT32 code;
        std::cout << "Type in the index code to reboot. Index:";
        std::cin >> code;
        if (code>=index) {
            std::cerr << "\nInvalid code." << std::endl;
            return false;
        }

        if (!SetFirmwareEnvironmentVariableW(
            set_name, guid, &real_bootlist[code], sizeof(UINT16)
        )) {
            AtErrOut("Set UEFI BootNext FAILED.");
            return false;
        }

        wchar_t text[] = L"This computer will reboot to target firmware in 3s.";
        if(InitiateShutdownW(nullptr, text,
                3, SHUTDOWN_RESTART,
                SHTDN_REASON_MAJOR_OPERATINGSYSTEM | SHTDN_REASON_MINOR_RECONFIG | SHTDN_REASON_FLAG_PLANNED
            ) != ERROR_SUCCESS
        ) {
            AtErrOut("Submit request to reboot to target firmware FAILED.");
            return false;
        }
        return true;
    }
}