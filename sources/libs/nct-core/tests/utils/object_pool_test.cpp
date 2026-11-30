#include <gtest/gtest.h>
#include <nct_core/utils/object_pool.hpp>
namespace nct {

struct TestResourceCreator {
  int& next;

  std::unique_ptr<int>operator()() {
    return std::make_unique<int>(next++);
  }
};

class ObjectPoolTest : public ::testing::Test {

};

TEST_F(ObjectPoolTest, CheckIfCreatesBasicItems) {
//  given:
  auto counter = 0;
  auto creator = TestResourceCreator{counter};

//  when:
  auto object_pool = ObjectPool<int>(creator, 5);

// then:
  EXPECT_EQ(counter, 5);
}

TEST_F(ObjectPoolTest, CheckIfReuseSingleItem) {
//  given:
  auto counter = 0;
  auto creator = TestResourceCreator{counter};
  auto object_pool = ObjectPool<int>(creator, 1);
  std::vector<int> history;

//  when:
  for (int i = 0; i < 3; i++) {
    auto res = object_pool.take();
    history.push_back(*res);
    object_pool.release(res);
  }

// then:
  EXPECT_EQ(counter, 1);
  EXPECT_EQ(history, std::vector<int>({0, 0, 0}));
}

TEST_F(ObjectPoolTest, CheckIfReuseMultipleItems) {
//  given:
  auto counter = 0;
  auto creator = TestResourceCreator{counter};
  auto object_pool = ObjectPool<int>(creator, 2);
  std::vector<int> history;

//  when:
  for (int i = 0; i < 4; i++) {
    auto res = object_pool.take();
    history.push_back(*res);
    object_pool.release(res);
  }

// then:
  EXPECT_EQ(counter, 2);
  EXPECT_EQ(history, std::vector<int>({0, 1, 0, 1}));
}

TEST_F(ObjectPoolTest, CheckIfCreateRuntimeItems) {
//  given:
  auto counter = 0;
  auto creator = TestResourceCreator{counter};
  auto object_pool = ObjectPool<int>(creator, 2);
  std::vector<int> history;

//  when:
  for (int i = 0; i < 4; i++) {
    auto res = object_pool.take();
    history.push_back(*res);
  }

//  then:
  EXPECT_EQ(counter, 4);
  EXPECT_EQ(history, std::vector<int>({0, 1, 2, 3}));
}

TEST_F(ObjectPoolTest, CheckIfReusesCreatedRuntimeItems) {
//  given:
  auto counter = 0;
  auto creator = TestResourceCreator{counter};
  auto object_pool = ObjectPool<int>(creator, 2);
  std::vector<int> history;
  std::vector<int*> items;

//  when:
  for (int i = 0; i < 4; i++) {
    auto res = object_pool.take();
    history.push_back(*res);
    items.push_back(res);
  }
  for (auto res: items) {
    object_pool.release(res);
  }
  for (int i = 0; i < 4; i++) {
    auto res = object_pool.take();
    history.push_back(*res);
  }

//  then:
  EXPECT_EQ(counter, 4);
  EXPECT_EQ(history, std::vector<int>({0, 1, 2, 3, 0, 1, 2, 3}));
}
}