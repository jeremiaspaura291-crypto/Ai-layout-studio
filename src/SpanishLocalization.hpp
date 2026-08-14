#pragma once

#include <string>
#include <string_view>

namespace ailayout {

class SpanishLocalization {
public:
    // Translates known, visible Geometry Dash interface strings. This does not
    // alter level data, player data, or arbitrary user-created text.
    static std::string translate(std::string_view source);
};

} // namespace ailayout
