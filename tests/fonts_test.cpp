// Checked at compile time: characters from UTF-8, and each font's glyphs.
#include <fonts/font_5x7.hpp>
#include <fonts/spleen_12x24.hpp>
#include <fonts/spleen_16x32.hpp>
#include <fonts/spleen_32x64.hpp>
#include <fonts/spleen_5x8.hpp>
#include <fonts/spleen_6x12.hpp>
#include <fonts/spleen_8x16.hpp>

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace fonts = erworks::fonts;
using namespace std::string_view_literals;

namespace {
constexpr auto first(std::string_view s) -> char32_t {
  return fonts::next_char(s);
}

static_assert(first("A") == U'A' and first("\u00E4") == U'\u00E4' and
              first("\u00B0") == U'\u00B0' and first("\u00FF") == U'\u00FF');
static_assert(first("\u20AC") == 0xFFFD); // the euro sign
static_assert(first("\xC3"sv) == 0xFFFD and first("\x80\x80"sv) == 0xFFFD);
static_assert(fonts::length("21 \u00B0C") == 5);
static_assert(fonts::length("\u20ACx") == 2 and fonts::length("\xC3x"sv) == 2);
static_assert(fonts::first_chars("\u00E4\u00F6x", 2) == "\u00E4\u00F6");
static_assert(fonts::first_chars("ab", 9) == "ab");

// The pixels of a row, '#' and '.'.
constexpr auto
  row_is(fonts::font f, char32_t c, unsigned y, std::string_view want) -> bool {
  auto const glyph = f.glyph(c);
  for (unsigned x = 0; x < f.width; ++x) {
    if (f.lit(glyph, x, y) != (want[x] == '#')) {
      return false;
    }
  }
  return want.size() == f.width;
}

static_assert(row_is(fonts::font_5x7, U'F', 0, "#####."));
static_assert(row_is(fonts::font_5x7, U'F', 6, "#....."));
static_assert(row_is(fonts::font_5x7, U'F', 7, "......"));
static_assert(fonts::font_5x7.glyph(U'\u00E4') == fonts::font_5x7.glyph(U'?'));

// Blank first and last, every other character with a pixel, in its own bytes.
template <std::size_t N>
constexpr auto whole(fonts::font f, std::uint8_t const (&)[N]) -> bool {
  for (char32_t c = 0x20; c <= 0xFF; ++c) {
    if ((c > 0x7E and c < 0xA0) or (not f.latin1 and c > 0x7E)) {
      continue;
    }
    bool blank = true;
    for (unsigned y = 0; y < f.height; ++y) {
      for (unsigned x = 0; x < f.width; ++x) {
        blank = blank and not f.lit(f.glyph(c), x, y);
      }
    }
    if (blank != (c == 0x20 or c == 0xA0)) {
      return false;
    }
  }
  return N == (f.latin1 ? 191U : 95U) * f.height * f.stride();
}

static_assert(whole(fonts::font_5x7, fonts::detail::font_5x7_bitmap));
static_assert(whole(fonts::spleen_5x8, fonts::detail::spleen_5x8_bitmap));
static_assert(whole(fonts::spleen_6x12, fonts::detail::spleen_6x12_bitmap));
static_assert(whole(fonts::spleen_8x16, fonts::detail::spleen_8x16_bitmap));
static_assert(whole(fonts::spleen_12x24, fonts::detail::spleen_12x24_bitmap));
static_assert(whole(fonts::spleen_16x32, fonts::detail::spleen_16x32_bitmap));
static_assert(whole(fonts::spleen_32x64, fonts::detail::spleen_32x64_bitmap));
} // namespace

auto main() -> int {}
