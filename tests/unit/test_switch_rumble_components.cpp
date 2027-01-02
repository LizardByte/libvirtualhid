// SPDX-License-Identifier: MIT
// Upstream regression tests for the per-actuator Switch Pro rumble API.
// These run in the upstream test_libvirtualhid binary when the patch is
// applied; they are not part of the unpatched upstream tree.
#include <libvirtualhid/report.hpp>

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include <gmock/gmock.h>

namespace {
std::vector<std::uint8_t> hex(std::string_view v) {
  std::vector<std::uint8_t> out;
  for (std::size_t i = 0; i < v.size(); i += 2)
    out.push_back(static_cast<std::uint8_t>(std::stoul(std::string(v.substr(i, 2)), nullptr, 16)));
  return out;
}
std::vector<std::uint8_t> report10(const std::vector<std::uint8_t> &rumble8) {
  std::vector<std::uint8_t> r{0x10, 0x00};
  r.insert(r.end(), rumble8.begin(), rumble8.end());
  return r;
}
std::vector<std::uint8_t> frame_from_indices(std::size_t low_idx, std::size_t high_idx) {
  std::vector<std::uint8_t> f;
  f.push_back(0x00);
  f.push_back(static_cast<std::uint8_t>((high_idx * 2U) & 0xFFU));
  f.push_back((low_idx % 2U) != 0U ? 0x80 : 0x00);
  f.push_back(static_cast<std::uint8_t>(0x40U + low_idx / 2U));
  return f;
}
std::vector<std::uint8_t> report_from_frame_indices(std::size_t ll, std::size_t lh,
                                                    std::size_t rl, std::size_t rh) {
  auto r = report10({});
  const auto left = frame_from_indices(ll, lh);
  const auto right = frame_from_indices(rl, rh);
  r.insert(r.end(), left.begin(), left.end());
  r.insert(r.end(), right.begin(), right.end());
  return r;
}
}  // namespace

TEST(SwitchRumbleComponentsTest, DecodesPerSideAndBoundaries) {
  // left full / right zero, left zero / right full, and stop.
  const auto left_only = lvh::reports::decode_switch_rumble_components(
      report10(hex("00c9407200014040")));
  ASSERT_TRUE(left_only.has_value());
  EXPECT_EQ(left_only->left_low, 65535);
  EXPECT_EQ(left_only->left_high, 65535);
  EXPECT_EQ(left_only->right_low, 0);
  EXPECT_EQ(left_only->right_high, 0);

  const auto right_only = lvh::reports::decode_switch_rumble_components(
      report10(hex("0001404000c94072")));
  ASSERT_TRUE(right_only.has_value());
  EXPECT_EQ(right_only->left_low, 0);
  EXPECT_EQ(right_only->left_high, 0);
  EXPECT_EQ(right_only->right_low, 65535);
  EXPECT_EQ(right_only->right_high, 65535);

  const auto both = lvh::reports::decode_switch_rumble_components(
      report10(hex("00c9407200c94072")));
  ASSERT_TRUE(both.has_value());
  EXPECT_EQ(both->left_low, 65535);
  EXPECT_EQ(both->right_low, 65535);

  const auto stop = lvh::reports::decode_switch_rumble_components(
      report_from_frame_indices(0, 0, 0, 0));
  ASSERT_TRUE(stop.has_value());
  EXPECT_EQ(stop->left_low, 0);
  EXPECT_EQ(stop->left_high, 0);
  EXPECT_EQ(stop->right_low, 0);
  EXPECT_EQ(stop->right_high, 0);
}

TEST(SwitchRumbleComponentsTest, AcceptsId01WithSameComponents) {
  auto r = report10(hex("00c9407200014040"));
  r[0] = 0x01;
  const auto c = lvh::reports::decode_switch_rumble_components(r);
  ASSERT_TRUE(c.has_value());
  EXPECT_EQ(c->left_low, 65535);
  EXPECT_EQ(c->left_high, 65535);
  EXPECT_EQ(c->right_low, 0);
  EXPECT_EQ(c->right_high, 0);
}

TEST(SwitchRumbleComponentsTest, RejectsInvalidReports) {
  const auto base = report10(hex("00c9407200014040"));
  auto bad_id = base; bad_id[0] = 0x00;
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components(bad_id).has_value());
  auto unknown_id = base; unknown_id[0] = 0x02;
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components(unknown_id).has_value());
  auto short_report = base; short_report.pop_back();
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components(short_report).has_value());
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components({}).has_value());
  auto high_oob = base; high_oob[3] = 0xFE;
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components(high_oob).has_value());
  auto low_low = base; low_low[5] = 0x3F;
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components(low_low).has_value());
  auto low_high = base; low_high[5] = 0x73;
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components(low_high).has_value());
  auto index_oob = base; index_oob[4] = 0xC0;
  EXPECT_FALSE(lvh::reports::decode_switch_rumble_components(index_oob).has_value());
}

TEST(SwitchRumbleComponentsTest, LegacyConvertQuantizedValues) {
  // Actual quantized value from the upstream/P12 data (40809).
  const lvh::reports::SwitchRumbleComponents c{40809, 0, 0, 40809};
  const auto m = lvh::reports::legacy_convert(c);
  EXPECT_EQ(m.left, 40809);
  EXPECT_EQ(m.right, 40809);

  // Separate direct converter case for 40000 (the raw frame grid has no exact
  // 40000 index; this is a direct converter test, not a decode claim).
  const lvh::reports::SwitchRumbleComponents c40000{40000, 0, 0, 40000};
  const auto m40000 = lvh::reports::legacy_convert(c40000);
  EXPECT_EQ(m40000.left, 40000);
  EXPECT_EQ(m40000.right, 40000);

  const lvh::reports::SwitchRumbleComponents stop{0, 0, 0, 0};
  const auto mstop = lvh::reports::legacy_convert(stop);
  EXPECT_EQ(mstop.left, 0);
  EXPECT_EQ(mstop.right, 0);
}
