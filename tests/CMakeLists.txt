# Standalone unit-test build for epica_auth, using JUCE's built-in UnitTest framework.
#
#   cmake -S tests -B build/tests -DEPICA_AUTH_JUCE_DIR=/path/to/JUCE
#   cmake --build build/tests
#   ctest --test-dir build/tests --output-on-failure
#
# Without EPICA_AUTH_JUCE_DIR, JUCE is fetched from GitHub.

cmake_minimum_required(VERSION 3.22)
project(EpicaAuthTests VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EPICA_AUTH_JUCE_DIR "" CACHE PATH "Local JUCE checkout (fetched from GitHub when empty)")

if(EPICA_AUTH_JUCE_DIR)
    add_subdirectory(${EPICA_AUTH_JUCE_DIR} ${CMAKE_BINARY_DIR}/juce)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG master
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/.. ${CMAKE_BINARY_DIR}/EpicaAuth)

juce_add_console_app(EpicaAuthTests PRODUCT_NAME "EpicaAuthTests")

target_sources(EpicaAuthTests PRIVATE
    Main.cpp
    XORTests.cpp
    PlatformsTests.cpp)

# Dummy values for the compile definitions every plugin normally provides.
target_compile_definitions(EpicaAuthTests PRIVATE
    JUCE_UNIT_TESTS=1
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    EPICA_AUTH_ALLOW_NO_CURL=1
    JUCE_MODAL_LOOPS_PERMITTED=1
    AUTH_SERVER_URL="http://localhost"
    SERVER_TOKEN="test-server-token"
    AUTHORIZATION_TOKEN="test-authorization-token"
    XOR_KEY="test-xor-key"
    PLUGIN_SLUG="epica-auth-tests"
    STACKS_PRODUCT_ID="test")

target_link_libraries(EpicaAuthTests PRIVATE
    epica_auth
    juce::juce_core
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_recommended_config_flags)

# Silence compiler warnings (module + JUCE sources compile into this target).
target_compile_options(EpicaAuthTests PRIVATE $<IF:$<CXX_COMPILER_ID:MSVC>,/w,-w>)

enable_testing()
add_test(NAME EpicaAuthTests COMMAND EpicaAuthTests)
