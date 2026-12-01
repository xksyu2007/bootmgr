#pragma once
#include <windows.h>
#include <iostream>

namespace xksyu::bootmgr {
    inline void ErrOut(const DWORD err, const std::string& text) {
        std::cerr << text << " Code=" << err
        << " (0x" << std::hex << err << std::dec << ")" << std::endl;
    }
    #define AtErrOut(x) ErrOut(GetLastError(), x)
}