#pragma once

#include <genesis/logging/level.hpp>

namespace genesis::logging {
    struct Config {
        Level minimum_level = Level::Info;
    };
}