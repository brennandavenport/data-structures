#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "vector.hpp"

TEST(VectorTestSuite, Builds) {
    bd::Vector<int> vec;
    ASSERT_EQ(0, vec.size());
    ASSERT_TRUE(vec.empty());
}

TEST(VectorTestSuite, CreateAndPushBack) {
    bd::Vector<int> vec;

    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    vec.push_back(4);

    EXPECT_EQ(1, vec[0]);
    EXPECT_EQ(2, vec[1]);
    EXPECT_EQ(3, vec[2]);
    EXPECT_EQ(4, vec[3]);
    EXPECT_EQ(4, vec.size());
    EXPECT_EQ(4, vec.capacity());
}

TEST(VectorTestSuite, AddAndClear) {
    bd::Vector<int> vec;

    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    vec.push_back(4);

    EXPECT_EQ(1, vec[0]);
    EXPECT_EQ(2, vec[1]);
    EXPECT_EQ(3, vec[2]);
    EXPECT_EQ(4, vec[3]);
    EXPECT_EQ(4, vec.size());
    EXPECT_EQ(4, vec.capacity());

    vec.clear();

    EXPECT_EQ(0, vec.size());
    EXPECT_EQ(4, vec.capacity());
}

TEST(VectorTestSuite, PushBackAndPopBack) {
    bd::Vector<int> vec;

    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    vec.push_back(4);

    EXPECT_EQ(1, vec[0]);
    EXPECT_EQ(2, vec[1]);
    EXPECT_EQ(3, vec[2]);
    EXPECT_EQ(4, vec[3]);
    EXPECT_EQ(4, vec.size());
    EXPECT_EQ(4, vec.capacity());

    vec.pop_back();

    EXPECT_EQ(3, vec.size());
    EXPECT_EQ(4, vec.capacity());

    vec.pop_back();

    EXPECT_EQ(2, vec.size());
    EXPECT_EQ(4, vec.capacity());

    vec.push_back(10);
    vec.push_back(11);

    EXPECT_EQ(10, vec[2]);
    EXPECT_EQ(11, vec[3]);
    EXPECT_EQ(4, vec.size());
    EXPECT_EQ(4, vec.capacity());
}

TEST(VectorTestSuite, ReserveAndShrinkToFit) {
    bd::Vector<int> vec;

    vec.reserve(1000);
    EXPECT_EQ(1000, vec.capacity());
    EXPECT_EQ(0, vec.size());

    vec.push_back(10);
    vec.push_back(10);
    vec.push_back(10);
    vec.push_back(10);
    vec.push_back(10);

    EXPECT_EQ(1000, vec.capacity());
    EXPECT_EQ(5, vec.size());

    vec.shrink_to_fit();

    EXPECT_EQ(5, vec.capacity());
    EXPECT_EQ(5, vec.size());
}

TEST(VectorTestSuite, ElementAccess) {
    bd::Vector<std::string> vec;

    vec.push_back("Hello");
    vec.push_back("World");

    EXPECT_EQ("Hello", vec.front());
    EXPECT_EQ("World", vec.back());

    std::string* data = vec.data();
    EXPECT_EQ("Hello", *data);
    EXPECT_EQ("World", *(data + 1));
}

TEST(VectorTestSuite, ResizeBehavior) {
    bd::Vector<std::string> vec;

    vec.push_back("The");
    vec.push_back("Lord");
    vec.push_back("of");
    vec.push_back("the");
    vec.push_back("Rings");

    EXPECT_EQ("The", vec.front());
    EXPECT_EQ(5, vec.size());

    // resize larger
    vec.resize(10);
    EXPECT_EQ(10, vec.size());
    EXPECT_EQ(std::string(), vec.back());

    // resize same
    vec.resize(10);
    EXPECT_EQ(10, vec.size());
    EXPECT_EQ(std::string(), vec.back());

    // resize smaller
    vec.resize(3);
    EXPECT_EQ(3, vec.size());
    EXPECT_EQ("of", vec.back());
}

TEST(VectorTestSuite, ConstructWithDefaultSizeAndPushBack) {
    bd::Vector<int> vec(10);
    std::vector<int> std_vec(10);

    EXPECT_EQ(std_vec.capacity(), vec.capacity());
    EXPECT_EQ(std_vec.size(), vec.size());
    EXPECT_EQ(std_vec[3], vec[3]);

    vec.push_back(10);
    EXPECT_EQ(20, vec.capacity());
}

TEST(VectorTestSuite, ConstructEmptyAndReserve) {
    bd::Vector<std::string> vec;
    std::vector<std::string> std_vec;

    constexpr int resize_value{ 1000 };
    vec.reserve(resize_value);
    std_vec.reserve(resize_value);

    EXPECT_EQ(std_vec.size(), vec.size());
    EXPECT_EQ(std_vec.capacity(), vec.capacity());
}

TEST(VectorTestSuite, ConstructsWithParamValue) {
    bd::Vector<int> vec(10, 5);
    std::vector<int> std_vec(10, 5);

    ASSERT_EQ(std_vec.capacity(), vec.capacity());
    ASSERT_EQ(std_vec.size(), vec.size());
    ASSERT_EQ(std_vec[3], vec[3]);

    vec.push_back(10);
    EXPECT_EQ(20, vec.capacity());
}

TEST(VectorTestSuite, ConstructWithInitializerList) {
    bd::Vector<int> vec{ 1, 2, 3 };
    bd::Vector<std::string> svec{ "Vikas", "is", "a", "toilet" };

    EXPECT_EQ(3, vec.size());
    EXPECT_EQ(4, svec.size());

    ASSERT_EQ(vec[0], 1);
    ASSERT_EQ(svec[0], "Vikas");
}

TEST(VectorTestSuite, CompareOperators) {
    bd::Vector<int> a{ 1, 2, 3 };
    bd::Vector<int> b{ 1, 2, 3 };
    bd::Vector<int> c{ 1, 2, 4 };
    bd::Vector<int> d{ 1, 2 };
    bd::Vector<int> e{};

    // equality
    ASSERT_TRUE(a == b);
    ASSERT_TRUE(a != c);
    ASSERT_TRUE(a != d);

    // lexicographic ordering
    ASSERT_TRUE(a < c);
    ASSERT_TRUE(d < a);
    ASSERT_TRUE(e < d);
    ASSERT_TRUE(!(a < b) && !(b < a));
    ASSERT_TRUE(c > a && a <= b && a >= b);
}
