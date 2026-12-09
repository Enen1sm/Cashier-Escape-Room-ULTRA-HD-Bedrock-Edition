#pragma once

#include <exception>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

namespace toko::testkit {

struct TestCase {
    std::string name;
    void (*fn)();
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> r;
    return r;
}

struct Registrar {
    Registrar(const std::string& name, void (*fn)()) { registry().push_back({name, fn}); }
};

[[noreturn]] inline void fail(const std::string& msg) { throw std::runtime_error(msg); }

inline std::string show(const std::string& v) { return "\"" + v + "\""; }
inline std::string show(const char* v) { return std::string("\"") + v + "\""; }
inline std::string show(bool v) { return v ? "true" : "false"; }
template <class T>
std::string show(const T& v) {
    std::ostringstream os;
    os << v;
    return os.str();
}

template <class A, class B>
void assertEquals(const A& expected, const B& actual) {
    if (!(expected == actual)) {
        fail("diharapkan <" + show(expected) + "> tetapi <" + show(actual) + ">");
    }
}

inline void assertTrue(bool cond, const std::string& msg) {
    if (!cond) fail(msg);
}

template <class Ex, class Fn>
void assertThrows(Fn fn) {
    try {
        fn();
    } catch (const Ex&) {
        return;
    } catch (const std::exception& e) {
        fail(std::string("diharapkan exception yang diminta tetapi ") + e.what());
    } catch (...) {
        fail("diharapkan exception yang diminta tetapi exception lain");
    }
    fail("diharapkan exception tetapi tidak ada");
}

}  // namespace toko::testkit

#define TEST(CLASS, NAME)                                                           \
    static void CLASS##_##NAME();                                                   \
    static ::toko::testkit::Registrar reg_##CLASS##_##NAME(#CLASS "." #NAME,        \
                                                            CLASS##_##NAME);        \
    static void CLASS##_##NAME()
