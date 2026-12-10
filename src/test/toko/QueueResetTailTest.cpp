#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/OrderQueue.hpp"
#include "toko/ds/MyQueue.hpp"
#include "toko/testkit/T.hpp"

using toko::Cart;
using toko::Catalog;
using toko::Item;
using toko::OrderQueue;
using toko::ds::MyQueue;

TEST(QueueResetTailTest, testEnqueueSetelahPernahKosong) {
    MyQueue<int> q;
    q.enqueue(1);
    toko::testkit::assertEquals(1, q.dequeue());
    toko::testkit::assertTrue(q.isEmpty(), "antrian harus kosong setelah dequeue");

    q.enqueue(2);
    toko::testkit::assertTrue(!q.isEmpty(), "antrian tidak boleh kosong setelah enqueue lagi");
    toko::testkit::assertEquals(static_cast<std::size_t>(1), q.size());
    toko::testkit::assertEquals(2, q.dequeue());

    q.enqueue(3);
    q.enqueue(4);
    toko::testkit::assertEquals(3, q.dequeue());
    toko::testkit::assertEquals(4, q.dequeue());
}

TEST(QueueResetTailTest, testOrderQueueSetelahKosong) {
    Catalog cat;
    cat.add(Item("A1", "Beras", 10000, 10));
    Cart cart(cat);
    cart.add("A1", 1);

    OrderQueue orders;
    orders.submit(cart, cat);
    toko::testkit::assertTrue(!orders.serve().empty(), "struk pertama harus keluar");
    toko::testkit::assertEquals(static_cast<std::size_t>(0), orders.waiting());

    orders.submit(cart, cat);
    toko::testkit::assertEquals(static_cast<std::size_t>(1), orders.waiting());
    toko::testkit::assertTrue(!orders.serve().empty(), "struk kedua setelah kosong harus keluar");
}
