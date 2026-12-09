#pragma once

#include <string>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Receipt.hpp"
#include "toko/ds/MyQueue.hpp"

namespace toko {

/** Antrian struk yang menunggu dilayani (FIFO). */
class OrderQueue {
    ds::MyQueue<std::string> pending;

public:
    void submit(const Cart& cart, const Catalog& catalog) {
        pending.enqueue(Receipt::render(cart, catalog));
    }

    std::string serve() { return pending.dequeue(); }

    std::size_t waiting() const { return pending.size(); }
};

}  // namespace toko
