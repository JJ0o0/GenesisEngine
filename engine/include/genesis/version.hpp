#pragma once

#include <string_view>

namespace genesis {
    [[nodiscard]]
    std::string_view version() noexcept;
}