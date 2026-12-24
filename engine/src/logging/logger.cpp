#include <genesis/logging/logger.hpp>

#include "logger_impl.hpp"

#include <cassert>

namespace genesis::logging {
    namespace {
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

	bool Logger::should_log(Level level) const noexcept {
        const auto spdlog_level = to_spdlog_level(level);
        if (spdlog_level == spdlog::level::off) {
            return false;
        }

        #if !GENESIS_ENABLE_DEBUG_LOGS
            if (spdlog_level == spdlog::level::trace || spdlog_level == spdlog::level::debug) {
                return false;
            }
        #endif

        return m_impl->backend->should_log(spdlog_level);
    }

    void Logger::log(Level level, std::string_view message) const {
        if (!should_log(level)) {
            return;
        }

        const auto spdlog_level = to_spdlog_level(level);
        m_impl->backend->log(spdlog_level, message);
    }
}