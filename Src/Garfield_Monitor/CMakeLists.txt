
file(GLOB SOURCES src/*.cxx)
file(GLOB INCLUDES inc/*.h)

add_executable(monitor src/monitor.cxx)
add_dependencies(monitor datamonitor)

target_include_directories(monitor PUBLIC
								inc
                                ${DMON_INCLUDES}
)
target_link_libraries(monitor PUBLIC
                    zmq
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    datamonitor
)

install(TARGETS monitor RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
