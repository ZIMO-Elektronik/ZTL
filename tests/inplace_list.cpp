#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <array>
#include <ranges>
#include <utility>
#include <ztl/inplace_list.hpp>

using t_list = ztl::inplace_list<int, 5uz>;

TEST(inplace_list, ctor) {
  ztl::inplace_list<int, 1uz> default_ctor;
  EXPECT_EQ(size(default_ctor), 0uz);

  ztl::inplace_list<int, 5uz> count_ctor(3uz);
  EXPECT_EQ(size(count_ctor), 3uz);
  EXPECT_EQ(count_ctor.front(), 0);

  ztl::inplace_list<int, 5uz> fill_ctor(3uz, 42);
  EXPECT_EQ(fill_ctor.front(), 42);
  EXPECT_EQ(fill_ctor.back(), 42);
  EXPECT_EQ(size(fill_ctor), 3uz);

  ztl::inplace_list<int, 5uz> initializer_list_ctor{1, 2, 3};
  EXPECT_EQ(initializer_list_ctor.front(), 1);
  EXPECT_EQ(initializer_list_ctor.back(), 3);
  EXPECT_EQ(size(initializer_list_ctor), 3uz);
  EXPECT_EQ(initializer_list_ctor.max_size(), 5uz);

  std::array values{1, 2, 3};
  ztl::inplace_list<int, 5uz> iterator_ctor(values.begin(), values.end());
  EXPECT_EQ(iterator_ctor, initializer_list_ctor);

  ztl::inplace_list<int, 5uz> range_ctor(std::from_range, values);
  EXPECT_EQ(range_ctor, initializer_list_ctor);

  ztl::inplace_list deduced{1, 2, 3};
  EXPECT_EQ(deduced.max_size(), 3uz);

  ztl::inplace_list copy_ctor{initializer_list_ctor};
  EXPECT_EQ(copy_ctor.front(), 1);
  EXPECT_EQ(copy_ctor.back(), 3);
  EXPECT_EQ(size(copy_ctor), 3uz);
  EXPECT_EQ(copy_ctor.max_size(), 5uz);

  ztl::inplace_list move_ctor{std::move(copy_ctor)};
  EXPECT_TRUE(copy_ctor.empty());
  EXPECT_EQ(move_ctor, initializer_list_ctor);

  ztl::inplace_list<int, 5uz> assigned{9};
  assigned = initializer_list_ctor;
  EXPECT_EQ(assigned, initializer_list_ctor);

  ztl::inplace_list move_assigned{std::move(assigned)};
  EXPECT_TRUE(assigned.empty());
  EXPECT_EQ(move_assigned, initializer_list_ctor);
}

TEST(inplace_list, empty) {
  ztl::inplace_list<int, 2uz> list;
  EXPECT_TRUE(empty(list));

  list.push_back(1);
  EXPECT_FALSE(empty(list));
}

TEST(inplace_list, full) {
  ztl::inplace_list list{1, 2, 3};
  EXPECT_TRUE(full(list));

  list.pop_back();
  EXPECT_FALSE(full(list));
}

TEST(inplace_list, size) {
  ztl::inplace_list<int, 5uz> list{1, 2, 3, 4};
  EXPECT_EQ(size(list), 4);

  list.pop_back();
  EXPECT_EQ(size(list), 3);
}

TEST(inplace_list, front) {
  ztl::inplace_list list{1, 2, 3};

  ASSERT_EQ(list.front(), 1);
}

TEST(inplace_list, back) {
  ztl::inplace_list list{1, 2, 3};
  ASSERT_EQ(list.back(), 3);
}

TEST(inplace_list, insert) {
  ztl::inplace_list<int, 5uz> list{1, 2, 3};
  list.insert(++begin(list), 4);

  ztl::inplace_list expected{1, 4, 2, 3};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, emplace) {
  ztl::inplace_list<int, 5uz> list{1, 2, 3};
  list.emplace(++begin(list), 4);

  ztl::inplace_list expected{1, 4, 2, 3};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, insert_range) {
  ztl::inplace_list<int, 10uz> list{1, 2, 3};
  auto const insert_list{list};
  list.insert_range(++list.begin(), insert_list);

  ztl::inplace_list expected{1, 1, 2, 3, 2, 3};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, erase) {
  ztl::inplace_list list{1, 2, 3, 4};
  list.erase(++begin(list));

  ztl::inplace_list expected{1, 3, 4};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, move) {
  ztl::inplace_list list{1, 2, 3, 4};
  list.move(begin(list), end(list));

  ASSERT_TRUE(std::ranges::equal(list, ztl::inplace_list{2, 3, 4, 1}));
}

