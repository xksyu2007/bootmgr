#pragma once
#include <windows.h>
#include <iostream>

namespace xksyu::bootmgr {
    inline void ErrOut(const DWORD err, const std::string& text) {
        std::cerr << text << " Code=" << err
        << " (0x" << std::hex << err << std::dec << ")" << std::endl;
    }
    #define AtErrOut(x) ErrOut(GetLastError(), x)

    class error_check{
        std::string description;
        DWORD code;
    public:
        error_check(const std::string& desc, const DWORD c) {
            description = desc;
            code = c;
        }
        void Print() const noexcept {
            std::cerr << description << " Code=" << code
            << " (0x" << std::hex << code << std::dec << ")" << std::endl;
        }
    };

    #define MakeErr(x) error_check(x, GetLastError())
    #define MakeUsrErr(x) error_check(x, -1)

    inline std::string RunCmdWithResult(const std::string& cmd) {
        std::string res;
        FILE* p = _popen(cmd.data(), "r");
        if (!p) {
            return res;
        }
        char buf[512];
        while (fgets(buf, sizeof(buf), p)) {
            res += buf;
        }
        _pclose(p);
        return res;
    }

    inline bool RunCmdNoResult(const std::string& cmd) {
        if (const int rc = std::system((cmd + " >nul 2>&1").c_str());
            rc != 0
        ) {
            std::cerr << "Command execution FAILED: (" << rc << "): " << cmd << std::endl;
            return false;
        }
        return true;
    }
}