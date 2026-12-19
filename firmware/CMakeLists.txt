cmake_minimum_required(VERSION 3.16.0)

# Componentes ESP-IDF puros do submódulo external/dev-libraries.
set(EXTRA_COMPONENT_DIRS
    "${CMAKE_CURRENT_LIST_DIR}/../external/dev-libraries/embedded/components")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(helike_ii)
