cmake_minimum_required(VERSION 3.10.0)
project(earthstream VERSION 0.1.0 LANGUAGES C CXX)

find_package(FFMPEG REQUIRED)

add_executable(server src/server.cpp src/demuxer.cpp)
target_compile_features(server PUBLIC cxx_std_20)

target_include_directories(server PRIVATE ${FFMPEG_INCLUDE_DIRS} ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_directories(server PRIVATE ${FFMPEG_LIBRARY_DIRS})
target_link_libraries(server PRIVATE ${FFMPEG_LIBRARIES})

add_executable(client src/client.cpp)
target_compile_features(client PUBLIC cxx_std_20)

target_include_directories(client PRIVATE ${FFMPEG_INCLUDE_DIRS} ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_directories(client PRIVATE ${FFMPEG_LIBRARY_DIRS})
target_link_libraries(client PRIVATE ${FFMPEG_LIBRARIES})