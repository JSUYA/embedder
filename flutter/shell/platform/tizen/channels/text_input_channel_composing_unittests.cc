// Copyright 2026 Samsung Electronics Co., Ltd. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/shell/platform/common/json_method_codec.h"
#include "flutter/shell/platform/tizen/channels/text_input_channel.h"
#include "flutter/shell/platform/tizen/testing/test_binary_messenger.h"
#include "gtest/gtest.h"

namespace flutter {
namespace testing {

TEST(TextInputChannel, EndingEmojiCompositionPreservesPrecedingText) {
  std::unique_ptr<MethodCall<rapidjson::Document>> update;
  TestBinaryMessenger messenger([&](const std::string&, const uint8_t* message,
                                    size_t size, BinaryReply) {
    update = JsonMethodCodec::GetInstance().DecodeMethodCall(message, size);
  });
  TizenInputMethodContext context(0);
  TextInputChannel channel(&messenger, &context);
  constexpr char kSetClient[] =
      R"({"method":"TextInput.setClient","args":[1,{}]})";
  ASSERT_TRUE(messenger.SimulateEngineMessage(
      "flutter/textinput", reinterpret_cast<const uint8_t*>(kSetClient),
      sizeof(kSetClient) - 1, [](const uint8_t*, size_t) {}));

  auto expect_editing_state = [&](const char* text, int caret) {
    ASSERT_NE(update, nullptr);
    ASSERT_EQ(update->method_name(), "TextInputClient.updateEditingState");
    const auto& state = (*update->arguments())[1];
    EXPECT_STREQ(state["text"].GetString(), text);
    EXPECT_EQ(state["selectionBase"].GetInt(), caret);
    EXPECT_EQ(state["selectionExtent"].GetInt(), caret);
    EXPECT_EQ(state["composingBase"].GetInt(), -1);
    EXPECT_EQ(state["composingExtent"].GetInt(), -1);
    update.reset();
  };

  channel.OnCommit("🍎");
  channel.OnComposeBegin();
  channel.OnComposeChange("😀", 1);
  channel.OnComposeEnd();
  expect_editing_state("🍎", 2);

  channel.OnCommit("😀");
  expect_editing_state("🍎😀", 4);
}

}  // namespace testing
}  // namespace flutter
