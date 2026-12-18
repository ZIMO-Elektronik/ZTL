#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <array>
#include <ranges>
#include <ztl/inplace_vector.hpp>

TEST(inplace_vector, ctor) {
  ztl::inplace_vector<int, 1uz> default_ctor;
  EXPECT_EQ(size(default_ctor), 0uz);

  ztl::inplace_vector<int, 5uz> count_ctor(3uz);
  EXPECT_EQ(size(count_ctor), 3uz);
  EXPECT_EQ(count_ctor.front(), 0);

  ztl::inplace_vector<int, 5uz> fill_ctor(3uz, 42);
  EXPECT_EQ(fill_ctor.front(), 42);
  EXPECT_EQ(fill_ctor.back(), 42);
  EXPECT_EQ(size(fill_ctor), 3uz);

  ztl::inplace_vector<int, 5uz> initializer_list_ctor{1, 2, 3};
  EXPECT_EQ(initializer_list_ctor.front(), 1);
  EXPECT_EQ(initializer_list_ctor.back(), 3);
  EXPECT_EQ(size(initializer_list_ctor), 3uz);
  EXPECT_EQ(initializer_list_ctor.max_size(), 5uz);

  std::array values{1, 2, 3};
  ztl::inplace_vector<int, 5uz> iterator_ctor(values.begin(), values.end());
  EXPECT_EQ(iterator_ctor, initializer_list_ctor);

  ztl::inplace_vector<int, 5uz> range_ctor(std::from_range, values);
  EXPECT_EQ(range_ctor, initializer_list_ctor);

  ztl::inplace_vector deduced{1, 2, 3};
  EXPECT_EQ(deduced.max_size(), 3uz);
}

TEST(inplace_vector, empty) {
  ztl::inplace_vector<int, 3uz> c;
  EXPECT_TRUE(c.empty());

  c.push_back(5);
  EXPECT_FALSE(c.empty());

  c.pop_back();
  EXPECT_TRUE(c.empty());

  // Trying to remove further elements causes undefined behavior
  EXPECT_DEATH(c.pop_back(), "");
}

TEST(inplace_vector, full) {
  ztl::inplace_vector<int, 4uz> c;
  EXPECT_TRUE(c.empty());

  // Push till full
  c.push_back(0);
  c.push_back(1);
  c.push_back(2);
  c.push_back(3);
  EXPECT_TRUE(c.full());

  // Removing one element
  c.pop_back();
  EXPECT_FALSE(c.full());

  // Adding one element
  c.push_back(4);
  EXPECT_EQ(c.back(), 4);
  EXPECT_TRUE(c.full());

  // Trying to add further elements causes undefined behavior
  EXPECT_DEATH(c.push_back(42), "");
}

TEST(inplace_vector, three_way_comparison) {
  ztl::inplace_vector<int, 10uz> a, b, c;

  a.push_back(1);
  a.push_back(2);
  a.push_back(3);

  b.push_back(1);
  b.push_back(2);
  b.push_back(3);

  c.push_back(1);
  c.push_back(2);
  c.push_back(4);

  // ==
  EXPECT_TRUE((a <=> b) == std::strong_ordering::equal);
  EXPECT_TRUE(a == b);

  // <
  EXPECT_TRUE((a <=> c) == std::strong_ordering::less);
  EXPECT_FALSE(a == c);

  // >
  EXPECT_TRUE((c <=> a) == std::strong_ordering::greater);
  EXPECT_FALSE(c == a);

  // shorter vector test
  ztl::inplace_vector<int, 10> d;
  d.push_back(1);
  d.push_back(2);

  EXPECT_TRUE((d <=> a) == std::strong_ordering::less);
  EXPECT_TRUE((a <=> d) == std::strong_ordering::greater);
}
