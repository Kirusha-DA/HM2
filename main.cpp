#include <gtest/gtest.h>

#include "array.hpp"

TEST(ArrayTest, FillEmptyArrayIsValid) {
  // given
  Array<int> actual;
  int new_elements[] = {1, 2, 3, 4, 5};

  // when
  for (const int& el : new_elements) {
    actual.insert(el);
  }

  // then
  ASSERT_EQ(actual.size(), 5);
  EXPECT_EQ(actual[0], 1);
  EXPECT_EQ(actual[1], 2);
  EXPECT_EQ(actual[2], 3);
  EXPECT_EQ(actual[3], 4);
  EXPECT_EQ(actual[4], 5);
}

TEST(ArrayTest, RemoveFromBeginIsValid) {
  // given
  Array<int> actual = Array<int>();
  int new_elements[] = {1, 2, 3, 4, 5};

  for (const int& el : new_elements) {
    actual.insert(el);
  }

  // when
  actual.remove(0);

  // then
  ASSERT_EQ(actual.size(), 4);
  EXPECT_EQ(actual[0], 2);
  EXPECT_EQ(actual[1], 3);
  EXPECT_EQ(actual[2], 4);
  EXPECT_EQ(actual[3], 5);
}

TEST(ArrayTest, RemoveFromEndIsValid) {
  // given
  Array<int> actual = Array<int>();
  int new_elements[] = {1, 2, 3, 4, 5};

  for (const int& el : new_elements) {
    actual.insert(el);
  }

  // when
  actual.remove(actual.size() - 1);

  // then
  ASSERT_EQ(actual.size(), 4);
  EXPECT_EQ(actual[0], 1);
  EXPECT_EQ(actual[1], 2);
  EXPECT_EQ(actual[2], 3);
  EXPECT_EQ(actual[3], 4);
}

TEST(ArrayTest, RemoveFromMiddleIsValid) {
  // given
  Array<int> actual = Array<int>();
  int new_elements[] = {1, 2, 3, 4, 5};

  for (const int& el : new_elements) {
    actual.insert(el);
  }

  // when
  actual.remove((actual.size() - 1) / 2);

  // then
  ASSERT_EQ(actual.size(), 4);
  EXPECT_EQ(actual[0], 1);
  EXPECT_EQ(actual[1], 2);
  EXPECT_EQ(actual[2], 4);
  EXPECT_EQ(actual[3], 5);
}

int main(int argc, char* argv[]) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
