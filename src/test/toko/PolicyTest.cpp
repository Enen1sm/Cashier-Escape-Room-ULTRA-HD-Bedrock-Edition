#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "toko/testkit/T.hpp"

namespace fs = std::filesystem;

static std::vector<fs::path> sources() {
    std::vector<fs::path> out;
    for (const auto& e : fs::recursive_directory_iterator("src/main")) {
        if (e.is_regular_file()) {
            std::string p = e.path().string();
            if (p.size() > 4 && p.substr(p.size() - 4) == ".cpp") out.push_back(e.path());
            if (p.size() > 4 && p.substr(p.size() - 4) == ".hpp") out.push_back(e.path());
        }
    }
    return out;
}

static std::string readAll(const fs::path& p) {
    std::ifstream in(p);
    std::ostringstream os;
    os << in.rdbuf();
    return os.str();
}

static void banned(const std::string& needle, const std::string& why) {
    for (const auto& p : sources()) {
        toko::testkit::assertTrue(readAll(p).find(needle) == std::string::npos,
                                  p.string() + ": " + why + " (" + needle + ")");
    }
}

TEST(PolicyTest, testUangTidakPakaiDesimal) {
    banned("double", "uang harus long long, tanpa double");
    banned("float", "uang harus long long, tanpa float");
}

TEST(PolicyTest, testOutputAscii) {
    for (const auto& p : sources()) {
        std::string text = readAll(p);
        for (unsigned char ch : text) {
            toko::testkit::assertTrue(ch < 128, p.string() + ": karakter non-ASCII");
        }
    }
}

TEST(PolicyTest, testPemisahBarisEksplisit) {
    banned("std::endl", "pakai \\n eksplisit, bukan std::endl");
    banned("printf", "pakai aliran C++ dengan \\n eksplisit");
}

TEST(PolicyTest, testTanpaLocale) {
    banned("setlocale", "format tidak boleh bergantung locale");
    banned("std::locale", "format tidak boleh bergantung locale");
}

TEST(PolicyTest, testIoUtf8Eksplisit) {
    banned("fopen(", "baca/tulis file harus eksplisit");
}
