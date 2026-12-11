cmake_minimum_required(VERSION 3.5)

add_compile_options(-fdiagnostics-color=always)

# Custom & project components live inside ./components/ (auto-discovered by ESP-IDF)

set(EXCLUDE_COMPONENTS "coap" "asio")
set(PROJECT_VER "1.2")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(8_final)
