#include <gtest/gtest.h>

#include "dynamic_array.h"

#include <cstdint>
#include <vector>

namespace {

struct MoveCounter {
  int value;
  static int copies;
  static int moves;

  MoveCounter() : value(0) {}
  explicit MoveCounter(int v) : value(v) {}
  MoveCounter(const MoveCounter& other) : value(other.value) { ++copies; }
  MoveCounter(MoveCounter&& other) noexcept : value(other.value) { ++moves; }
  MoveCounter& operator=(const MoveCounter& other) {
    value = other.value;
    ++copies;
    return *this;
  }
  MoveCounter& operator=(MoveCounter&& other) noexcept {
    value = other.value;
    ++moves;
    return *this;
  }
  bool operator==(const MoveCounter& other) const { return value == other.value; }
  bool operator!=(const MoveCounter& other) const { return value != other.value; }
};

int MoveCounter::copies = 0;
int MoveCounter::moves = 0;

void ResetCounters() {
  MoveCounter::copies = 0;
  MoveCounter::moves = 0;
}

TEST(ArrayTest, DefaultConstructorSizeIsZero) {
  Array<int> a;
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, ParameterizedConstructorSizeIsZero) {
  Array<int> a(16);
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, InsertPushBackIncreasesSize) {
  Array<int> a;
  EXPECT_EQ(0, a.insert(10));
  EXPECT_EQ(1, a.size());
  EXPECT_EQ(1, a.insert(20));
  EXPECT_EQ(2, a.size());
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(20, a[1]);
}

TEST(ArrayTest, InsertAtIndexShiftsRight) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  a.insert(30);
  EXPECT_EQ(1, a.insert(1, 15));
  EXPECT_EQ(4, a.size());
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(15, a[1]);
  EXPECT_EQ(20, a[2]);
  EXPECT_EQ(30, a[3]);
}

TEST(ArrayTest, InsertAtBeginningShiftsRight) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  EXPECT_EQ(0, a.insert(0, 5));
  EXPECT_EQ(3, a.size());
  EXPECT_EQ(5, a[0]);
  EXPECT_EQ(10, a[1]);
  EXPECT_EQ(20, a[2]);
}

TEST(ArrayTest, InsertAtEndIndexEqualsSize) {
  Array<int> a;
  a.insert(10);
  EXPECT_EQ(1, a.insert(1, 20));
  EXPECT_EQ(20, a[1]);
}

TEST(ArrayTest, IndexOperatorReadWrite) {
  Array<int> a;
  a.insert(1);
  a.insert(2);
  a.insert(3);
  a[1] = 99;
  EXPECT_EQ(99, a[1]);
  const Array<int>& ca = a;
  EXPECT_EQ(1, ca[0]);
  EXPECT_EQ(99, ca[1]);
  EXPECT_EQ(3, ca[2]);
}

TEST(ArrayTest, RemoveShiftsLeft) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  a.insert(30);
  a.insert(40);
  a.remove(1);
  EXPECT_EQ(3, a.size());
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(30, a[1]);
  EXPECT_EQ(40, a[2]);
}

TEST(ArrayTest, RemoveLastElement) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  a.remove(1);
  EXPECT_EQ(1, a.size());
  EXPECT_EQ(10, a[0]);
}

TEST(ArrayTest, RemoveFirstElement) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  a.insert(30);
  a.remove(0);
  EXPECT_EQ(2, a.size());
  EXPECT_EQ(20, a[0]);
  EXPECT_EQ(30, a[1]);
}

TEST(ArrayTest, IteratorForwardTraversal) {
  Array<int> a;
  for (int i = 1; i <= 5; ++i) {
    a.insert(i);
  }
  std::vector<int> values;
  for (auto it = a.iterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<int>{1, 2, 3, 4, 5}), values);
}

TEST(ArrayTest, IteratorReverseTraversal) {
  Array<int> a;
  for (int i = 1; i <= 5; ++i) {
    a.insert(i);
  }
  std::vector<int> values;
  for (auto it = a.reverseIterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<int>{5, 4, 3, 2, 1}), values);
}

TEST(ArrayTest, IteratorSetModifiesElement) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  auto it = a.iterator();
  it.next();
  it.set(99);
  EXPECT_EQ(99, a[1]);
}

