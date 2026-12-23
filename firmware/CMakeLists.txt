cmake_minimum_required(VERSION 3.16.0)

# Componentes ESP-IDF puros do submódulo external/dev-libraries e das
# bibliotecas portáveis de cálculo/HAL do produto.
set(EXTRA_COMPONENT_DIRS
    "${CMAKE_CURRENT_LIST_DIR}/../external/dev-libraries/embedded/components"
    "${CMAKE_CURRENT_LIST_DIR}/lib")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(helike_ii)
