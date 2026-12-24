#pragma once

#include <genesis/logging/logger.hpp>
#include <genesis/logging/config.hpp>
#include <genesis/logging/error.hpp>

#include <expected>
#include <memory>

namespace genesis::logging {
    class System {
        public:
            [[nodiscard]]
            static std::expected<System, Error> create(const Config& config = {});

            ~System() noexcept;

            System(const System&) = delete;
            System& operator=(const System&) = delete;
            
            System(System&&) noexcept;
            System& operator=(System&&) = delete;

            [[nodiscard]]
            Logger core() const noexcept;

            [[nodiscard]]
            Logger application() const noexcept;
        private:
            struct Impl;
            std::unique_ptr<Impl> m_impl;

            explicit System(std::unique_ptr<Impl> impl) noexcept;
    };
}