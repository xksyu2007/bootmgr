#pragma once
#include "../shared.h"
#include <vector>

namespace xksyu::bootmgr {
    class boot_list {
        static constexpr auto MAX = 32;

    public:
        static constexpr auto guid = L"{8BE4DF61-93CA-11D2-AA0D-00E098032B8C}";
        static constexpr auto get_order_name = L"BootOrder";
        static constexpr auto set_next_name = L"BootNext";

        struct load_option {
            UINT16 id;
            std::wstring description;
        };

        UINT16 origin_bootlist[MAX] = {};
        std::vector<load_option> bootlist;

        static void SetNextBoot(UINT16 id) ;

        boot_list();
        void PrintOrder() const;
        void EditOrder();
        void AddOption();
    };
}