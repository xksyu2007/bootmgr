#include "../shared.h"
#include "toolkits.h"

namespace xksyu::bootmgr {
    void SetPrivilege() {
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
                    throw MakeErr("Apply privileges FAILED.");
                }
                throw MakeErr("Get privileges id FAILED.");
            }
        }
        throw MakeErr("Get privileges token FAILED.");
    }

    void RestartSystem(const std::string& text = "", const std::string& err_text = "") {
        if(InitiateShutdownA(nullptr, const_cast<char*>(text.data()),
                3, SHUTDOWN_RESTART,
                SHTDN_REASON_MAJOR_OPERATINGSYSTEM | SHTDN_REASON_MINOR_RECONFIG | SHTDN_REASON_FLAG_PLANNED
            ) != ERROR_SUCCESS
        ) {
            throw MakeErr(err_text);
        }
    }

    void UefiCheck() {
        FIRMWARE_TYPE firmwareType;
        if (!GetFirmwareType(&firmwareType)
            || firmwareType != FirmwareTypeUefi) {
            throw MakeErr("UNSUPPORT firmware type.");
        }
    }
}