#include "boot_list.h"
#include <vector>

namespace xksyu::bootmgr {
    boot_list::boot_list() {
        FIRMWARE_TYPE firmwareType;
        if (!GetFirmwareType(&firmwareType)
            || firmwareType != FirmwareTypeUefi) {
            throw MakeErr("UNSUPPORT firmware type.");
        }

        if (!GetFirmwareEnvironmentVariableW(
            get_order_name, guid, origin_bootlist, sizeof(UINT16)*MAX
        )) {
            throw MakeErr("Read UEFI BootOrder FAILED.");
        }

        for (const auto iter : origin_bootlist) {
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
            if (byte_read <= head_size) {
                throw MakeErr("Get UEFI Boot#### FAILED: No description.");
            }
            auto desc = reinterpret_cast<WCHAR*>(buf + head_size);
            if (const auto max_char_count = (byte_read - head_size) / sizeof(WCHAR);
                wcsnlen(desc, max_char_count) == max_char_count
            ) {
                throw MakeErr("Read UEFI Boot#### FAILED: Incomplete description.");
            }

            bootlist.emplace_back(iter, desc);
        }
    }

    void boot_list::PrintOrder() const {
        auto index = 0;
        for (const auto& iter : bootlist) {
            std::wcout << std::format(L"Index[{}]\t{}\n", index++, iter.description);
        }
    }

    void boot_list::SetNextBoot(const UINT16 id) {
        if (!SetFirmwareEnvironmentVariableW(
            set_next_name, guid, const_cast<UINT16*>(&id), sizeof(UINT16)
        )) {
            throw MakeErr("Set UEFI BootNext FAILED.");
        }
    }

    void boot_list::EditOrder() {
        /* to do */
    }

    void boot_list::AddOption() {
        /* to do */
    }
}
