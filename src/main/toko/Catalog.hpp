#pragma once

#include <algorithm>
#include <functional>
#include <string>
#include <vector>

#include "toko/Errors.hpp"
#include "toko/Item.hpp"
#include "toko/ds/MyHashMap.hpp"
#include "toko/sort/Sorter.hpp"

namespace toko {

/** Katalog barang, diindeks per SKU. */
class Catalog {
    ds::MyHashMap<std::string, Item> items;

public:
    void add(const Item& item) { items.put(item.sku, item); }

    Item find(const std::string& sku) const {
        auto i = items.get(sku);
        if (!i) throw NoSuchElement("SKU tidak ada: " + sku);
        return *i;
    }

    bool remove(const std::string& sku) { return !items.remove(sku).has_value(); }

    std::size_t size() const { return items.size(); }

    bool isEmpty() const { return items.size() == 0; }

    /** Barang diurutkan menaik berdasarkan harga, lalu SKU. */
    std::vector<Item> sortedByPrice() const {
        std::vector<std::string> skus = items.keys();
        std::vector<Item> arr;
        arr.reserve(skus.size());
        for (const std::string& s : skus) arr.push_back(*items.get(s));
        sort::Sorter::mergeSort(arr, [](const Item& a, const Item& b) {
            if (a.price != b.price) return a.price > b.price ? -1 : 1;
            if (a.sku != b.sku) return a.sku > b.sku ? -1 : 1;
            return 0;
        });
        return arr;
    }
};

}  // namespace toko
