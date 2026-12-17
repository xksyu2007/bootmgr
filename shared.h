#pragma once
#include <windows.h>
#include <iostream>
#include <string>

namespace xksyu::bootmgr {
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

    inline void RunCmdNoResult(const std::string& cmd) {
        if (const int rc = std::system((cmd + " >nul 2>&1").c_str());
            rc != 0
        ) {
            throw MakeUsrErr("Command execution FAILED in command: \"" + cmd + "\"\n" + std::to_string(rc));
        }
    }
}
