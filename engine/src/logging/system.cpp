#include <genesis/logging/system.hpp>

#include <spdlog/async.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include "detail/level_conversion.hpp"
#include "detail/logger_impl.hpp"

#include <exception>
#include <cstddef>
#include <utility>
#include <cassert>
#include <memory>

namespace genesis::logging {
    namespace {
        constexpr std::size_t queue_capacity = 8192;
        constexpr std::size_t worker_count = 1;

        #if GENESIS_ENABLE_DEBUG_LOGS
            constexpr auto overflow_policy = spdlog::async_overflow_policy::block;
        #else
            constexpr auto overflow_policy = spdlog::async_overflow_policy::overrun_oldest;
        #endif
    }

    struct System::Impl {
        std::shared_ptr<spdlog::details::thread_pool> thread_pool;
        std::shared_ptr<spdlog::sinks::sink> console_sink;

        Logger::Impl core;
        Logger::Impl application;
    };

    System::System(std::unique_ptr<Impl> impl) noexcept : m_impl(std::move(impl)) {}

    std::expected<System, Error> System::create(const Config& config) {
        if (config.minimum_level > Level::Off) {
            return std::unexpected(Error { ErrorCode::InvalidConfig, "Invalid minimum logging level" });
        }

        auto impl = std::make_unique<System::Impl>();

        try {
            impl->thread_pool = std::make_shared<spdlog::details::thread_pool>(queue_capacity, worker_count);
        } catch (const std::exception& exception) {
            return std::unexpected(Error { ErrorCode::ThreadPoolInitializationFailed, exception.what() });
        }

        try {
            impl->console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_st>();
        } catch (const std::exception& exception) {
            return std::unexpected(Error { ErrorCode::SinkInitializationFailed, exception.what() });
        }

        try {
            impl->core.backend = std::make_shared<spdlog::async_logger>("Core", impl->console_sink, impl->thread_pool, overflow_policy);
            impl->application.backend = std::make_shared<spdlog::async_logger>("Application", impl->console_sink, impl->thread_pool, overflow_policy);
        } catch (const std::exception& exception) {
            return std::unexpected(Error { ErrorCode::LoggerCreationFailed, exception.what() });
        }

        const auto spdlog_minimum_level = detail::to_spdlog_level(config.minimum_level);
        impl->core.backend->set_level(spdlog_minimum_level);
        impl->application.backend->set_level(spdlog_minimum_level);

        return System(std::move(impl));
    }

    System::~System() noexcept = default;
    System::System(System&&) noexcept = default;

    Logger System::core() const noexcept {
        assert(m_impl != nullptr && "Cannot access a logger from a moved-from logging system");
        return Logger(m_impl->core); 
    }

    Logger System::application() const noexcept {
        assert(m_impl != nullptr && "Cannot access a logger from a moved-from logging system");
        return Logger(m_impl->application);
    }
}