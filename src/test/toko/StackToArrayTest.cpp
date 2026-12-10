#include <vector>

#include "toko/ds/MyStack.hpp"
#include "toko/testkit/T.hpp"

using toko::ds::MyStack;

TEST(StackToArrayTest, testToArrayMenyertakanElemenPuncak) {
    MyStack<int> s;
    s.push(10);
    s.push(20);
    s.push(30);

    std::vector<int> arr = s.toArray();
    toko::testkit::assertEquals(static_cast<std::size_t>(3), arr.size());
    toko::testkit::assertEquals(10, arr[0]);
    toko::testkit::assertEquals(20, arr[1]);
    toko::testkit::assertEquals(30, arr[2]);
}

TEST(StackToArrayTest, testToArrayStackKosong) {
    MyStack<int> s;
    std::vector<int> arr = s.toArray();
    toko::testkit::assertEquals(static_cast<std::size_t>(0), arr.size());
}
