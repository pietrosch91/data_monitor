

file(GLOB SOURCES src/*.cxx)
file(GLOB INCLUDES inc/*.h)
file(GLOB CFG cfg/*.dat)

add_executable(spynew progs/spynew.cxx ${SOURCES})
add_dependencies(spynew garfParser zmq_garfield_comm)
target_include_directories(spynew PUBLIC
								inc
                                ${GARF_INCLUDES}
                                ${GARF_ZMQ_INC}
)
target_link_libraries(spynew PUBLIC
                    zmq
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    garfParser
                    zmq_garfield_comm
)
install(TARGETS spynew RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})



add_executable(spy_tracer progs/spy_tracer.cxx ${SOURCES})
add_dependencies(spy_tracer garfParser zmq_garfield_comm)
target_include_directories(spy_tracer PUBLIC
								inc
								${GARF_INCLUDES}
								 ${GARF_ZMQ_INC}
)
target_link_libraries(spy_tracer PUBLIC
                    zmq
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    garfParser
                    zmq_garfield_comm
)
install(TARGETS spy_tracer RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})


install(FILES ${CFG} DESTINATION ${CONFIG_DIR}/garfield/spy)


add_executable(spy_fpga progs/spy_fpga.cxx ${SOURCES})
add_dependencies(spy_fpga zmq_garfield_comm FPGASim garfParser)
target_include_directories(spy_fpga PUBLIC
								inc
								${FPGA_INCLUDES}
								${GARF_INCLUDES}
								${GARF_ZMQ_INC}
)
target_link_libraries(spy_fpga PUBLIC
                    zmq
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    zmq_garfield_comm
                    FPGASim
                    garfParser
)
install(TARGETS spy_fpga RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

target_compile_definitions(spynew PUBLIC SPY_CONFIG_DIR=\"${CONFIG_DIR}/garfield/spy\")
target_compile_definitions(spy_tracer PUBLIC SPY_CONFIG_DIR=\"${CONFIG_DIR}/garfield/spy\")
target_compile_definitions(spy_fpga PUBLIC SPY_CONFIG_DIR=\"${CONFIG_DIR}/garfield/spy\")



