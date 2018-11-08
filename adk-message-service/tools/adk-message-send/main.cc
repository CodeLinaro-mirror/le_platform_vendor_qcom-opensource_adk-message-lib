/*
Copyright (c) 2018, The Linux Foundation. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:
    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above
      copyright notice, this list of conditions and the following
      disclaimer in the documentation and/or other materials provided
      with the distribution.
    * Neither the name of The Linux Foundation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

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
