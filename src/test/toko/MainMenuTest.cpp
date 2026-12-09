#include <sstream>
#include <string>

#include "toko/Main.hpp"
#include "toko/testkit/T.hpp"

static std::string jalankan(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    toko::Main::run(in, out);
    return out.str();
}

TEST(MainMenuTest, testMenuTampilDanBisaKeluar) {
    std::string out = jalankan("0\n");
    toko::testkit::assertTrue(out.find("=== KASIR TOKO ===") != std::string::npos, "judul menu tidak ada");
    toko::testkit::assertTrue(out.find("1. Lihat katalog") != std::string::npos, "menu 1 tidak ada");
    toko::testkit::assertTrue(out.find("0. Keluar") != std::string::npos, "menu 0 tidak ada");
}

TEST(MainMenuTest, testPilihanTidakValid) {
    toko::testkit::assertTrue(jalankan("abc\n0\n").find("Pilihan tidak valid.") != std::string::npos,
                              "harus menolak input bukan angka");
}

TEST(MainMenuTest, testInputHabisTanpaCrash) { jalankan(""); }
