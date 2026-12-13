#include "text.h"

#include <algorithm>
#include <cctype>

namespace nano_edr {
namespace {

bool EqualChar(char a, char b) {
    return std::tolower(static_cast<unsigned char>(a)) ==
           std::tolower(static_cast<unsigned char>(b));
}

}  // namespace

bool StartsAt(const std::string& text, std::size_t pos,
              const std::string& word) {
    if (pos + word.size() > text.size()) return false;
    for (std::size_t i = 0; i < word.size(); ++i) {
        if (!EqualChar(text[pos + i], word[i])) return false;
    }
    return true;
}

bool TextEquals(const std::string& text, const std::string& value) {
    return std::ranges::equal(text, value, EqualChar);
}

bool TextContains(const std::string& text, const std::string& part) {
    if (part.empty()) return true;
    return !std::ranges::search(text, part, EqualChar).empty();
}

bool TextEndsWith(const std::string& text, const std::string& suffix) {
    if (suffix.size() > text.size()) return false;
    return std::equal(suffix.rbegin(), suffix.rend(), text.rbegin(), EqualChar);
}

}  // namespace nano_edr
