#include <gtest/gtest.h>

#include "array.hpp"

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