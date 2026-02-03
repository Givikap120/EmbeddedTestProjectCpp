set(EXECUTABLE windows_host)

add_executable(${EXECUTABLE} main.cpp)

target_link_libraries(${EXECUTABLE} PRIVATE ws2_32)