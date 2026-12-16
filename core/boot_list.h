#pragma once
#include "../shared.h"
#include <vector>

namespace xksyu::bootmgr {
    class boot_list {
        static constexpr auto MAX = 32;

    public:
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