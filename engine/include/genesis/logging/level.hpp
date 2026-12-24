#pragma once

#include <cstdint>

namespace genesis::logging {
    enum class Level : std::uint8_t {
        Trace = 0,
        Debug = 1,
        Info = 2,
        Warning = 3,
        Error = 4,
        Critical = 5,
        Off = 6
    };
}