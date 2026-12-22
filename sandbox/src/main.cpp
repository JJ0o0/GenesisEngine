#include <genesis/version.hpp>
#include <genesis/math.hpp>
#include <print>

using namespace genesis::math;

int main() {
	std::println("Hello, Genesis Engine v{}", genesis::version());

	Vector3 position { 3, 4, 12 };
	std::println("Vector({}, {}, {}) magnitude is {}", position.x, position.y, position.z, position.magnitude());

	return 0;
}
