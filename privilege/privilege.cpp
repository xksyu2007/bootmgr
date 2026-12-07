#include "../shared.h"

namespace xksyu::bootmgr {
    bool SetPrivilege() {
        HANDLE process_token_handle;
        LUID privilege_fm, privilege_st;
        if (OpenProcessToken(
            GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &process_token_handle
        )) {
            if (LookupPrivilegeValueA(
                nullptr, SE_SYSTEM_ENVIRONMENT_NAME, &privilege_fm
                ) && LookupPrivilegeValueA(
                    nullptr, SE_SHUTDOWN_NAME, &privilege_st
                )) {
                struct {
                    DWORD PrivilegeCount;
                    LUID_AND_ATTRIBUTES Privileges[2];
                } new_privileges{};
                new_privileges.PrivilegeCount = 2;
                new_privileges.Privileges[0].Luid = privilege_fm;
                new_privileges.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
                new_privileges.Privileges[1].Luid = privilege_st;
                new_privileges.Privileges[1].Attributes = SE_PRIVILEGE_ENABLED;
                if(AdjustTokenPrivileges(
                    process_token_handle, false, reinterpret_cast<PTOKEN_PRIVILEGES>(&new_privileges), 0, nullptr, nullptr
                )){
                    return true;
                }
                AtErrOut("Apply privileges FAILED.");
                return false;
            }
            AtErrOut("Get privileges id FAILED.");
            return false;
        }
        AtErrOut("Get privileges token FAILED.");
        return false;
    }
}