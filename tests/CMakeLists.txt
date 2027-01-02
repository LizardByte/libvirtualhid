#
# Setup GoogleTest
#
set(INSTALL_GTEST OFF)
set(INSTALL_GMOCK OFF)
if(WIN32)
    set(gtest_force_shared_crt ON CACHE BOOL  # cmake-lint: disable=C0103
        "Always use msvcrt.dll" FORCE)
endif()

include(GoogleTest)
if(NOT TARGET gtest)
    add_subdirectory("${PROJECT_SOURCE_DIR}/third-party/lizardbyte-common/third-party/googletest"
                     "third-party/googletest")
endif()

set(LIZARDBYTE_COMMON_BUILD_TEST_SUPPORT ON CACHE BOOL "Build lizardbyte-common GoogleTest support helpers" FORCE)
if(NOT TARGET lizardbyte::common)
    add_subdirectory("${PROJECT_SOURCE_DIR}/third-party/lizardbyte-common"
                     "third-party/lizardbyte-common")
elseif(NOT TARGET lizardbyte::test_support)
    message(FATAL_ERROR "libvirtualhid tests require lizardbyte::test_support")
endif()
set(TEST_BINARY test_libvirtualhid)

# Recompile the library for coverage without instrumenting installed targets.
# MSVC coverage is collected externally with Microsoft.CodeCoverage.Console.
if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options(-fprofile-arcs -ftest-coverage -ggdb -O0)
    add_link_options(-fprofile-arcs -ftest-coverage)
endif()

libvirtualhid_add_library(libvirtualhid_test)

