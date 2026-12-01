// Copyright 2026 Samsung Electronics Co., Ltd. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/shell/platform/tizen/channels/platform_channel.h"

#include "flutter/shell/platform/tizen/testing/test_binary_messenger.h"
#include "gtest/gtest.h"

namespace flutter {
namespace testing {

TEST(PlatformChannelTest, MemoryClipboardPreservesEmbeddedAndTrailingNuls) {
  TestBinaryMessenger messenger;
  PlatformChannel channel(&messenger, nullptr);
  auto call = [&messenger](std::string message) {
    std::string response;
    EXPECT_TRUE(messenger.SimulateEngineMessage(
        "flutter/platform", reinterpret_cast<const uint8_t*>(message.data()),
        message.size(), [&response](const uint8_t* data, size_t size) {
          response.assign(reinterpret_cast<const char*>(data), size);
        }));
    rapidjson::Document result;
    result.Parse(response.data(), response.size());
    return result;
  };

  auto set = call(
      R"({"method":"Clipboard.setData","args":{"text":"가\u0000나\u0000"}})");
  ASSERT_TRUE(set.IsArray());
  EXPECT_EQ(set.Size(), 1u);

  auto invalid = call(R"({"method":"Clipboard.setData","args":{"text":3}})");
  ASSERT_TRUE(invalid.IsArray());
  EXPECT_GT(invalid.Size(), 1u);
  auto get = call(R"({"method":"Clipboard.getData","args":"text/plain"})");
  ASSERT_TRUE(get.IsArray());
  ASSERT_EQ(get.Size(), 1u);
  ASSERT_TRUE(get[0].IsObject());
  ASSERT_TRUE(get[0].HasMember("text"));
  const auto& text = get[0]["text"];
  ASSERT_TRUE(text.IsString());
  EXPECT_EQ(std::string(text.GetString(), text.GetStringLength()),
            std::string("가\0나\0", sizeof("가\0나\0") - 1));
}

}  // namespace testing
}  // namespace flutter
