cmake_minimum_required(VERSION 3.20)
project(Caracol C RC)

set(CMAKE_C_STANDARD 99)

# Define que é uma aplicação Windows (WIN32 no add_executable faz o papel do -mwindows)
add_executable(Caracol WIN32 main.c resources.rc)

# Linka as bibliotecas necessárias do Windows
target_link_libraries(Caracol user32 gdi32 advapi32 shell32)
# Nota: Adicionado shell32 porque seu código usa ShellExecute na Autodestruicao

if(MSVC)
    set(CompilerFlags
            CMAKE_C_FLAGS
            CMAKE_C_FLAGS_RELEASE
    )
    foreach(CompilerFlag ${CompilerFlags})
        string(REPLACE "/MD" "/MT" ${CompilerFlag} "${${CompilerFlag}}")
    endforeach()
endif()
