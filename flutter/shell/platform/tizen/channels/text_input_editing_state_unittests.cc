// Copyright 2026 Samsung Electronics Co., Ltd. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/shell/platform/tizen/testing/text_input_channel_test.h"

namespace flutter {
namespace testing {

TEST_F(TextInputChannelTest, RestoresComposingAndDirectionalSelectionTogether) {
  ASSERT_TRUE(Call(
      R"({"method":"TextInput.setEditingState","args":{"text":"한😀a","selectionBase":3,"selectionExtent":1,"composingBase":1,"composingExtent":3}})"));
  ASSERT_TRUE(update_);
  EXPECT_EQ(update_->method_name(), "TextInputClient.updateEditingState");
  const auto& state = (*update_->arguments())[1];
  EXPECT_STREQ(state["text"].GetString(), "한😀a");
  EXPECT_EQ(state["selectionBase"].GetInt(), 3);
  EXPECT_EQ(state["selectionExtent"].GetInt(), 1);
  EXPECT_EQ(state["composingBase"].GetInt(), 1);
  EXPECT_EQ(state["composingExtent"].GetInt(), 3);

  ASSERT_FALSE(Call(
      R"({"method":"TextInput.setEditingState","args":{"text":"x","selectionBase":0,"selectionExtent":0,"composingBase":0,"composingExtent":2}})"));
  channel_.OnCommit("가");
  EXPECT_STREQ((*update_->arguments())[1]["text"].GetString(), "한가a");
}

TEST_F(TextInputChannelTest, ClearsAbsentRangesAndPreservesEmbeddedNull) {
  ASSERT_TRUE(Call(
      R"({"method":"TextInput.setEditingState","args":{"text":"A\u0000B","selectionBase":-1,"selectionExtent":-1}})"));
  ASSERT_TRUE(update_);
  const auto& state = (*update_->arguments())[1];
  EXPECT_EQ(
      std::string(state["text"].GetString(), state["text"].GetStringLength()),
      std::string("A\0B", 3));
  EXPECT_EQ(state["selectionExtent"].GetInt(), 0);
  EXPECT_EQ(state["composingExtent"].GetInt(), -1);
  EXPECT_FALSE(Call(
      R"({"method":"TextInput.setEditingState","args":{"text":"x","selectionBase":-1,"selectionExtent":0}})"));
}

}  // namespace testing
}  // namespace flutter
