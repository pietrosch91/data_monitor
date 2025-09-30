
file(GLOB SOURCES src/*.cxx)
file(GLOB INCLUDES inc/*.h)

add_executable(garfield_gcu_monitor src/monitor.cxx)
add_dependencies(garfield_gcu_monitor datamonitor zmq_gcu_comm)

target_include_directories(garfield_gcu_monitor PUBLIC
								inc
                                ${DMON_INCLUDES}
                                ${GCU_ZMQ_INC}
)
target_link_libraries(garfield_gcu_monitor PUBLIC
                    zmq
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    datamonitor
                    zmq_gcu_comm
)
target_compile_definitions(garfield_gcu_monitor PUBLIC GMON_CONFIG_DIR=\"${CONFIG_DIR}/garfield/monitor/\" )

install(DIRECTORY cfg/ DESTINATION ${CONFIG_DIR}/garfield/monitor/)

install(TARGETS garfield_gcu_monitor RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
