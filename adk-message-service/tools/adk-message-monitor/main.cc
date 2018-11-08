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

#include <unistd.h>  // sleep()
#include <iostream>
#include <list>
#include <string>
#include "adk/message-service/adk-message-service.h"

using std::cout;
using std::endl;
using std::cerr;
using adk::msg::AdkMessage;
using adk::msg::AdkMessageService;
using adk::msg::msg_name_to_oneof_id;
using google::protobuf::Reflection;
using google::protobuf::Descriptor;
using google::protobuf::FieldDescriptor;
int main(int argc, char* argv[]) {
  bool aflag = false;
  bool gflag = false;
  std::string gvalue;
  int c;
  opterr = 0;
  while ((c = getopt(argc, argv, "ag:")) != -1) switch (c) {
      case 'a':
        aflag = true;
        break;
      case 'g':
        gflag = true;
        gvalue = optarg;
        break;
      case '?':
        if (optopt == 'g')
          fprintf(stderr, "Option -%c requires an argument.\n", optopt);
        else if (isprint(optopt))
          fprintf(stderr, "Unknown option `-%c'.\n", optopt);
        else
          fprintf(stderr, "Unknown option character `\\x%x'.\n", optopt);
        return 1;
      default:
        std::exit(EXIT_FAILURE);
    }

  sigset_t signal_set;
  if (sigemptyset(&signal_set) < 0) {
    std::cout << "ERROR: Unable to create process signal mask" << std::endl;
    std::exit(EXIT_FAILURE);
  }
  if (sigaddset(&signal_set, SIGINT) < 0) {
    std::cout << "ERROR: Unable to add to process signal mask" << std::endl;
    std::exit(EXIT_FAILURE);
  }
  if (sigprocmask(SIG_BLOCK, &signal_set, nullptr) < 0) {
    std::cout << "ERROR: Unable to set process signal mask" << std::endl;
    std::exit(EXIT_FAILURE);
  }

  AdkMessageService adk_message_service("adk_message_monitor");
  if (!adk_message_service.Initialise()) {
    cerr << "Error: unable to initialise ADK message service" << endl;
  }

  if (aflag) {
    for (auto& map_entry : msg_name_to_oneof_id) {
      auto oneof_id = map_entry.second;
      adk_message_service.Subscribe(oneof_id,
                                    [](AdkMessage& received_message) {
                                      std::cout << "Received Message:"
                                                << std::endl;
                                      received_message.PrintDebugString();
                                    });
    }
  } else if (gflag) {

    adk_message_service.Subscribe(gvalue,
                                  [](AdkMessage& received_message) {
                                    std::cout << "Received Message:"
                                              << std::endl;
                                    received_message.PrintDebugString();
                                  });

  } else {
    std::list<std::string> message_name_list;
    for (int i = 1; i < argc; i++) {
      message_name_list.push_back(std::string(argv[i]));
    }
    for (auto message_name : message_name_list) {
      auto it = msg_name_to_oneof_id.find(message_name);
      if (it == msg_name_to_oneof_id.end()) {
        std::cerr << "WARNING: Message \"" << message_name << "\" not found."
                  << std::endl;
        continue;
      }
      auto oneof_id = it->second;
      adk_message_service.Subscribe(oneof_id,
                                    [](AdkMessage& received_message) {
                                      std::cout << "Received Message:"
                                                << std::endl;
                                      received_message.PrintDebugString();
                                    });
    }
  }

  bool success;
  bool waiting_for_signals = true;
  while (waiting_for_signals) {
    // Block until a signal arrives
    int signal_number;
    int error = sigwait(&signal_set, &signal_number);

    // Check there was no error
    if (error) {
      std::cout << "WARN: Error " << error
                << " while waiting for process signals" << std::endl;
      success = false;
      break;
    }

    // Check which signal it was
    switch (signal_number) {
      case SIGINT:
        // Exit loop, terminate gracefully
        waiting_for_signals = false;
        break;

      default:
        std::cout << "ERROR: Received unexpected process signal" << std::endl;
        waiting_for_signals = false;
        success = false;
        break;
    }
  }
  std::cout << "Exiting Monitor" << std::endl;
  return 0;
}
