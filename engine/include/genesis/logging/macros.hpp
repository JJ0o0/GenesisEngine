#pragma once

#include <genesis/logging/logger.hpp>

#if GENESIS_ENABLE_DEBUG_LOGS
    #define GENESIS_LOG_TRACE(logger, ...) (logger).log(::genesis::logging::Level::Trace, __VA_ARGS__)
    #define GENESIS_LOG_DEBUG(logger, ...) (logger).log(::genesis::logging::Level::Debug, __VA_ARGS__)
#else
    #define GENESIS_LOG_TRACE(logger, ...) ((void)0)
    #define GENESIS_LOG_DEBUG(logger, ...) ((void)0)
#endif