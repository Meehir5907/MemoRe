#pragma once

#include <cstdlib>
#include <iostream>
#include <source_location>
#include <string_view>

namespace memore::test {

inline void check(bool cond, std::string_view expr, std::source_location loc = std::source_location::current()) {
    if (cond)
        return;

    std::cerr << "FAIL: " << expr << " (" << loc.file_name() << ":" << loc.line() << ")\n";
    std::exit(EXIT_FAILURE);
}

} // namespace memore::test

#define CHECK(expr) ::memore::test::check(static_cast<bool>(expr), #expr)
