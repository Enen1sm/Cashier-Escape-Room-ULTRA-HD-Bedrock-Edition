#pragma once

#include <cstdlib>
#include <string>

namespace toko {

/** Uang selalu dalam rupiah bulat (long long). Tidak memakai locale. */
class Money {
public:
    static std::string format(long long rupiah) {
        long long n = rupiah < 0 ? -rupiah : rupiah;
        std::string s;
        while (n >= 1000) {
            long long g = n % 1000;
            std::string part = std::to_string(g);
            if (g < 10) part = "00" + part;
            else if (g < 100) part = "0" + part;
            s = "." + part + s;
            n /= 1000;
        }
        s = std::to_string(n) + s;
        return (rupiah < 0 ? "-Rp" : "Rp") + s;
    }
};

}  // namespace toko
