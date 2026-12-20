# windows specific packaging
set(CPACK_PACKAGE_INSTALL_DIRECTORY "${CPACK_PACKAGE_NAME}")

if(NOT LIBVIRTUALHID_BUILD_WINDOWS_DRIVER)
    set(CPACK_MONOLITHIC_INSTALL ON)
    return()
endif()

set(CPACK_COMPONENTS_ALL driver)
set(CPACK_COMPONENTS_GROUPING ALL_COMPONENTS_IN_ONE)
set(CPACK_INSTALL_CMAKE_PROJECTS "${CMAKE_BINARY_DIR};${CMAKE_PROJECT_NAME};driver;/")

set(LIBVIRTUALHID_DRIVER_TEST_CERTIFICATE "" CACHE FILEPATH
    "Optional public test certificate to include in the Windows driver installer.")
set(LIBVIRTUALHID_DRIVER_LICENSE_FILE
    "${PROJECT_SOURCE_DIR}/LICENSES/LicenseRef-LizardByte-SAL-1.0.md")

install(FILES
        "${PROJECT_SOURCE_DIR}/scripts/windows/libvirtualhid-driver-common.ps1"
        "${PROJECT_SOURCE_DIR}/scripts/windows/install-driver.ps1"
        "${PROJECT_SOURCE_DIR}/scripts/windows/set-driver-state.ps1"
        "${PROJECT_SOURCE_DIR}/scripts/windows/uninstall-driver.ps1"
  DESTINATION "scripts/windows"
  COMPONENT driver)

if(NOT TARGET gamepad_adapter)
    message(FATAL_ERROR
            "The Windows driver installer requires BUILD_EXAMPLES=ON so the "
            "gamepad_adapter validation tool can be packaged.")
endif()

if(NOT TARGET virtualhid_control)
    message(FATAL_ERROR
            "The Windows driver installer requires LIBVIRTUALHID_BUILD_TOOLS=ON "
            "so the virtualhid_control UI tool can be packaged.")
endif()

if(NOT TARGET libvirtualhid_driver_setup)
    message(FATAL_ERROR
            "The Windows driver installer requires the native libvirtualhid_driver_setup helper.")
endif()

if(NOT TARGET libvirtualhid_broker)
    message(FATAL_ERROR
            "The Windows driver installer requires LIBVIRTUALHID_BUILD_WINDOWS_BROKER=ON "
            "so the broker service can be packaged.")
endif()

install(TARGETS gamepad_adapter
  RUNTIME DESTINATION "tools/windows"
  COMPONENT driver)

install(TARGETS virtualhid_control
  RUNTIME DESTINATION "tools/windows"
  COMPONENT driver)

if(LIBVIRTUALHID_DRIVER_TEST_CERTIFICATE)
    install(FILES "${LIBVIRTUALHID_DRIVER_TEST_CERTIFICATE}"
      DESTINATION "certificates"
      RENAME "libvirtualhid-ci-test.cer"
      COMPONENT driver
      OPTIONAL)
endif()

install(FILES
        "${PROJECT_SOURCE_DIR}/LICENSES/MIT.md"
        "${PROJECT_SOURCE_DIR}/LICENSES/HIDMaestro-MIT.md"
  DESTINATION "licenses"
  COMPONENT driver)

install(FILES "${LIBVIRTUALHID_DRIVER_LICENSE_FILE}"
  DESTINATION "licenses"
  RENAME "LicenseRef-LizardByte-SAL-1.0.md"
  COMPONENT driver)

set(CPACK_COMPONENT_DRIVER_DISPLAY_NAME "Windows UMDF Driver")
set(CPACK_COMPONENT_DRIVER_DESCRIPTION "libvirtualhid Windows UMDF virtual HID driver package.")
set(CPACK_COMPONENT_DRIVER_REQUIRED true)

include("${CMAKE_CURRENT_LIST_DIR}/windows_wix.cmake")
