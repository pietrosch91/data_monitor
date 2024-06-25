
file(GLOB SOURCES src/*.cxx)
file(GLOB INCLUDES inc/*.h)

add_library(datamonitor SHARED ${SOURCES} src/tinyexpr.c)
target_include_directories(datamonitor PUBLIC
    inc
)

target_link_libraries(datamonitor PUBLIC
                    ROOT::Core
                    ROOT::Tree
                    ROOT::Graf
                    ROOT::Gui
                    pugixml
)

get_target_property(DMON_BUILD datamonitor BINARY_DIR)
message("DMON_BUILD = ${TDMON_BUILD}")

ROOT_GENERATE_DICTIONARY(Dictdatamonitor monitor_gui.h monitor_zoom_gui.h monitor_catselect.h LINKDEF linkdef/guiLinkDef.h MODULE datamonitor)

install(TARGETS datamonitor DESTINATION ${CMAKE_INSTALL_BINDIR})
#install(TARGETS DictDGUI DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${DMON_BUILD}/libdatamonitor.rootmap DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${DMON_BUILD}/libdatamonitor_rdict.pcm DESTINATION ${CMAKE_INSTALL_BINDIR})

get_target_property(DMON_INCLUDES datamonitor INCLUDE_DIRECTORIES)
