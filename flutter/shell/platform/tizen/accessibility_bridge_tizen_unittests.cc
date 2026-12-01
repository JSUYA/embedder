// Copyright 2026 Samsung Electronics Co., Ltd. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/shell/platform/tizen/accessibility_bridge_tizen.h"

#include <atk/atk.h>

#include "flutter/shell/platform/tizen/flutter_platform_node_delegate_tizen.h"
#include "gtest/gtest.h"

namespace flutter {
namespace testing {

class AccessibilityBridgeTizenTest : public ::testing::Test {
 protected:
  void SetUp() override {
    FlutterPlatformAppDelegateTizen::GetInstance().SetAccessibilityStatus(true);
  }

  void TearDown() override {
    FlutterPlatformAppDelegateTizen::GetInstance().SetAccessibilityStatus(false);
  }
};

TEST_F(AccessibilityBridgeTizenTest, ExposesHeadingRoleAndTextToAtk) {
  auto bridge = std::make_shared<AccessibilityBridgeTizen>(nullptr);
  FlutterSemanticsFlags flags = {};
  flags.is_header = true;
  FlutterSemanticsNode2 node = {};
  node.struct_size = sizeof(node);
  node.flags2 = &flags;
  node.label = "오늘의 뉴스";
  bridge->AddFlutterSemanticsNodeUpdate(node);
  bridge->CommitUpdates();

  auto delegate = bridge->GetFlutterPlatformNodeDelegateFromID(0).lock();
  ASSERT_TRUE(delegate);
  FlutterPlatformAppDelegateTizen::GetInstance().GetWindow().lock()->SetRootNode(
      delegate);
  auto* accessible = delegate->GetNativeViewAccessible();
  ASSERT_TRUE(ATK_IS_TEXT(accessible));
  EXPECT_EQ(atk_object_get_role(accessible), ATK_ROLE_HEADING);
  EXPECT_STREQ(atk_object_get_name(accessible), node.label);
  gchar* text = atk_text_get_text(ATK_TEXT(accessible), 0, -1);
  EXPECT_STREQ(text, node.label);
  g_free(text);

  flags.is_header = false;
  bridge->AddFlutterSemanticsNodeUpdate(node);
  bridge->CommitUpdates();
  EXPECT_NE(atk_object_get_role(delegate->GetNativeViewAccessible()),
            ATK_ROLE_HEADING);
}

}  // namespace testing
}  // namespace flutter
