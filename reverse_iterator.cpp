#include <gtest/gtest.h>

#include "array.hpp"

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
