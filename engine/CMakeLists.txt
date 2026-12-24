add_library(GenesisEngine STATIC)
add_library(genesis::engine ALIAS GenesisEngine)

target_sources(GenesisEngine
    PRIVATE
        "src/version.cpp"
        "src/logging/logger.cpp"
        "src/logging/system.cpp"
)

target_include_directories(GenesisEngine
    PUBLIC
        include/
    PRIVATE
        src/
)

target_link_libraries(GenesisEngine
    PUBLIC
        genesis::math
    PRIVATE
        spdlog::spdlog
)

target_compile_features(GenesisEngine
    PUBLIC
        cxx_std_23
)

target_compile_definitions(GenesisEngine
    PRIVATE
        "GENESIS_ENGINE_VERSION=\"${PROJECT_VERSION}\""
    PUBLIC
        "GENESIS_ENABLE_DEBUG_LOGS=$<CONFIG:Debug>"
)

set_target_properties(GenesisEngine PROPERTIES CXX_EXTENSIONS OFF)