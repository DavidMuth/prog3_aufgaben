
file(GLOB SOURCES CONFIGURE_DEPENDS src/**.cpp)

add_executable(aufgabe10 ${SOURCES})

target_include_directories(aufgabe10 PUBLIC include)
