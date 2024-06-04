cmake_minimum_required(VERSION 3.7)

# set the project name
project(DATAMONITOR_ZMQ VERSION 1.0)


set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_INSTALL_LIBDIR "${CMAKE_INSTALL_PREFIX}/lib")
set(CMAKE_INSTALL_BINDIR "${CMAKE_INSTALL_PREFIX}/bin")
set(CMAKE_INSTALL_SBINDIR "${CMAKE_INSTALL_PREFIX}/sbin")
set(CMAKE_INSTALL_INCLUDEDIR "${CMAKE_INSTALL_PREFIX}/include")



find_package(ROOT 6.18 CONFIG )



if(${ROOT_FOUND})
    message(STATUS "Root version = ${ROOT_VERSION}")
else()
    message(STATUS "Root Not Found!")
endif()


add_subdirectory(ZMQ_FAIR_Dispatcher)
add_subdirectory(SimulaFPGA)

if(${ROOT_FOUND})
    add_subdirectory(DataMonitor)
    add_subdirectory(Garfield_Monitor)
endif()


