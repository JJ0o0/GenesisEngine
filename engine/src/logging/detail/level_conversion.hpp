#pragma once

#include <genesis/logging/logger.hpp>
#include <spdlog/logger.h>

#include <cassert>

namespace genesis::logging::detail {
    [[nodiscard]]
    constexpr spdlog::level::level_enum to_spdlog_level(Level level) noexcept {
        switch (level) {
            case Level::Trace:          return spdlog::level::trace;
            case Level::Debug:          return spdlog::level::debug;
            case Level::Info:           return spdlog::level::info;
            case Level::Warning:        return spdlog::level::warn;
            case Level::Error:          return spdlog::level::err;
            case Level::Critical:       return spdlog::level::critical;
            case Level::Off:            return spdlog::level::off;
        }

        assert(false && "Invalid logging level to convert to spdlog level system");
        return spdlog::level::off;
    }
}