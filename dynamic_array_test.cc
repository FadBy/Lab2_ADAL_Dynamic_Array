#include <gtest/gtest.h>

#include "dynamic_array.h"

#include <string>
#include <vector>

namespace {

TEST(ArrayTest, DefaultConstructorSizeIsZero) {
  Array<std::string> a;
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, ParameterizedConstructorSizeIsZero) {
  Array<std::string> a(16);
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, InsertPushBackIncreasesSize) {
  Array<std::string> a;
  EXPECT_EQ(0, a.insert("ten"));
  EXPECT_EQ(1, a.size());
  EXPECT_EQ(1, a.insert("twenty"));
  EXPECT_EQ(2, a.size());
  EXPECT_EQ("ten", a[0]);
  EXPECT_EQ("twenty", a[1]);
}

TEST(ArrayTest, InsertAtIndexShiftsRight) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  a.insert("thirty");
  EXPECT_EQ(1, a.insert(1, "fifteen"));
  EXPECT_EQ(4, a.size());
  EXPECT_EQ("ten", a[0]);
  EXPECT_EQ("fifteen", a[1]);
  EXPECT_EQ("twenty", a[2]);
  EXPECT_EQ("thirty", a[3]);
}

TEST(ArrayTest, InsertAtBeginningShiftsRight) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  EXPECT_EQ(0, a.insert(0, "five"));
  EXPECT_EQ(3, a.size());
  EXPECT_EQ("five", a[0]);
  EXPECT_EQ("ten", a[1]);
  EXPECT_EQ("twenty", a[2]);
}

TEST(ArrayTest, InsertAtEndIndexEqualsSize) {
  Array<std::string> a;
  a.insert("ten");
  EXPECT_EQ(1, a.insert(1, "twenty"));
  EXPECT_EQ("ten", a[0]);
  EXPECT_EQ("twenty", a[1]);
}

TEST(ArrayTest, IndexOperatorReadWrite) {
  Array<std::string> a;
  a.insert("one");
  a.insert("two");
  a.insert("three");
  a[1] = "ninety-nine";
  EXPECT_EQ("ninety-nine", a[1]);
  const Array<std::string>& ca = a;
  EXPECT_EQ("one", ca[0]);
  EXPECT_EQ("ninety-nine", ca[1]);
  EXPECT_EQ("three", ca[2]);
}

TEST(ArrayTest, RemoveShiftsLeft) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  a.insert("thirty");
  a.insert("forty");
  a.remove(1);
  EXPECT_EQ(3, a.size());
  EXPECT_EQ("ten", a[0]);
  EXPECT_EQ("thirty", a[1]);
  EXPECT_EQ("forty", a[2]);
}

TEST(ArrayTest, RemoveLastElement) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  a.remove(1);
  EXPECT_EQ(1, a.size());
  EXPECT_EQ("ten", a[0]);
}

TEST(ArrayTest, RemoveFirstElement) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  a.insert("thirty");
  a.remove(0);
  EXPECT_EQ(2, a.size());
  EXPECT_EQ("twenty", a[0]);
  EXPECT_EQ("thirty", a[1]);
}

TEST(ArrayTest, IteratorForwardTraversal) {
  Array<std::string> a;
  for (int i = 1; i <= 5; ++i) {
    a.insert(std::to_string(i));
  }
  std::vector<std::string> values;
  for (auto it = a.iterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<std::string>{"1", "2", "3", "4", "5"}), values);
}

TEST(ArrayTest, IteratorReverseTraversal) {
  Array<std::string> a;
  for (int i = 1; i <= 5; ++i) {
    a.insert(std::to_string(i));
  }
  std::vector<std::string> values;
  for (auto it = a.reverseIterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<std::string>{"5", "4", "3", "2", "1"}), values);
}

TEST(ArrayTest, IteratorSetModifiesElement) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  auto it = a.iterator();
  it.next();
  it.set("ninety-nine");
  EXPECT_EQ("ninety-nine", a[1]);
}

TEST(ArrayTest, RangeForLoop) {
  Array<std::string> a;
  for (int i = 1; i <= 4; ++i) {
    a.insert(std::to_string(i));
  }
  std::string concatenated;
  for (const std::string& v : a) {
    concatenated += v;
  }
  EXPECT_EQ("1234", concatenated);
}

TEST(ArrayTest, RangeForLoopModifiesElements) {
  Array<std::string> a;
  a.insert("1");
  a.insert("2");
  a.insert("3");
  for (std::string& v : a) {
    v += v;
  }
  EXPECT_EQ("11", a[0]);
  EXPECT_EQ("22", a[1]);
  EXPECT_EQ("33", a[2]);
}

