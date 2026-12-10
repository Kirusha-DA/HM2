#include <gtest/gtest.h>

#include "array.hpp"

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

TEST(IteratorTest, EmptyIteratorDoestNotHaveNextElement) {
  // given
  Array<int> arr;
  auto iter = arr.iterator();

  // when
  bool actual = iter.hasNext();

  // then
  EXPECT_FALSE(actual);
}

TEST(IteratorTest, OneElementIteratorHasNextElement) {
  // given
  Array<int> arr;
  arr.insert(1);
  auto iter = arr.iterator();

  // when
  bool actual = iter.hasNext();

  // then
  EXPECT_TRUE(actual);
}

TEST(IteratorTest, IteratorFetchesOneElement) {
  // given
  Array<int> arr;
  arr.insert(67);

  // when
  auto it = arr.iterator();
  int actual = it.get();

  // then
  EXPECT_EQ(actual, 67);
}

TEST(IteratorTest, IteratorGetsNextElement) {
  // given
  Array<int> arr;
  arr.insert(67);
  arr.insert(68);

  // when
  auto it = arr.iterator();
  it.next();
  int actual = it.get();

  // then
  EXPECT_EQ(actual, 68);
}

TEST(IteratorTest, IteratorSetsElement) {
  // given
  Array<int> arr;
  arr.insert(67);

  // when
  auto it = arr.iterator();
  it.set(123);

  int actual = it.get();

  // then
  EXPECT_EQ(actual, 123);
}

// reverse iterator tests

TEST(ReverseIteratorTest, EmptyIteratorDoestNotHaveNextElement) {
  // given
  Array<int> arr;
  auto iter = arr.reverseIterator();

  // when
  bool actual = iter.hasNext();

  // then
  EXPECT_FALSE(actual);
}

TEST(ReverseIteratorTest, OneElementIteratorHasNextElement) {
  // given
  Array<int> arr;
  arr.insert(1);
  auto iter = arr.reverseIterator();

  // when
  bool actual = iter.hasNext();

  // then
  EXPECT_TRUE(actual);
}

TEST(ReverseIteratorTest, IteratorFetchesOneElement) {
  // given
  Array<int> arr;
  arr.insert(67);

  // when
  auto it = arr.reverseIterator();
  int actual = it.get();

  // then
  EXPECT_EQ(actual, 67);
}

TEST(ReverseIteratorTest, IteratorGetsNextElement) {
  // given
  Array<int> arr;
  arr.insert(67);
  arr.insert(68);

  // when
  auto it = arr.reverseIterator();
  it.next();
  int actual = it.get();

  // then
  EXPECT_EQ(actual, 67);
}

TEST(ReverseIteratorTest, IteratorSetsElement) {
  // given
  Array<int> arr;
  arr.insert(67);

  // when
  auto it = arr.reverseIterator();
  it.set(123);

  int actual = it.get();

  // then
  EXPECT_EQ(actual, 123);
}

int main(int argc, char* argv[]) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
