cmake_minimum_required(VERSION 3.16.0)

set(COMP ${CMAKE_CURRENT_LIST_DIR}/../components)
set(RMAKER ${COMP}/esp-rainmaker)
set(LIB ${COMP}/esp-idf-lib/components)
set(PROJECT_VER "1.0.0")

set(EXCLUDE_COMPONENTS rmaker_matter_controller)

set(EXTRA_COMPONENT_DIRS
    ${CMAKE_CURRENT_LIST_DIR}/src
    ${COMP}/ch9_common
    ${LIB}/esp_idf_lib_helpers
    ${LIB}/i2cdev
    ${LIB}/bmp280
    ${LIB}/tsl2561
    ${RMAKER}/components
    ${RMAKER}/examples/common
)

if(EXISTS "${RMAKER}/components/esp-insights/components")
    list(APPEND EXTRA_COMPONENT_DIRS
        ${RMAKER}/components/esp-insights/components
    )
endif()

list(REMOVE_DUPLICATES EXTRA_COMPONENT_DIRS)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(sensor)
