cmake_minimum_required(VERSION 4.3)
project(stupidasm)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -pedantic")
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
# lexer assembler
add_executable(stupidasm main.c assembler.c assembler.h list_type.c list_type.h asm_target_section_state.c asm_target_section_state.h asm_target_table.c asm_target_table.h)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/asm_samples/" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/")