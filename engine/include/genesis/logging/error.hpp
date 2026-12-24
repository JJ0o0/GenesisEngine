#pragma once

#include <cstdint>
#include <string>

namespace genesis::logging {
    enum class ErrorCode : std::uint8_t {
        InvalidConfig = 0,
        ThreadPoolInitializationFailed = 1,
        LoggerCreationFailed = 2,
        SinkInitializationFailed = 3
    };

    struct Error {
        ErrorCode code;
        std::string message;
    };
}