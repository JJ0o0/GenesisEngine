#include <genesis/version.hpp>
#include <print>

int main() {
    std::println("Hello, Genesis Engine v{}", genesis::version());
    return 0;
}