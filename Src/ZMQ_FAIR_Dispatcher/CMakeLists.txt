
#[[
file(GLOB SOURCES src/*.C)

add_executable(dispytcher ${SOURCES})
add_dependencies(dispytcher SimulaClasses)

get_target_property(SIM_INCLUDES SimulaClasses INCLUDE_DIRECTORIES)

target_include_directories(dispytcher PUBLIC
    ${SIM_INCLUDES}
)

target_link_libraries(dispytcher PUBLIC
                    zmq
                    SimulaClasses
)

install(TARGETS dispytcher RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

]]

add_library(zmq_garfield_comm SHARED src/garfield_file_sender.cxx src/garfield_file_receiver.cxx src/dspbo_doard_parameters.cxx)
target_include_directories(zmq_garfield_comm PUBLIC
        inc
)


target_link_libraries(zmq_garfield_comm PUBLIC
        zmq
)

install(TARGETS zmq_garfield_comm DESTINATION ${CMAKE_INSTALL_LIBDIR})
get_target_property(GARF_ZMQ_INC zmq_garfield_comm INCLUDE_DIRECTORIES)







add_executable(zmq_fair_dispatcher src/zmq_fair_dispatcher.cxx )
add_dependencies(zmq_fair_dispatcher zmq_garfield_comm)

target_include_directories(zmq_fair_dispatcher PUBLIC
    inc
    ${GARF_ZMQ_INC}
)

target_link_libraries(zmq_fair_dispatcher PUBLIC
                    zmq
                    zmq_garfield_comm
)

install(TARGETS zmq_fair_dispatcher RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})


add_executable(zmq_fair_live_simulator src/zmq_fair_live_simulator.cxx )
add_dependencies(zmq_fair_live_simulator zmq_garfield_comm)

target_include_directories(zmq_fair_live_simulator PUBLIC
    inc
    ${GARF_ZMQ_INC}
)

target_link_libraries(zmq_fair_live_simulator PUBLIC
                    zmq
                    zmq_garfield_comm
)

install(TARGETS zmq_fair_live_simulator RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
