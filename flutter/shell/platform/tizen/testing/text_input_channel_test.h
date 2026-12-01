// Copyright 2026 Samsung Electronics Co., Ltd. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef EMBEDDER_TESTING_TEXT_INPUT_CHANNEL_TEST_H_
#define EMBEDDER_TESTING_TEXT_INPUT_CHANNEL_TEST_H_

#include "flutter/shell/platform/common/json_method_codec.h"
#include "flutter/shell/platform/tizen/channels/text_input_channel.h"
#include "flutter/shell/platform/tizen/testing/test_binary_messenger.h"
#include "gtest/gtest.h"

namespace flutter {
namespace testing {

class TextInputChannelTest : public ::testing::Test {
 protected:
  void SetUp() override {
    ASSERT_TRUE(Call(R"({"method":"TextInput.setClient","args":[1,{}]})"));
  }

  bool Call(const std::string& json) {
    bool success = false;
    messenger_.SimulateEngineMessage(
        "flutter/textinput", reinterpret_cast<const uint8_t*>(json.data()),
        json.size(), [&](const uint8_t* data, size_t size) {
          rapidjson::Document envelope;
          envelope.Parse(reinterpret_cast<const char*>(data), size);
          success = envelope.IsArray() && envelope.Size() == 1;
        });
    return success;
  }

  TestBinaryMessenger messenger_{[this](const std::string&,
                                        const uint8_t* data,
                                        size_t size,
                                        BinaryReply) {
    update_ = JsonMethodCodec::GetInstance().DecodeMethodCall(data, size);
  }};
  TizenInputMethodContext context_{0};
  TextInputChannel channel_{&messenger_, &context_};
  std::unique_ptr<MethodCall<rapidjson::Document>> update_;
};

}  // namespace testing
}  // namespace flutter

#endif  // EMBEDDER_TESTING_TEXT_INPUT_CHANNEL_TEST_H_
