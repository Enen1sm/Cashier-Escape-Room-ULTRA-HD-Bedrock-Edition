#pragma once

#include <stdexcept>
#include <string>

namespace toko {

/** Barang di katalog. */
class Item {
public:
    std::string sku;
    std::string name;
    long long price;
    int stock;

    Item(std::string sku_, std::string name_, long long price_, int stock_)
        : sku(std::move(sku_)), name(std::move(name_)), price(price_), stock(stock_) {
        if (sku.empty()) throw std::invalid_argument("sku kosong");
        if (price < 0) throw std::invalid_argument("harga negatif");
        if (stock < 0) throw std::invalid_argument("stok negatif");
    }

    Item withStock(int newStock) const { return Item(sku, name, price, newStock); }
};

}  // namespace toko
