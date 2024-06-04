
file(GLOB SOURCES src/*.cxx)
file(GLOB INCLUDES inc/*.h)

add_library(datamonitor SHARED ${SOURCES})
target_include_directories(datamonitor PUBLIC
    inc
)

target_link_libraries(datamonitor PUBLIC
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
)

get_target_property(DMON_BUILD datamonitor BINARY_DIR)
message("DMON_BUILD = ${DMON_BUILD}")

ROOT_GENERATE_DICTIONARY(DictDGUI monitor_gui.h monitor_catselect.h LINKDEF linkdef/guiLinkDef.h MODULE datamonitor)

install(TARGETS datamonitor DESTINATION ${CMAKE_INSTALL_BINDIR})
install(TARGETS DictDGUI DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${DMON_BUILD}/libdatamonitor.rootmap DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${DMON_BUILD}/libdatamonitor_rdict.pcm DESTINATION ${CMAKE_INSTALL_BINDIR})

get_target_property(DMON_INCLUDES datamonitor INCLUDE_DIRECTORIES)
#[[
add_executable(test_dmon test/test.cxx)
add_dependencies(test_dmon datamonitor)
target_include_directories(test_dmon PUBLIC
								inc
)
target_link_libraries(test_dmon PUBLIC
                    datamonitor
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
)
install(TARGETS test_dmon RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

file(GLOB CFG cfg/*)
install(FILES ${CFG} DESTINATION ${CMAKE_INSTALL_BINDIR})]]
