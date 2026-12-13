cmake_minimum_required(VERSION 3.16)

# Отдельный проект BUTTON: кнопка BOOT (GPIO0) — клики 1..5 и удержание.
# Библиотека — components/button/ (её же подключают другие прошивки).

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(BUTTON)
