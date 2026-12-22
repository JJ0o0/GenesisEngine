cmake_minimum_required(VERSION 3.25)
project(
    GenesisEngine
    VERSION 0.1.0
    LANGUAGES CXX
)

option(GENESIS_BUILD_SANDBOX "Build the Genesis Sandbox application" ${PROJECT_IS_TOP_LEVEL})

add_subdirectory(engine)

if(GENESIS_BUILD_SANDBOX)
    add_subdirectory(sandbox)
endif()
