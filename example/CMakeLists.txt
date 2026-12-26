include(FetchContent)

FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG release-1.10.0
)

FetchContent_Declare(sockpp GIT_REPOSITORY "https://github.com/fpagliughi/sockpp")
FetchContent_Declare(copy GIT_REPOSITORY https://github.com/google/googletest)

# FetchContent_Declare(old GIT_REPOSITORY https://example.org/old)
FetchContent_Declare(lib URL https://example.org/lib.zip)
FetchContent_MakeAvailable(googletest sockpp)
