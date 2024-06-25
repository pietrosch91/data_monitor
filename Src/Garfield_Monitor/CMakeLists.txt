
file(GLOB SOURCES src/*.cxx)
file(GLOB INCLUDES inc/*.h)

add_executable(garfield_monitor src/monitor.cxx)
add_dependencies(garfield_monitor datamonitor zmq_garfield_comm)

target_include_directories(garfield_monitor PUBLIC
								inc
                                ${DMON_INCLUDES}
                                ${GARF_ZMQ_INC}
)
target_link_libraries(garfield_monitor PUBLIC
                    zmq
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    datamonitor
                    zmq_garfield_comm
)

install(TARGETS garfield_monitor RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