TEST(inplace_list, move_same_pos) {
  ztl::inplace_list list{1, 2, 3, 4};
  list.move(begin(list), begin(list));

  ASSERT_TRUE(std::ranges::equal(list, ztl::inplace_list{1, 2, 3, 4}));
}

TEST(inplace_list, push_front) {
  ztl::inplace_list<int, 5uz> list{1, 2, 3};
  list.push_front(4);

  ztl::inplace_list expected{4, 1, 2, 3};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, push_back) {
  ztl::inplace_list<int, 5uz> list{1, 2, 3};
  list.push_back(4);

  ztl::inplace_list expected{1, 2, 3, 4};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, pop_front) {
  ztl::inplace_list list{1, 2, 3, 4};
  list.pop_front();

  ztl::inplace_list expected{2, 3, 4};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, pop_back) {
  ztl::inplace_list list{1, 2, 3, 4};
  list.pop_back();

  ztl::inplace_list expected{1, 2, 3};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, emplace_front) {
  ztl::inplace_list<int, 5uz> list{2, 3, 4};
  list.emplace_front(1);

  ztl::inplace_list expected{1, 2, 3, 4};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, try_emplace_front) {
  ztl::inplace_list list{1, 2, 3, 4};

  ASSERT_EQ(list.try_emplace_front(4), nullptr);

  list.pop_back();

  auto const ptr{list.try_emplace_front(4)};
  ASSERT_NE(ptr, nullptr);
  ASSERT_EQ(*ptr, 4);

  ztl::inplace_list expected{4, 1, 2, 3};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, emplace_back) {
  ztl::inplace_list<int, 5uz> list{1, 2, 3};
  list.emplace_back(4);

  ztl::inplace_list expected{1, 2, 3, 4};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, try_emplace_back) {
  ztl::inplace_list list{1, 2, 3, 4};

  ASSERT_EQ(list.try_emplace_back(1), nullptr);

  list.pop_front();

  auto const ptr{list.try_emplace_back(1)};
  ASSERT_NE(ptr, nullptr);
  ASSERT_EQ(*ptr, 1);

  ztl::inplace_list expected{2, 3, 4, 1};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, prepend_range) {
  ztl::inplace_list<int, 10uz> list{1, 2, 3};
  ztl::inplace_list prepend{4, 5, 6};
  list.prepend_range(prepend);

  ztl::inplace_list expected{4, 5, 6, 1, 2, 3};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, append_range) {
  ztl::inplace_list<int, 10uz> list{1, 2, 3};
  ztl::inplace_list append{4, 5, 6};
  list.append_range(append);

  ztl::inplace_list expected{1, 2, 3, 4, 5, 6};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, remove_if) {
  ztl::inplace_list list{1, 2, 2, 3, 4};
  list.remove_if([&](auto const& e) { return e == 2; });

  ztl::inplace_list expected{1, 3, 4};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, unique) {
  ztl::inplace_list list{1, 2, 2, 3, 4, 4, 4, 5};
  list.unique();

  ztl::inplace_list expected{1, 2, 3, 4, 5};
  ASSERT_TRUE(std::ranges::equal(list, expected));
}

TEST(inplace_list, spaceship) {
  t_list list{1, 2, 3, 4};

  t_list equal{list};
  EXPECT_TRUE((list <=> equal) == std::strong_ordering::equal);
  EXPECT_TRUE((equal <=> list) == std::strong_ordering::equal);
  EXPECT_TRUE(list == equal);

  t_list lesser{1, 2, 2, 4};
  EXPECT_TRUE((list <=> lesser) == std::strong_ordering::greater);
  EXPECT_TRUE((lesser <=> list) == std::strong_ordering::less);
  EXPECT_FALSE(list == lesser);

  t_list greater{1, 2, 4, 4};
  EXPECT_TRUE((list <=> greater) == std::strong_ordering::less);
  EXPECT_TRUE((greater <=> list) == std::strong_ordering::greater);
  EXPECT_FALSE(list == greater);

  t_list shorter{1, 2, 3};
  EXPECT_TRUE((list <=> shorter) == std::strong_ordering::greater);
  EXPECT_TRUE((shorter <=> list) == std::strong_ordering::less);
}

TEST(inplace_list, integrity) {
  t_list list{1, 2, 3, 4, 5};

  list.erase(++begin(list));
  t_list erased{1, 3, 4, 5};
  EXPECT_EQ(list, erased);

  list.push_back(2);
  t_list pushed{1, 3, 4, 5, 2};
  EXPECT_EQ(list, pushed);
}
