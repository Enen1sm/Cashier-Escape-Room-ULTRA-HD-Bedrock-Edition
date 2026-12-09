#pragma once

#include <string>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Money.hpp"

namespace toko {

/** Mencetak struk sebagai teks ASCII dengan pemisah baris "\n". */
class Receipt {
public:
    static std::string render(const Cart& cart, const Catalog& catalog) {
        std::string s;
        s += "=== STRUK TOKO ===\n";
        for (const std::string& sku : cart.linesMap().keys()) {
            int qty = *cart.linesMap().get(sku);
            const Item& it = catalog.find(sku);
            s += sku + " " + it.name + " " + std::to_string(qty) + " x " +
                 Money::format(it.price) + " = " + Money::format(it.price * qty) + "\n";
        }
        s += "Subtotal: " + Money::format(cart.subtotal()) + "\n";
        s += "TOTAL: " + Money::format(cart.total()) + "\n";
        return s;
    }
};

}  // namespace toko
