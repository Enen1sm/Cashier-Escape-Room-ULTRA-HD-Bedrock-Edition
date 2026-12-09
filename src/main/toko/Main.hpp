#pragma once

#include <algorithm>
#include <cctype>
#include <climits>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Money.hpp"
#include "toko/OrderQueue.hpp"
#include "toko/Receipt.hpp"

namespace toko {

/** Aplikasi kasir terminal berbasis menu angka. Output ASCII, pemisah baris "\n". */
class Main {
    static std::string trim(const std::string& s) {
        std::size_t lo = 0;
        while (lo < s.size() && std::isspace(static_cast<unsigned char>(s[lo]))) ++lo;
        std::size_t hi = s.size();
        while (hi > lo && std::isspace(static_cast<unsigned char>(s[hi - 1]))) --hi;
        return s.substr(lo, hi - lo);
    }

    static int parse(const std::string& s) {
        std::string text = trim(s);
        if (text.empty()) return INT_MIN;
        try {
            std::size_t used = 0;
            int value = std::stoi(text, &used);
            if (used != text.size()) return INT_MIN;
            return value;
        } catch (...) {
            return INT_MIN;
        }
    }

    static bool ask(std::istream& in, std::ostream& out, const std::string& label, std::string& line) {
        out << label;
        out.flush();
        if (!std::getline(in, line)) return false;
        return true;
    }

    static void showCatalog(std::ostream& out, const std::vector<Item>& items) {
        if (items.empty()) {
            out << "Katalog kosong.\n";
            return;
        }
        for (std::size_t i = 0; i < items.size(); ++i) {
            const Item& it = items[i];
            out << (i + 1) << ". " << it.sku << " " << it.name << " " << Money::format(it.price) << "\n";
        }
    }

public:
    static void run(std::istream& in, std::ostream& out) {
        Catalog catalog;
        catalog.add(Item("A1", "Beras 5kg", 68000, 20));
        catalog.add(Item("B2", "Minyak 1L", 17500, 30));
        catalog.add(Item("C3", "Gula 1kg", 17500, 25));
        catalog.add(Item("D4", "Kopi 200g", 32050, 10));
        Cart cart(catalog);
        OrderQueue orders;

        std::string line;
        while (true) {
            out << "\n=== KASIR TOKO ===\n";
            out << "Keranjang: " << cart.linesMap().size() << " baris | Antrian: " << orders.waiting() << "\n";
            out << "1. Lihat katalog\n2. Tambah barang ke keranjang\n3. Hapus barang dari keranjang\n";
            out << "4. Undo\n5. Atur diskon\n6. Lihat struk\n7. Checkout\n8. Layani antrian\n0. Keluar\n";
            if (!ask(in, out, "Pilih: ", line)) return;
            try {
                int pilihan = parse(line);
                if (pilihan == 1) {
                    showCatalog(out, catalog.sortedByPrice());
                } else if (pilihan == 2) {
                    std::vector<Item> items = catalog.sortedByPrice();
                    showCatalog(out, items);
                    if (items.empty()) continue;
                    std::string n;
                    if (!ask(in, out, "Nomor barang (0 batal): ", n)) return;
                    int idx = parse(n);
                    if (idx == 0) continue;
                    if (idx < 1 || idx > static_cast<int>(items.size())) {
                        out << "Nomor tidak valid.\n";
                        continue;
                    }
                    std::string q;
                    if (!ask(in, out, "Jumlah: ", q)) return;
                    cart.add(items[static_cast<std::size_t>(idx - 1)].sku, parse(q));
                    out << "Ditambahkan.\n";
                } else if (pilihan == 3) {
                    std::vector<std::string> skus = cart.linesMap().keys();
                    if (skus.empty()) {
                        out << "Keranjang kosong.\n";
                        continue;
                    }
                    for (std::size_t i = 0; i < skus.size(); ++i) {
                        out << (i + 1) << ". " << catalog.find(skus[i]).name << " x "
                            << *cart.linesMap().get(skus[i]) << "\n";
                    }
                    std::string n;
                    if (!ask(in, out, "Nomor baris (0 batal): ", n)) return;
                    int idx = parse(n);
                    if (idx == 0) continue;
                    if (idx < 1 || idx > static_cast<int>(skus.size())) {
                        out << "Nomor tidak valid.\n";
                        continue;
                    }
                    cart.remove(skus[static_cast<std::size_t>(idx - 1)]);
                    out << "Dihapus.\n";
                } else if (pilihan == 4) {
                    out << (cart.undo() ? "Dibatalkan.\n" : "Tidak ada riwayat.\n");
                } else if (pilihan == 5) {
                    std::string s;
                    if (!ask(in, out, "Diskon (0-100 persen): ", s)) return;
                    cart.setDiscountPercent(parse(s));
                } else if (pilihan == 6) {
                    out << Receipt::render(cart, catalog);
                } else if (pilihan == 7) {
                    if (cart.linesMap().size() == 0) {
                        out << "Keranjang kosong.\n";
                    } else {
                        orders.submit(cart, catalog);
                        cart.reset();
                        out << "Struk masuk antrian (" << orders.waiting() << " menunggu).\n";
                    }
                } else if (pilihan == 8) {
                    out << (orders.waiting() == 0 ? "Antrian kosong.\n" : orders.serve());
                } else if (pilihan == 0) {
                    return;
                } else {
                    out << "Pilihan tidak valid.\n";
                }
            } catch (const std::exception& e) {
                out << "Error: " << e.what() << "\n";
            }
        }
    }
};

}  // namespace toko
