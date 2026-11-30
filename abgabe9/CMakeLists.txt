
file(GLOB SOURCES CONFIGURE_DEPENDS src/**.cpp)

add_executable(aufgabe9 ${SOURCES})

target_include_directories(aufgabe9 PUBLIC include)
