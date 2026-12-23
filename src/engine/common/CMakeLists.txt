set(LIB common)

add_library(${LIB} STATIC
    src/file_io.cpp
    src/file_sys.cpp
    src/file_wad.cpp
    src/host_event.cpp
    src/host_frame.cpp
    src/host_sys.cpp
    src/mem_sys.cpp
    src/mem_zone.cpp
)

target_include_directories(${LIB} PRIVATE ${PACKAGE_BINARY_DIR})
target_include_directories(${LIB} PUBLIC "./include")
target_link_libraries(${LIB} PRIVATE client server ${SDL2_LIB})
