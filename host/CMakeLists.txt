#find_package(fmt CONFIG REQUIRED)
#find_package(Catch2 CONFIG REQUIRED)

add_executable(host
  #main.cpp
)

target_include_directories(host PRIVATE
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(host PRIVATE
  #fmt::fmt
  #Catch2::Catch2WithMain
)