set(LIBVIRTUALHID_TEST_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_gamepad_adapter.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_gamepad_lifecycle.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_license.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_profiles.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_report.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_switch_rumble_components.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_runtime.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_broker_validation.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_vhf_input_report_queue.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_protocol.cpp")

if(TARGET virtualhid_control_model)
    list(APPEND LIBVIRTUALHID_TEST_SOURCES
         "$<TARGET_PROPERTY:virtualhid_control_model,SOURCES>"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_virtualhid_control_model.cpp")
    if(WIN32 OR APPLE)
        list(APPEND LIBVIRTUALHID_TEST_SOURCES
             "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_virtualhid_control_license_panel.cpp")
    endif()
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(LIBEVDEV REQUIRED IMPORTED_TARGET libevdev)
    pkg_check_modules(LIBINPUT REQUIRED IMPORTED_TARGET libinput)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
    if(NOT TARGET SDL3::SDL3 AND NOT TARGET SDL3::SDL3-static)
        include("${PROJECT_SOURCE_DIR}/cmake/cpm/CPM.cmake")
        CPMUsePackageLock("${PROJECT_SOURCE_DIR}/package-lock.cmake")
        CPMGetPackage(SDL3)
    endif()

    list(APPEND LIBVIRTUALHID_TEST_SOURCES
         "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/linux_backend_test_hooks.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_linux_backend.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_linux_consumers.cpp")

    if(LIBVIRTUALHID_ENABLE_XTEST)
        find_package(X11 QUIET)
    endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
    list(APPEND LIBVIRTUALHID_TEST_SOURCES
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_freebsd_backend.cpp")
elseif(WIN32)
    if(NOT TARGET nlohmann_json::nlohmann_json)
        include("${PROJECT_SOURCE_DIR}/cmake/cpm/CPM.cmake")
        CPMUsePackageLock("${PROJECT_SOURCE_DIR}/package-lock.cmake")
        CPMGetPackage(nlohmann_json)
    endif()

    list(APPEND LIBVIRTUALHID_TEST_SOURCES
         "${PROJECT_SOURCE_DIR}/src/platform/windows/driver/rotating_trace_log.cpp"
         "${PROJECT_SOURCE_DIR}/src/platform/windows/broker/xbox_360_software_device.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/windows_broker_client_test_hooks.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/windows_broker_service_test_hooks.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/windows_backend_test_hooks.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_backend.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_broker_client.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_broker_service.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_consumers.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_driver_protocol.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_windows_rotating_trace_log.cpp")
elseif(APPLE)
    list(APPEND LIBVIRTUALHID_TEST_SOURCES
         "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/macos_backend_test_hooks.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_macos_broker_protocol.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_macos_backend.cpp")
endif()

add_executable(${TEST_BINARY}
  ${LIBVIRTUALHID_TEST_SOURCES})

target_include_directories(${TEST_BINARY}
  PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/include"
  "${PROJECT_SOURCE_DIR}/src/platform/windows/broker"
  "${PROJECT_SOURCE_DIR}/src/platform/windows/shared"
  "${PROJECT_SOURCE_DIR}/src")

target_link_libraries(${TEST_BINARY}
  PRIVATE
  gmock_main
  libvirtualhid_test
  lizardbyte::test_support)

if(TARGET virtualhid_control_model)
    target_include_directories(${TEST_BINARY}
      PRIVATE
      "$<TARGET_PROPERTY:virtualhid_control_model,INCLUDE_DIRECTORIES>")
    if(WIN32 OR APPLE)
        target_link_libraries(${TEST_BINARY} PRIVATE virtualhid_imgui)
    endif()
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(${TEST_BINARY}
      PRIVATE
      PkgConfig::LIBEVDEV
      PkgConfig::LIBINPUT
      PkgConfig::SDL2)

    if(LIBVIRTUALHID_USES_GIO)
        target_sources(${TEST_BINARY} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/unit/test_linux_output_mapping.cpp")
        target_link_libraries(${TEST_BINARY} PRIVATE PkgConfig::GIO)
    endif()

    set(LIBVIRTUALHID_TEST_SDL3_TARGET SDL3::SDL3)
    if(TARGET SDL3::SDL3-static)
        set(LIBVIRTUALHID_TEST_SDL3_TARGET SDL3::SDL3-static)
    endif()
    add_executable(test_linux_sdl3_xbox_consumer
      "${CMAKE_CURRENT_SOURCE_DIR}/consumers/linux_sdl3_xbox_consumer.cpp")
    target_link_libraries(test_linux_sdl3_xbox_consumer
      PRIVATE
      libvirtualhid_test
      ${LIBVIRTUALHID_TEST_SDL3_TARGET})
    add_dependencies(${TEST_BINARY} test_linux_sdl3_xbox_consumer)
    target_compile_definitions(${TEST_BINARY}
      PRIVATE
      LIBVIRTUALHID_TEST_SDL3_XBOX_CONSUMER_PATH="$<TARGET_FILE:test_linux_sdl3_xbox_consumer>")
elseif(APPLE)
    target_link_libraries(${TEST_BINARY}
      PRIVATE
      "-framework ApplicationServices"
      "-framework Carbon"
      "-framework CoreFoundation"
      "-framework IOKit")
elseif(WIN32)
    target_compile_definitions(${TEST_BINARY}
      PRIVATE
      LIBVIRTUALHID_TEST_BINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}")
    if(MSVC)
        target_compile_options(${TEST_BINARY} PRIVATE /EHsc)
        # Only the test executable needs to support native static instrumentation.
        target_link_options(${TEST_BINARY} PRIVATE /PROFILE /INCREMENTAL:NO)
    endif()
    target_link_libraries(${TEST_BINARY}
      PRIVATE
      nlohmann_json::nlohmann_json
      advapi32
      bcrypt
      crypt32
      dinput8
      dxguid
      hid
      setupapi
      winhttp)

    if(TARGET SDL3::SDL3-static)
        target_compile_definitions(${TEST_BINARY} PRIVATE LIBVIRTUALHID_TEST_HAS_SDL3=1)
        target_link_libraries(${TEST_BINARY} PRIVATE SDL3::SDL3-static)
    elseif(TARGET SDL3::SDL3)
        target_compile_definitions(${TEST_BINARY} PRIVATE LIBVIRTUALHID_TEST_HAS_SDL3=1)
        target_link_libraries(${TEST_BINARY} PRIVATE SDL3::SDL3)
    endif()
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND LIBVIRTUALHID_ENABLE_XTEST AND X11_FOUND AND X11_XTest_FOUND)
    target_compile_definitions(${TEST_BINARY}
      PRIVATE
      LIBVIRTUALHID_HAVE_XTEST=1)
    target_include_directories(${TEST_BINARY}
      PRIVATE
      ${X11_INCLUDE_DIR}
      ${X11_XTest_INCLUDE_PATH})
    target_link_libraries(${TEST_BINARY}
      PRIVATE
      ${X11_LIBRARIES}
      ${X11_XTest_LIB})
endif()

libvirtualhid_copy_mingw_runtime(${TEST_BINARY})

gtest_discover_tests(${TEST_BINARY})
