

file(GLOB SOURCES src/*.cpp)
file(GLOB INCLUDES inc/*.h)
file(GLOB CFG config/*)

add_executable(garfield_spy ${SOURCES})
add_dependencies(garfield_spy FPGASim SimulaClasses)

target_include_directories(garfield_spy PUBLIC
								inc
								${FPGA_INCLUDES}
								${SIM_INCLUDES}
)

target_link_libraries(garfield_spy PUBLIC
                    zmq
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    ${Boost_LIBRARIES}
                    FPGASim
                    SimulaClasses
)

install(TARGETS garfield_spy RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${CFG} DESTINATION ${CMAKE_INSTALL_BINDIR})
