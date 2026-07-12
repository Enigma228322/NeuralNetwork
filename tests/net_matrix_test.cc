#include "net_matrix.h"

#include <gtest/gtest.h>

#include <vector>

namespace {

NetMatrix MakeMatrix(int rows, int cols, const std::vector<double>& values) {
  NetMatrix m = NetMatrix::create_zero(rows, cols);
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      m.set_element(i, j, values[i * cols + j]);
    }
  }
  return m;
}

TEST(NetMatrixTest, CreateZeroHasCorrectShapeAndZeros) {
  NetMatrix m = NetMatrix::create_zero(3, 4);
  EXPECT_EQ(m.num_rows(), 3);
  EXPECT_EQ(m.num_cols(), 4);
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 4; ++j) {
      EXPECT_DOUBLE_EQ(m.element(i, j), 0.0);
    }
  }
}

TEST(NetMatrixTest, SetAndGetElement) {
  NetMatrix m = NetMatrix::create_zero(2, 2);
  m.set_element(0, 0, 1.5);
  m.set_element(0, 1, -2.5);
  m.set_element(1, 0, 3.0);
  m.set_element(1, 1, 4.25);
  EXPECT_DOUBLE_EQ(m.element(0, 0), 1.5);
  EXPECT_DOUBLE_EQ(m.element(0, 1), -2.5);
  EXPECT_DOUBLE_EQ(m.element(1, 0), 3.0);
  EXPECT_DOUBLE_EQ(m.element(1, 1), 4.25);
}

TEST(NetMatrixTest, OuterProductConstructor) {
  const std::vector<double> a = {1.0, 2.0, 3.0};
  const std::vector<double> b = {4.0, 5.0};
  NetMatrix m(a, b);
  EXPECT_EQ(m.num_rows(), 3);
  EXPECT_EQ(m.num_cols(), 2);
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 2; ++j) {
      EXPECT_DOUBLE_EQ(m.element(i, j), a[i] * b[j]);
    }
  }
}

TEST(NetMatrixTest, MatrixPlusMatrix) {
  NetMatrix a = MakeMatrix(2, 2, {1, 2, 3, 4});
  NetMatrix b = MakeMatrix(2, 2, {5, 6, 7, 8});
  NetMatrix c = a + b;
  EXPECT_DOUBLE_EQ(c.element(0, 0), 6);
  EXPECT_DOUBLE_EQ(c.element(0, 1), 8);
  EXPECT_DOUBLE_EQ(c.element(1, 0), 10);
  EXPECT_DOUBLE_EQ(c.element(1, 1), 12);
}

TEST(NetMatrixTest, MatrixMinusMatrix) {
  NetMatrix a = MakeMatrix(2, 2, {5, 6, 7, 8});
  NetMatrix b = MakeMatrix(2, 2, {1, 2, 3, 4});
  NetMatrix c = a - b;
  for (int i = 0; i < 4; ++i) {
    EXPECT_DOUBLE_EQ(c.element(i / 2, i % 2), 4.0);
  }
}

TEST(NetMatrixTest, InPlaceSubtractMatrix) {
  NetMatrix a = MakeMatrix(2, 2, {5, 6, 7, 8});
  NetMatrix b = MakeMatrix(2, 2, {1, 2, 3, 4});
  a -= b;
  for (int i = 0; i < 4; ++i) {
    EXPECT_DOUBLE_EQ(a.element(i / 2, i % 2), 4.0);
  }
}

TEST(NetMatrixTest, InPlaceAddMatrix) {
  NetMatrix a = MakeMatrix(2, 2, {1, 2, 3, 4});
  NetMatrix b = MakeMatrix(2, 2, {10, 20, 30, 40});
  a += b;
  EXPECT_DOUBLE_EQ(a.element(0, 0), 11);
  EXPECT_DOUBLE_EQ(a.element(1, 1), 44);
}

TEST(NetMatrixTest, ScalarMultiply) {
  NetMatrix a = MakeMatrix(2, 2, {1, 2, 3, 4});
  NetMatrix b = a * 2.5;
  EXPECT_DOUBLE_EQ(b.element(0, 0), 2.5);
  EXPECT_DOUBLE_EQ(b.element(0, 1), 5.0);
  EXPECT_DOUBLE_EQ(b.element(1, 0), 7.5);
  EXPECT_DOUBLE_EQ(b.element(1, 1), 10.0);
}

