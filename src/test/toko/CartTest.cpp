#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/testkit/T.hpp"

TEST(CartTest, testTotalTanpaDiskon) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    c.add(toko::Item("B2", "Minyak", 17500, 5));
    toko::Cart cart(c);
    cart.add("A1", 2);
    cart.add("B2", 1);
    toko::testkit::assertEquals(153500LL, cart.total());
}

TEST(CartTest, testUndoTambah) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    c.add(toko::Item("B2", "Minyak", 17500, 5));
    toko::Cart cart(c);
    cart.add("A1", 2);
    cart.undo();
    toko::testkit::assertEquals(0LL, cart.subtotal());
}
