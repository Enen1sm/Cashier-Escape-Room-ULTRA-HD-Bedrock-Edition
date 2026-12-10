#include <vector>

#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/testkit/T.hpp"

using toko::Catalog;
using toko::Item;

TEST(CatalogSortAscendingTest, testKatalogTerurutMenaikHargaDanSku) {
    Catalog c;
    c.add(Item("A1", "Beras 5kg", 68000, 10));
    c.add(Item("C3", "Gula 1kg", 17500, 10));
    c.add(Item("B2", "Minyak 1L", 17500, 10));

    std::vector<Item> sorted = c.sortedByPrice();
    toko::testkit::assertEquals(static_cast<std::size_t>(3), sorted.size());
    toko::testkit::assertEquals("B2", sorted[0].sku);
    toko::testkit::assertEquals("C3", sorted[1].sku);
    toko::testkit::assertEquals("A1", sorted[2].sku);
}
