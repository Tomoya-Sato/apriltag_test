cmake_minimum_required(VERSION 3.5)
project(apriltag_test)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(APRILTAG REQUIRED apriltag)

include_directories(
  ${OpenCV_INCLUDE_DIRS}
  ${APRILTAG_INCLUDE_DIRS}
)

link_directories(
  ${APRILTAG_LIBRARY_DIRS}
)

add_executable(apriltag_test src/apriltag_test.cpp)
target_link_libraries(apriltag_test
  ${OpenCV_LIBS}
  ${APRILTAG_LIBRARIES}
)

