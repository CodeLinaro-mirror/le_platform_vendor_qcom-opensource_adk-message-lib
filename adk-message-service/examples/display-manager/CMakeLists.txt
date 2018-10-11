cmake_minimum_required(VERSION 3.0)

project(display-manager)

# Compilation options
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wl,--no-as-needed -lpthread")

include(GNUInstallDirs)
include(FindProtobuf)
find_package(Protobuf REQUIRED)
find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)

pkg_check_modules(DBUSCPP dbus-cpp>=5.0 REQUIRED)
pkg_check_modules(ADK_MESSAGE_SERVICE adk-message-service REQUIRED)
pkg_check_modules(PROCESS_CPP process-cpp)

add_executable (
  ${PROJECT_NAME}
  display-manager.cc
)

target_link_libraries (
  ${PROJECT_NAME}
  ${CMAKE_THREAD_LIBS_INIT}
  ${DBUSCPP_LIBRARIES}
  ${ADK_MESSAGE_SERVICE_LIBRARIES}
  ${PROCESS_CPP_LIBRARIES}
)

target_include_directories (
  ${PROJECT_NAME} PUBLIC
  ${DBUSCPP_INCLUDE_DIRS}
)

install(
  TARGETS ${PROJECT_NAME} RUNTIME
  DESTINATION ${CMAKE_INSTALL_BINDIR}
)
