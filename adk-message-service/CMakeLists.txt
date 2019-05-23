cmake_minimum_required (VERSION 3.1)

project(adk-message-service VERSION 0.1)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wl,--no-as-needed -lpthread ")

option(WITH_TESTS "Enable building / running of tests" OFF)
option(WITH_EXAMPLES "Enable building of examples" OFF)

include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
find_package(Protobuf REQUIRED)
find_package(XMLRPC REQUIRED c++2 libwww-client cgi-server abyss-server)


pkg_check_modules(ADK_MESSAGES adk-messages REQUIRED)
pkg_check_modules(DBUSCPP dbus-cpp>=5.0 REQUIRED)
pkg_check_modules(ADK_IPC adk-ipc REQUIRED)

add_subdirectory(src)
add_subdirectory(include)
add_subdirectory(tools)

if (WITH_EXAMPLES)
  add_subdirectory(examples)
endif(WITH_EXAMPLES)

if (WITH_TESTS)
  add_subdirectory(test)
endif(WITH_TESTS)

configure_file(
  adk-message-service.pc.in
  adk-message-service.pc
  @ONLY
)
install(
  FILES ${CMAKE_CURRENT_BINARY_DIR}/adk-message-service.pc
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
