#pragma once

#include <genesis/logging/logger.hpp>
#include <spdlog/logger.h>

#include <memory>

namespace genesis::logging {
    struct Logger::Impl {
        std::shared_ptr<spdlog::logger> backend;
    };
}