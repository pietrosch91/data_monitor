

add_library(SimulaClasses SHARED src/SimulaClasses.cpp)
target_include_directories(SimulaClasses PUBLIC
    inc
)

install(TARGETS SimulaClasses DESTINATION ${CMAKE_INSTALL_BINDIR})
get_target_property(SIM_INCLUDES SimulaClasses INCLUDE_DIRECTORIES)

#[[
if(${ROOT_FOUND})
    file(GLOB SOURCES src/p*.cpp)

    add_library(FPGASim SHARED ${SOURCES})
    add_dependencies(FPGASim SimulaClasses)

    target_include_directories(FPGASim PUBLIC
        inc
    )

    target_link_libraries(FPGASim PUBLIC
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    SimulaClasses
    )

    install(TARGETS FPGASim DESTINATION ${CMAKE_INSTALL_BINDIR})
    get_target_property(FPGA_INCLUDES SimulaClasses INCLUDE_DIRECTORIES)
endif()]]
