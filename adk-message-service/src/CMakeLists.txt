cmake_minimum_required(VERSION 3.0)

add_library(
  adk-message-service SHARED
  adk-message-service.cc
)

target_link_libraries(
  adk-message-service
  ${ADK_IPC_LIBRARIES}
  ${ADK_MESSAGES_LIBRARIES}
  )

target_include_directories(
  adk-message-service PUBLIC
  ${PROJECT_SOURCE_DIR}/include
  ${DBUSCPP_INCLUDE_DIRS}
  ${ADK_MESSAGES_INCLUDE_DIRS}
)

install(
  TARGETS adk-message-service
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
