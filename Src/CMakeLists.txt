cmake_minimum_required(VERSION 3.7)

# set the project name
project(GARFIELD_SPY VERSION 1.0)

SET(CMAKE_CXX_FLAGS ${CMAKE_C_FLAGS} "-pthread")


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_INSTALL_LIBDIR "${CMAKE_INSTALL_PREFIX}/lib")
set(CMAKE_INSTALL_BINDIR "${CMAKE_INSTALL_PREFIX}/bin")
set(CMAKE_INSTALL_SBINDIR "${CMAKE_INSTALL_PREFIX}/sbin")
set(CMAKE_INSTALL_INCLUDEDIR "${CMAKE_INSTALL_PREFIX}/include")

set(CONFIG_DIR "/etc/monitor_suite")


find_package(ROOT 6.18 CONFIG )
find_package(Boost 1.4 COMPONENTS program_options )



if(${ROOT_FOUND})
    message(STATUS "Root version = ${ROOT_VERSION}")
else()
    message(STATUS "Root Not Found!")
endif()

if(${Boost_FOUND})
    message(STATUS "BOOST version = ${Boost_VERSION}")
else()
    message(STATUS "BOOST Not Found!")
endif()

add_subdirectory(SimulaFPGA)
add_subdirectory(Garfield_Parser)
add_subdirectory(ZMQ_FAIR_Dispatcher)
add_subdirectory(ZMQ_GCU_Dispatcher)

if(${ROOT_FOUND})
    add_subdirectory(Garfield_Spy_New)
    add_subdirectory(DataMonitor)
    add_subdirectory(Garfield_Monitor)
    add_subdirectory(Garfield_GCU_Monitor)
endif()


