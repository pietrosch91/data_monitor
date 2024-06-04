


add_executable(zmq_fair_dispatcher src/zmq_fair_dispatcher.cxx src/garfield_file_sender.cxx)
add_dependencies(zmq_fair_dispatcher SimulaClasses)

target_include_directories(zmq_fair_dispatcher PUBLIC
    inc
    ${SIM_INCLUDES}
)

target_link_libraries(zmq_fair_dispatcher PUBLIC
                    zmq
                    SimulaClasses
)

install(TARGETS zmq_fair_dispatcher RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})


add_executable(zmq_fair_live_simulator src/zmq_fair_live_simulator.cxx src/garfield_file_sender.cxx)
add_dependencies(zmq_fair_live_simulator SimulaClasses)

target_include_directories(zmq_fair_live_simulator PUBLIC
    inc
    ${SIM_INCLUDES}
)

target_link_libraries(zmq_fair_live_simulator PUBLIC
                    zmq
                    SimulaClasses
)

install(TARGETS zmq_fair_live_simulator RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
