cmake_minimum_required(VERSION 3.28)

project(stash C)
set(CMAKE_C_STANDARD 23)

# TODO: check DCMAKE_BUILD_TYPE add flags
if (DCMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(
    -fsanitize=address
    -Wall                   # Включает базовый набор важных предупреждений
    -Wextra                 # Включает дополнительные полезные проверки
    -Wpedantic              # Требует строгого соблюдения стандарта Си (без отсебятины компилятора)
    -Wshadow                # ОШИБКА ПЕРЕКРЫТИЯ: ругается, если одно имя перекрывает другое
    -Wmissing-prototypes    # ЗАЩИТА ОТ ЛИНКЕРА: требует, чтобы у каждой глобальной функции в .c сначала был прототип в .h
    -Wstrict-prototypes     # Запрещает объявлять функции без указания аргументов (типа void func())
    -Werror                 # ХАРДКОР: превращает ВСЕ предупреждения (warnings) в ошибки (errors), останавливая сборку
  )

  add_link_options(-fsanitize=address)
endif()

find_package(iniparser CONFIG REQUIRED)

add_executable(stash src/stash.c)

add_subdirectory(src)
add_subdirectory(tests)

target_link_libraries(
  stash PRIVATE
    app
    archivist
    router
    autocomplete
    bootstrap
    types
    commands
    spellchecking
    tools
    messages
    validators
)
