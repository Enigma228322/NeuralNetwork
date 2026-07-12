#include "layer.h"

#include <gtest/gtest.h>

#include <vector>

namespace {

TEST(LayerTest, SizeCtor) {
  Layer l(5);
  EXPECT_EQ(l.size_, 5);
}

TEST(LayerTest, ValuesCtor) {
  Layer l(3, {1.0, 2.0, 3.0});
  EXPECT_EQ(l.size_, 3);
  EXPECT_DOUBLE_EQ(l.values_[0], 1.0);
  EXPECT_DOUBLE_EQ(l.values_[1], 2.0);
  EXPECT_DOUBLE_EQ(l.values_[2], 3.0);
}

TEST(LayerTest, LayerMinusLayer) {
  Layer a(3, {5.0, 7.0, 9.0});
  Layer b(3, {1.0, 2.0, 3.0});
  Layer c = a - b;
  EXPECT_EQ(c.size_, 3);
  EXPECT_DOUBLE_EQ(c.values_[0], 4.0);
  EXPECT_DOUBLE_EQ(c.values_[1], 5.0);
  EXPECT_DOUBLE_EQ(c.values_[2], 6.0);
}

TEST(LayerTest, LayerMinusScalar) {
  Layer a(3, {5.0, 7.0, 9.0});
  Layer c = a - 1.0;
  EXPECT_DOUBLE_EQ(c.values_[0], 4.0);
  EXPECT_DOUBLE_EQ(c.values_[1], 6.0);
  EXPECT_DOUBLE_EQ(c.values_[2], 8.0);
}

TEST(LayerTest, DotProduct) {
  Layer a(3, {1.0, 2.0, 3.0});
  Layer b(3, {4.0, 5.0, 6.0});
  const double dot = a * b;
  EXPECT_DOUBLE_EQ(dot, 32.0);
}

TEST(LayerTest, ScalarMultiply) {
  Layer a(3, {1.0, 2.0, 3.0});
  Layer c = a * 2.5;
  EXPECT_DOUBLE_EQ(c.values_[0], 2.5);
  EXPECT_DOUBLE_EQ(c.values_[1], 5.0);
  EXPECT_DOUBLE_EQ(c.values_[2], 7.5);
}

TEST(LayerTest, Sum) {
  Layer a(4, {1.0, 2.5, -1.5, 3.0});
  EXPECT_DOUBLE_EQ(a.sum(), 5.0);
}

}  // namespace
