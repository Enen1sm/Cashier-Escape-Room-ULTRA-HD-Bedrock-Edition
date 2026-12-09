#include <exception>
#include <iostream>
#include <string>

#include "toko/testkit/T.hpp"

int main() {
    int pass = 0;
    int fail = 0;
    for (const auto& tc : toko::testkit::registry()) {
        try {
            tc.fn();
            ++pass;
            std::cout << "PASS " << tc.name << "\n";
        } catch (const std::exception& e) {
            ++fail;
            std::cout << "FAIL " << tc.name << ": " << e.what() << "\n";
        } catch (...) {
            ++fail;
            std::cout << "FAIL " << tc.name << ": exception tidak dikenal\n";
        }
    }
    std::cout << "\nHasil: " << pass << " lulus, " << fail << " gagal\n";
    return fail == 0 ? 0 : 1;
}
