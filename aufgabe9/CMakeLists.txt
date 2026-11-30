
file(GLOB SOURCES CONFIGURE_DEPENDS src/**.cpp)

add_executable(abgabe9 ${SOURCES})

target_include_directories(abgabe9 PUBLIC include)