TEST(ArrayTest, RangeForLoop) {
  Array<int> a;
  for (int i = 1; i <= 4; ++i) {
    a.insert(i);
  }
  int sum = 0;
  for (int v : a) {
    sum += v;
  }
  EXPECT_EQ(10, sum);
}

TEST(ArrayTest, RangeForLoopModifiesElements) {
  Array<int> a;
  a.insert(1);
  a.insert(2);
  a.insert(3);
  for (int& v : a) {
    v *= 2;
  }
  EXPECT_EQ(2, a[0]);
  EXPECT_EQ(4, a[1]);
  EXPECT_EQ(6, a[2]);
}

TEST(ArrayTest, CopyConstructorIndependent) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  Array<int> b(a);
  EXPECT_EQ(2, b.size());
  EXPECT_EQ(10, b[0]);
  EXPECT_EQ(20, b[1]);
  b[0] = 99;
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(99, b[0]);
}

TEST(ArrayTest, CopyAssignmentIndependent) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  Array<int> b;
  b = a;
  EXPECT_EQ(2, b.size());
  b[1] = 99;
  EXPECT_EQ(20, a[1]);
  EXPECT_EQ(99, b[1]);
}

TEST(ArrayTest, CopyAssignmentSelfAssignment) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  a = a;
  EXPECT_EQ(2, a.size());
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(20, a[1]);
}

TEST(ArrayTest, MoveConstructorTransfersOwnership) {
  Array<int> a;
  a.insert(10);
  a.insert(20);
  Array<int> b(std::move(a));
  EXPECT_EQ(2, b.size());
  EXPECT_EQ(10, b[0]);
  EXPECT_EQ(20, b[1]);
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, MoveAssignmentTransfersOwnership) {
  Array<int> a;
  a.insert(10);
  Array<int> b;
  b.insert(99);
  b = std::move(a);
  EXPECT_EQ(1, b.size());
  EXPECT_EQ(10, b[0]);
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, GrowthIncreasesCapacity) {
  Array<int> a;
  for (int i = 0; i < 100; ++i) {
    a.insert(i);
  }
  EXPECT_EQ(100, a.size());
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(i, a[i]);
  }
}

TEST(ArrayTest, InsertUsesMoveSemantics) {
  ResetCounters();
  {
    Array<MoveCounter> a;
    for (int i = 0; i < 20; ++i) {
      a.insert(MoveCounter(i));
    }
    EXPECT_GT(MoveCounter::moves, 0);
  }
}

TEST(ArrayTest, EmptyIteratorHasNextFalse) {
  Array<int> a;
  EXPECT_FALSE(a.iterator().hasNext());
  EXPECT_FALSE(a.reverseIterator().hasNext());
}

TEST(ArrayTest, SingleElementForwardAndReverse) {
  Array<int> a;
  a.insert(42);

  auto it = a.iterator();
  EXPECT_TRUE(it.hasNext());
  EXPECT_EQ(42, it.get());
  it.next();
  EXPECT_FALSE(it.hasNext());

  auto rit = a.reverseIterator();
  EXPECT_TRUE(rit.hasNext());
  EXPECT_EQ(42, rit.get());
  rit.next();
  EXPECT_FALSE(rit.hasNext());
}

TEST(ArrayTest, ConstIteratorTraversal) {
  Array<int> a;
  a.insert(1);
  a.insert(2);
  a.insert(3);
  const Array<int>& ca = a;
  std::vector<int> values;
  for (auto it = ca.iterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<int>{1, 2, 3}), values);
}

TEST(ArrayTest, ConstReverseIteratorTraversal) {
  Array<int> a;
  a.insert(1);
  a.insert(2);
  const Array<int>& ca = a;
  std::vector<int> values;
  for (auto it = ca.reverseIterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<int>{2, 1}), values);
}

TEST(ArrayTest, CbeginCend) {
  Array<int> a;
  a.insert(1);
  a.insert(2);
  std::vector<int> values;
  for (auto it = a.cbegin(); it != a.cend(); ++it) {
    values.push_back(*it);
  }
  EXPECT_EQ((std::vector<int>{1, 2}), values);
}

}  // namespace

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
