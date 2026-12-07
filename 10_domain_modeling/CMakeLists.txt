
file(GLOB SOURCES CONFIGURE_DEPENDS src/**.cpp)

add_executable(10_domain_modeling ${SOURCES})

target_include_directories(10_domain_modeling PUBLIC include)
