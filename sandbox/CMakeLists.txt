add_executable(GenesisSandbox
    "src/main.cpp"
)

target_link_libraries(GenesisSandbox
    PRIVATE
        genesis::engine
)

set_target_properties(GenesisSandbox PROPERTIES CXX_EXTENSIONS OFF)