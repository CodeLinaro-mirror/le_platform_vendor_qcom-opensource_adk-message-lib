option(WITH_ADK_TEST_SERVER "Enable building of the server to send or recieve ak messages remotely" ON)

add_subdirectory(adk-message-monitor)
add_subdirectory(adk-message-send)

if(WITH_ADK_TEST_SERVER)
add_subdirectory(adk-test-server)
endif(WITH_ADK_TEST_SERVER)
