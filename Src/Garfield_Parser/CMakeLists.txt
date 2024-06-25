
file(GLOB SOURCES src/*.cxx)
file(GLOB INCLUDES inc/*.h)

add_library(garfParser SHARED ${SOURCES})
target_include_directories(garfParser PUBLIC
    inc
)

install(TARGETS garfParser DESTINATION ${CMAKE_INSTALL_BINDIR})
get_target_property(GARF_INCLUDES garfParser INCLUDE_DIRECTORIES)

