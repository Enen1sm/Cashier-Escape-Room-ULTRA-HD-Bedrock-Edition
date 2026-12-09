#pragma once

#include <stdexcept>
#include <string>

namespace toko {

/** Exception yang setara dengan java.util.NoSuchElementException. */
class NoSuchElement : public std::runtime_error {
public:
    explicit NoSuchElement(const std::string& msg) : std::runtime_error(msg) {}
};

}  // namespace toko
