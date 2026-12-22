#include <genesis/version.hpp>

namespace genesis {
    std::string_view version() noexcept {
        return GENESIS_ENGINE_VERSION;
    }
}