#include "toko/Money.hpp"
#include "toko/testkit/T.hpp"

TEST(MoneyTest, testNol) {
    toko::testkit::assertEquals(std::string("Rp0"), toko::Money::format(0));
}
TEST(MoneyTest, testRatusan) {
    toko::testkit::assertEquals(std::string("Rp999"), toko::Money::format(999));
}
TEST(MoneyTest, testRibuan) {
    toko::testkit::assertEquals(std::string("Rp1.500"), toko::Money::format(1500));
}
