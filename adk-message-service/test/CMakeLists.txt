find_package(GTest)
  add_executable(
    adk-message-service-unit-tests
    adk-message-service-unit-tests.cc
  )

target_include_directories(
  adk-message-service-unit-tests PUBLIC
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_SOURCE_DIR}/src
  ${SDBUSCPP_INCLUDE_DIRS}
  ${ADK_MESSAGES_INCLUDE_DIRS}
)
target_link_libraries(
  adk-message-service-unit-tests
  ${CMAKE_THREAD_LIBS_INIT}
  ${GTEST_BOTH_LIBRARIES}
  ${ADK_MESSAGES_LIBRARIES}
  adk-message-service

)
# Add test executables to ctest
enable_testing()
add_test(NAME     adk-message-service-unit-tests
           COMMAND     adk-message-service-unit-tests)



