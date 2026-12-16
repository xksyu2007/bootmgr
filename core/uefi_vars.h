#pragma once

class uefi_vars {
public:
    static constexpr auto env_guid = L"{8BE4DF61-93CA-11D2-AA0D-00E098032B8C}";

    static constexpr auto order_id_name = L"BootOrder";
    static constexpr auto next_id_name = L"BootNext";
    static constexpr auto next_options_name = L"OsIndications";

    static constexpr auto BOOT_TO_FW_UI = 0x0000000000000001ULL;
};