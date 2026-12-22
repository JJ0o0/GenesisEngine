include(FetchContent)

FetchContent_Declare(
    GenesisMath
    GIT_REPOSITORY 	https://github.com/JJ0o0/GenesisMath.git
    GIT_TAG         v1.0.0
    GIT_SHALLOW     TRUE
)

set(SPDLOG_USE_STD_FORMAT ON)
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY 	https://github.com/gabime/spdlog.git
    GIT_TAG         v1.17.0
    GIT_SHALLOW     TRUE
)

FetchContent_MakeAvailable(GenesisMath spdlog)