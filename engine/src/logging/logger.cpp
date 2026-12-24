#include <genesis/logging/logger.hpp>

#include "detail/level_conversion.hpp"
#include "detail/logger_impl.hpp"

#include <cassert>

namespace genesis::logging {
	bool Logger::should_log(Level level) const noexcept {
        const auto spdlog_level = detail::to_spdlog_level(level);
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

        const auto spdlog_level = detail::to_spdlog_level(level);
        m_impl->backend->log(spdlog_level, message);
    }
}