// Copyright 2026 Samsung Electronics Co., Ltd. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/shell/platform/tizen/testing/text_input_channel_test.h"

namespace flutter {
namespace testing {

TEST_F(TextInputChannelTest, ReportsImeCaretInUtf16CodeUnits) {
  channel_.OnCommit("A");
  channel_.OnComposeBegin();
  for (auto [cursor, expected] :
       {std::pair{0, 1}, {1, 3}, {2, 4}, {3, 5}, {-1, 5}, {99, 5}}) {
    channel_.OnComposeChange("😀가나", cursor);
    ASSERT_TRUE(update_);
    const auto& state = (*update_->arguments())[1];
    EXPECT_STREQ(state["text"].GetString(), "A😀가나");
    EXPECT_EQ(state["selectionBase"].GetInt(), expected);
    EXPECT_EQ(state["selectionExtent"].GetInt(), expected);
    EXPECT_EQ(state["composingBase"].GetInt(), 1);
    EXPECT_EQ(state["composingExtent"].GetInt(), 5);
  }
}

}  // namespace testing
}  // namespace flutter
