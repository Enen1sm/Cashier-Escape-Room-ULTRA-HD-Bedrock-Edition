#pragma once

#include <optional>
#include <string>

#include "toko/Catalog.hpp"
#include "toko/Errors.hpp"
#include "toko/ds/AvlMap.hpp"
#include "toko/ds/MyStack.hpp"

namespace toko {

/** Keranjang belanja dengan undo. Baris keranjang terurut menurut SKU. */
class Cart {
    struct Op {
        std::string sku;
        int delta;
        Op(std::string s, int d) : sku(std::move(s)), delta(d) {}
    };

    const Catalog* catalog;
    ds::AvlMap<std::string, int> lines;
    ds::MyStack<Op> history;
    int discountPercent = 0;

public:
    explicit Cart(const Catalog& c) : catalog(&c) {}

    void add(const std::string& sku, int qty) {
        if (qty <= 0) throw std::invalid_argument("qty harus positif");
        catalog->find(sku);
        auto cur = lines.get(sku);
        lines.put(sku, (cur ? *cur : 0) + qty);
        history.push(Op(sku, qty));
    }

    void remove(const std::string& sku) {
        auto q = lines.remove(sku);
        if (!q) throw NoSuchElement("tidak ada di keranjang: " + sku);
        history.push(Op(sku, -*q));
    }

    /** Membatalkan operasi terakhir; false jika tidak ada riwayat. */
    bool undo() {
        Op op = history.pop();
        auto cur = lines.get(op.sku);
        int now = (cur ? *cur : 0) - op.delta;
        if (now < 0) lines.remove(op.sku);
        else lines.put(op.sku, now);
        return true;
    }

    void setDiscountPercent(int pct) {
        if (pct < 0 || pct > 100) throw std::invalid_argument("diskon 0..100");
        discountPercent = pct;
    }

    void reset() {
        lines = ds::AvlMap<std::string, int>();
        history = ds::MyStack<Op>();
        discountPercent = 0;
    }

    const ds::AvlMap<std::string, int>& linesMap() const { return lines; }
    ds::AvlMap<std::string, int>& linesMap() { return lines; }

    long long subtotal() const {
        long long sum = 0;
        for (const std::string& sku : lines.keys()) {
            sum += catalog->find(sku).price * *lines.get(sku);
        }
        return sum;
    }

    long long total() const {
        long long sub = subtotal();
        return sub - sub * discountPercent / 100;
    }
};

}  // namespace toko
