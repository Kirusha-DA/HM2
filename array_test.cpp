#include "array.hpp"

#include <gtest/gtest.h>

#include <string>
TEST(ArrayTest, CopyConstructorIsValid) {
  // given
  Array<int> arr1;
  arr1.insert(67);

  // when
  auto arr2 = arr1;
  arr2[0] = 123;

  // then
  EXPECT_EQ(arr1[0], 67);
}

TEST(ArrayTest, AssignmentOperatorIsValid) {
  // given
  Array<int> arr1;
  arr1.insert(67);

  Array<int> arr2;

  // when
  arr2 = arr1;
  arr2[0] = 123;

  // then
  EXPECT_EQ(arr1[0], 67);
}

TEST(ArrayTest, MoveConstorIsValid) {
  // given
  Array<int> arr1;
  arr1.insert(67);

  // when
  auto arr2 = std::move(arr1);

  // then
  EXPECT_EQ(arr1.size(), 0);
}

TEST(ArrayTest, MoveAssignmentIsValid) {
  // given
  Array<int> arr1;
  arr1.insert(67);

  Array<int> arr2;
  arr2.insert(123);

  // when
  arr2 = std::move(arr1);

  // then
  EXPECT_EQ(arr1.size(), 0);
}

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
  Array<int> actual;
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
  Array<int> actual;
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
  Array<int> actual;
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

TEST(ArrayTest, RemoveFromMiddleIsValidForString) {
  // given
  Array<std::string> actual;
  std::string new_elements[] = {"1", "2", "3"};

  for (const std::string& el : new_elements) {
    actual.insert(el);
  }

  // when
  actual.remove((actual.size() - 1) / 2);

  // then
  ASSERT_EQ(actual.size(), 2);
  EXPECT_EQ(actual[0], "1");
  EXPECT_EQ(actual[1], "3");
}
