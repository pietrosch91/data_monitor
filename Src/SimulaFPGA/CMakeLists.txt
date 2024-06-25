

if(${ROOT_FOUND})
    file(GLOB SOURCES src/p*.cpp)

    add_library(FPGASim SHARED ${SOURCES})
    add_dependencies(FPGASim zmq_garfield_comm)

    target_include_directories(FPGASim PUBLIC
        inc
        ${GARF_ZMQ_INC}
    )

    target_link_libraries(FPGASim PUBLIC
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    zmq_garfield_comm
    )

    install(TARGETS FPGASim DESTINATION ${CMAKE_INSTALL_BINDIR})
    get_target_property(FPGA_INCLUDES FPGASim INCLUDE_DIRECTORIES)
endif()