TEST(ArrayTest, CopyConstructorIndependent) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  Array<std::string> b(a);
  EXPECT_EQ(2, b.size());
  EXPECT_EQ("ten", b[0]);
  EXPECT_EQ("twenty", b[1]);
  b[0] = "ninety-nine";
  EXPECT_EQ("ten", a[0]);
  EXPECT_EQ("ninety-nine", b[0]);
}

TEST(ArrayTest, CopyAssignmentIndependent) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  Array<std::string> b;
  b = a;
  EXPECT_EQ(2, b.size());
  b[1] = "ninety-nine";
  EXPECT_EQ("twenty", a[1]);
  EXPECT_EQ("ninety-nine", b[1]);
}

TEST(ArrayTest, CopyAssignmentSelfAssignment) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  a = a;
  EXPECT_EQ(2, a.size());
  EXPECT_EQ("ten", a[0]);
  EXPECT_EQ("twenty", a[1]);
}

TEST(ArrayTest, MoveConstructorTransfersOwnership) {
  Array<std::string> a;
  a.insert("ten");
  a.insert("twenty");
  Array<std::string> b(std::move(a));
  EXPECT_EQ(2, b.size());
  EXPECT_EQ("ten", b[0]);
  EXPECT_EQ("twenty", b[1]);
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, MoveAssignmentTransfersOwnership) {
  Array<std::string> a;
  a.insert("ten");
  Array<std::string> b;
  b.insert("ninety-nine");
  b = std::move(a);
  EXPECT_EQ(1, b.size());
  EXPECT_EQ("ten", b[0]);
  EXPECT_EQ(0, a.size());
}

TEST(ArrayTest, GrowthIncreasesCapacity) {
  Array<std::string> a;
  for (int i = 0; i < 100; ++i) {
    a.insert(std::to_string(i));
  }
  EXPECT_EQ(100, a.size());
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(std::to_string(i), a[i]);
  }
}

TEST(ArrayTest, ReallocationPreservesElements) {
  Array<std::string> a;
  for (int i = 0; i < 50; ++i) {
    a.insert(std::to_string(i * 2));
  }
  EXPECT_EQ(50, a.size());
  for (int i = 0; i < 50; ++i) {
    EXPECT_EQ(std::to_string(i * 2), a[i]);
  }
}

TEST(ArrayTest, ReallocationChangesAddress) {
  Array<std::string> a;
  a.insert("one");
  const std::string* first_addr = &a[0];
  bool reallocated = false;
  for (int i = 2; i <= 100; ++i) {
    a.insert(std::to_string(i));
    if (&a[0] != first_addr) {
      reallocated = true;
      break;
    }
  }
  EXPECT_TRUE(reallocated);
}

TEST(ArrayTest, EmptyIteratorHasNextFalse) {
  Array<std::string> a;
  EXPECT_FALSE(a.iterator().hasNext());
  EXPECT_FALSE(a.reverseIterator().hasNext());
}

TEST(ArrayTest, SingleElementForwardAndReverse) {
  Array<std::string> a;
  a.insert("forty-two");

  auto it = a.iterator();
  EXPECT_TRUE(it.hasNext());
  EXPECT_EQ("forty-two", it.get());
  it.next();
  EXPECT_FALSE(it.hasNext());

  auto rit = a.reverseIterator();
  EXPECT_TRUE(rit.hasNext());
  EXPECT_EQ("forty-two", rit.get());
  rit.next();
  EXPECT_FALSE(rit.hasNext());
}

TEST(ArrayTest, ConstIteratorTraversal) {
  Array<std::string> a;
  a.insert("one");
  a.insert("two");
  a.insert("three");
  const Array<std::string>& ca = a;
  std::vector<std::string> values;
  for (auto it = ca.iterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<std::string>{"one", "two", "three"}), values);
}

TEST(ArrayTest, ConstReverseIteratorTraversal) {
  Array<std::string> a;
  a.insert("one");
  a.insert("two");
  const Array<std::string>& ca = a;
  std::vector<std::string> values;
  for (auto it = ca.reverseIterator(); it.hasNext(); it.next()) {
    values.push_back(it.get());
  }
  EXPECT_EQ((std::vector<std::string>{"two", "one"}), values);
}

TEST(ArrayTest, CbeginCend) {
  Array<std::string> a;
  a.insert("one");
  a.insert("two");
  std::vector<std::string> values;
  for (auto it = a.cbegin(); it != a.cend(); ++it) {
    values.push_back(*it);
  }
  EXPECT_EQ((std::vector<std::string>{"one", "two"}), values);
}

}  // namespace

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
