#include <google/protobuf/text_format.h>
#include <unistd.h>  // sleep()
#include <iostream>
#include "adk/message-service/adk-message-service.h"

using namespace std;
using adk::msg::AdkMessage;
using adk::msg::AdkMessageService;
using google::protobuf::Reflection;
using google::protobuf::Descriptor;
using google::protobuf::FieldDescriptor;

int main(int argc, char* argv[]) {
  if (argc != 2) {
    cout << R"(Usage: adk-message-send <Text-format protocol message> e.g.
           "user {\n id: 123 extra { gender: MALE language: 'en' }\n}")"
         << endl;
    exit(EXIT_FAILURE);
  }
  std::string payload_string = argv[1];

  AdkMessageService adk_message_service("adk_message_send");

  std::cout << adk_message_service.Initialise() << endl;

  AdkMessage send_message;

  google::protobuf::TextFormat::ParseFromString(payload_string, &send_message);

  if (send_message.IsInitialized()) {
    std::cout << "Sending message:" << endl;
    send_message.PrintDebugString();
    if (!adk_message_service.Send(send_message)) {
      std::cerr << "Failed to send" << std::endl;
    }
  } else {
    cout << "ERROR: Message not initialized" << endl;
  }
  return 0;
}