TEST(NetMatrixTest, InPlaceScalarMultiply) {
  NetMatrix a = MakeMatrix(2, 2, {1, 2, 3, 4});
  a *= -1.0;
  EXPECT_DOUBLE_EQ(a.element(0, 0), -1);
  EXPECT_DOUBLE_EQ(a.element(1, 1), -4);
}

TEST(NetMatrixTest, ScalarAddAndSubtract) {
  NetMatrix a = MakeMatrix(2, 2, {1, 2, 3, 4});
  a += 1.0;
  EXPECT_DOUBLE_EQ(a.element(0, 0), 2);
  EXPECT_DOUBLE_EQ(a.element(1, 1), 5);
  a -= 2.0;
  EXPECT_DOUBLE_EQ(a.element(0, 0), 0);
  EXPECT_DOUBLE_EQ(a.element(1, 1), 3);
  NetMatrix b = a - 0.5;
  EXPECT_DOUBLE_EQ(b.element(0, 0), -0.5);
  EXPECT_DOUBLE_EQ(b.element(1, 1), 2.5);
}

TEST(NetMatrixTest, MatrixMultiply) {
  NetMatrix a = MakeMatrix(2, 3, {1, 2, 3, 4, 5, 6});
  NetMatrix b = MakeMatrix(3, 2, {7, 8, 9, 10, 11, 12});
  NetMatrix c = a * b;
  EXPECT_EQ(c.num_rows(), 2);
  EXPECT_EQ(c.num_cols(), 2);
  // [1 2 3] * [7  8 ] = [ 1*7+2*9+3*11, 1*8+2*10+3*12 ]  = [58,  64]
  // [4 5 6]   [9  10]   [ 4*7+5*9+6*11, 4*8+5*10+6*12 ]  = [139, 154]
  //           [11 12]
  EXPECT_DOUBLE_EQ(c.element(0, 0), 58);
  EXPECT_DOUBLE_EQ(c.element(0, 1), 64);
  EXPECT_DOUBLE_EQ(c.element(1, 0), 139);
  EXPECT_DOUBLE_EQ(c.element(1, 1), 154);
}

TEST(NetMatrixTest, MatrixVectorMultiply) {
  NetMatrix a = MakeMatrix(2, 3, {1, 2, 3, 4, 5, 6});
  const std::vector<double> v = {7, 8, 9};
  std::vector<double> r = a * v;
  ASSERT_EQ(r.size(), 2u);
  EXPECT_DOUBLE_EQ(r[0], 1 * 7 + 2 * 8 + 3 * 9);
  EXPECT_DOUBLE_EQ(r[1], 4 * 7 + 5 * 8 + 6 * 9);
}

TEST(NetMatrixTest, Transpose) {
  NetMatrix a = MakeMatrix(2, 3, {1, 2, 3, 4, 5, 6});
  NetMatrix t = a.transpose();
  EXPECT_EQ(t.num_rows(), 3);
  EXPECT_EQ(t.num_cols(), 2);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 3; ++j) {
      EXPECT_DOUBLE_EQ(t.element(j, i), a.element(i, j));
    }
  }
}

TEST(NetMatrixTest, TransposeMultiplyMatchesExplicitTranspose) {
  NetMatrix a = MakeMatrix(2, 3, {1, -2, 3, -4, 5, -6});
  const std::vector<double> v = {0.5, 1.5};
  std::vector<double> expected = a.transpose() * v;
  std::vector<double> actual = a.transpose_multiply(v);
  ASSERT_EQ(actual.size(), expected.size());
  for (std::size_t i = 0; i < expected.size(); ++i) {
    EXPECT_DOUBLE_EQ(actual[i], expected[i]);
  }
}

TEST(NetMatrixTest, SubtractOuterProductMatchesExplicit) {
  NetMatrix a = MakeMatrix(2, 3, {1, 2, 3, 4, 5, 6});
  NetMatrix b = a;
  const std::vector<double> u = {0.5, -1.0};
  const std::vector<double> v = {2.0, 3.0, -1.0};
  a.subtract_outer_product(u, v);
  NetMatrix expected = b - NetMatrix(u, v);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 3; ++j) {
      EXPECT_DOUBLE_EQ(a.element(i, j), expected.element(i, j));
    }
  }
}

}  // namespace
