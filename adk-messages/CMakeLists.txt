cmake_minimum_required (VERSION 3.1)

project(adk-messages VERSION 0.1)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wl,--no-as-needed -lpthread")
include(GNUInstallDirs)

include(FindProtobuf)

find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)
find_package(Protobuf REQUIRED)

file(
  GLOB_RECURSE PROTO_SOURCE_FILES CONFIGURE_DEPENDS
  ${PROJECT_SOURCE_DIR}/adk_message/*.proto
)

add_custom_command(
  OUTPUT ${PROJECT_BINARY_DIR}/messages/messages.cc
  COMMAND ${PROJECT_SOURCE_DIR}/process_proto.sh ${PROJECT_SOURCE_DIR}/adk_message ${PROJECT_BINARY_DIR}/messages
  COMMENT "Processing .proto files"
  DEPENDS ${PROTO_SOURCE_FILES}
)

add_custom_target(
  ${PROJECT_NAME}-generated-source ALL
  DEPENDS ${PROJECT_BINARY_DIR}/messages/messages.cc
)

add_library(
  ${PROJECT_NAME} SHARED
  ${PROJECT_BINARY_DIR}/messages/messages.cc
)

add_dependencies(${PROJECT_NAME} ${PROJECT_NAME}-generated-source)

target_include_directories(
  ${PROJECT_NAME} PUBLIC
  ${PROJECT_BINARY_DIR}/messages
  ${Protobuf_INCLUDE_DIRS}
)

install(
  DIRECTORY ${PROJECT_BINARY_DIR}/messages
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/adk/
  FILES_MATCHING PATTERN "*.h"
)

install(
  TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

configure_file(
  adk-messages.pc.in
  adk-messages.pc
  @ONLY
)

install(
  FILES ${CMAKE_CURRENT_BINARY_DIR}/adk-messages.pc
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
