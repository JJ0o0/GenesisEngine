#pragma once

#include <genesis/logging/level.hpp>

#include <string_view>
#include <utility>
#include <format>

namespace genesis::logging {
	class Logger {
        friend class System;
		public:
			[[nodiscard]]
			bool should_log(Level level) const noexcept;

			void log(Level level, std::string_view message) const;

			template<typename... Args>
			requires (sizeof...(Args) > 0)
			void log(Level level, std::format_string<Args...> format, Args&&... args) const {
				log_formatted(level, format, std::forward<Args>(args)...);
			}

			template<typename... Args>
			void info(std::format_string<Args...> format, Args&&... args) const {
				log_formatted(Level::Info, format, std::forward<Args>(args)...);
			}

			template<typename... Args>
			void warning(std::format_string<Args...> format, Args&&... args) const {
				log_formatted(Level::Warning, format, std::forward<Args>(args)...);
			}

			template<typename... Args>
			void error(std::format_string<Args...> format, Args&&... args) const {
				log_formatted(Level::Error, format, std::forward<Args>(args)...);
			}

			template<typename... Args>
			void critical(std::format_string<Args...> format, Args&&... args) const {
				log_formatted(Level::Critical, format, std::forward<Args>(args)...);
			}
		private:
            struct Impl;
            explicit Logger(Impl& impl) noexcept : m_impl(&impl) {}

			template<typename... Args>
			void log_formatted(Level level, std::format_string<Args...> format, Args&&... args) const {
				if (!should_log(level)) {
					return;
				}

				log(level, std::format(format, std::forward<Args>(args)...));
			}

			Impl* m_impl;
	};
}
