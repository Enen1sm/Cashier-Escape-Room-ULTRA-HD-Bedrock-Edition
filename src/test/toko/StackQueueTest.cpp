#include "toko/Errors.hpp"
#include "toko/ds/MyQueue.hpp"
#include "toko/ds/MyStack.hpp"
#include "toko/testkit/T.hpp"

using toko::NoSuchElement;
using toko::ds::MyQueue;
using toko::ds::MyStack;

TEST(StackQueueTest, testStackLifo) {
    MyStack<int> s;
    for (int i = 0; i < 10; ++i) s.push(i);
    toko::testkit::assertEquals(9, s.pop());
    toko::testkit::assertEquals(8, s.peek());
    toko::testkit::assertEquals(9, s.size());
}

TEST(StackQueueTest, testStackKosong) {
    toko::testkit::assertThrows<NoSuchElement>([] {
        MyStack<int> s;
        s.pop();
    });
}

TEST(StackQueueTest, testQueueFifo) {
    MyQueue<std::string> q;
    q.enqueue("a");
    q.enqueue("b");
    toko::testkit::assertEquals("a", q.dequeue());
    toko::testkit::assertEquals("b", q.dequeue());
}
