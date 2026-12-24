#include <genesis/logging/system.hpp>
#include <genesis/version.hpp>

#include <cstdlib>
#include <print>

using namespace genesis;

int main() {
	auto logging_system = logging::System::create();

	if (!logging_system) {
		std::println(stderr, "Failed to initialize logging system: {}", logging_system.error().message);
		return EXIT_FAILURE;
	}

	const auto core_logger = logging_system->core();
	core_logger.info("Genesis Engine v{}", version());

	const auto app_logger = logging_system->application();
	app_logger.info("Welcome to Genesis Sandbox!");

	return EXIT_SUCCESS;
}
