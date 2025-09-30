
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

file (GLOB DBSOURCES DataBaseLib/Src/*.cxx)

add_library(zmq_gcu_comm SHARED src/gcu_file_sender.cxx src/gcu_file_receiver.cxx ${DBSOURCES})
target_include_directories(zmq_gcu_comm PUBLIC
        inc
        DataBaseLib/Inc
)

target_link_libraries(zmq_gcu_comm PUBLIC
        pugixml
        zmq
)

install(TARGETS zmq_gcu_comm DESTINATION ${CMAKE_INSTALL_LIBDIR})
get_target_property(GCU_ZMQ_INC zmq_gcu_comm INCLUDE_DIRECTORIES)

add_executable(zmq_gcu_live_simulator src/zmq_gcu_live_simulator.cxx )
add_dependencies(zmq_gcu_live_simulator zmq_gcu_comm)

target_include_directories(zmq_gcu_live_simulator PUBLIC
    inc
    ${GCU_ZMQ_INC}
)

target_link_libraries(zmq_gcu_live_simulator PUBLIC
                    zmq
                    pugixml
                    zmq_gcu_comm
                    
)

install(TARGETS zmq_gcu_live_simulator RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
