include(FetchContent)

FetchContent_Declare(
    GenesisMath
    GIT_REPOSITORY 	https://github.com/JJ0o0/GenesisMath.git
    GIT_TAG         v1.0.0
    GIT_SHALLOW     TRUE
)

FetchContent_MakeAvailable(GenesisMath)