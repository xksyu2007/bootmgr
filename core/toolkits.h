#pragma once

namespace xksyu::bootmgr {
    void RestartSystem(const std::string& text = "", const std::string& err_text = "");
    void SetPrivilege();
    void UefiCheck();
}