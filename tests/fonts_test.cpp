// Checked at compile time: characters from UTF-8, and each font's glyphs.
#include <fonts/aileron_digits_32.hpp>
#include <fonts/aileron_digits_48.hpp>
#include <fonts/aileron_digits_64.hpp>
#include <fonts/fixed_10x20.hpp>
#include <fonts/fixed_4x6.hpp>
#include <fonts/fixed_6x13.hpp>
#include <fonts/fixed_6x13_bold.hpp>
#include <fonts/fixed_7x14.hpp>
#include <fonts/fixed_7x14_bold.hpp>
#include <fonts/fixed_8x13.hpp>
#include <fonts/fixed_8x13_bold.hpp>
#include <fonts/fixed_9x15.hpp>
#include <fonts/fixed_9x15_bold.hpp>
#include <fonts/fixed_9x18.hpp>
#include <fonts/fixed_9x18_bold.hpp>
#include <fonts/font_5x7.hpp>
#include <fonts/spleen_12x24.hpp>
#include <fonts/spleen_16x32.hpp>
#include <fonts/spleen_32x64.hpp>
#include <fonts/spleen_5x8.hpp>
#include <fonts/spleen_6x12.hpp>
#include <fonts/spleen_8x16.hpp>
#include <fonts/vegur_digits_48.hpp>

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

// Numbers only: a space for the rest, and the degree sign is one character.
constexpr auto digits = fonts::aileron_digits_32;
static_assert(digits.offset(U'x') == 0 and digits.offset(U' ') == 0);
static_assert(digits.offset(U'0') == digits.glyph_bytes());
static_assert(digits.offset(U'\u00B0') == 17 * digits.glyph_bytes());

// The spaces blank, every other character with a pixel, in its own bytes.
template <std::size_t N>
constexpr auto whole(fonts::font f, std::uint8_t const (&)[N]) -> bool {
  std::size_t count = 0;
  for (char32_t c = 0x20; c <= 0xFF; ++c) {
    bool const space   = c == 0x20 or c == 0xA0;
    bool const missing = f.only.empty()
                           ? c != U'?' and f.offset(c) == f.offset(U'?')
                           : c != 0x20 and f.offset(c) == 0;
    if (missing) {
      continue;
    }
    ++count;
    bool blank = true;
    for (unsigned y = 0; y < f.height; ++y) {
      for (unsigned x = 0; x < f.width; ++x) {
        blank = blank and not f.lit(f.glyph(c), x, y);
      }
    }
    if (blank != space) {
      return false;
    }
  }
  return N == count * f.glyph_bytes();
}

static_assert(whole(fonts::aileron_digits_32,
                    fonts::detail::aileron_digits_32_bitmap));
static_assert(whole(fonts::aileron_digits_48,
                    fonts::detail::aileron_digits_48_bitmap));
static_assert(whole(fonts::aileron_digits_64,
                    fonts::detail::aileron_digits_64_bitmap));
static_assert(whole(fonts::fixed_10x20, fonts::detail::fixed_10x20_bitmap));
static_assert(whole(fonts::fixed_4x6, fonts::detail::fixed_4x6_bitmap));
static_assert(whole(fonts::fixed_6x13, fonts::detail::fixed_6x13_bitmap));
static_assert(whole(fonts::fixed_6x13_bold,
                    fonts::detail::fixed_6x13_bold_bitmap));
static_assert(whole(fonts::fixed_7x14, fonts::detail::fixed_7x14_bitmap));
static_assert(whole(fonts::fixed_7x14_bold,
                    fonts::detail::fixed_7x14_bold_bitmap));
static_assert(whole(fonts::fixed_8x13, fonts::detail::fixed_8x13_bitmap));
static_assert(whole(fonts::fixed_8x13_bold,
                    fonts::detail::fixed_8x13_bold_bitmap));
static_assert(whole(fonts::fixed_9x15, fonts::detail::fixed_9x15_bitmap));
static_assert(whole(fonts::fixed_9x15_bold,
                    fonts::detail::fixed_9x15_bold_bitmap));
static_assert(whole(fonts::fixed_9x18, fonts::detail::fixed_9x18_bitmap));
static_assert(whole(fonts::fixed_9x18_bold,
                    fonts::detail::fixed_9x18_bold_bitmap));
static_assert(whole(fonts::font_5x7, fonts::detail::font_5x7_bitmap));
static_assert(whole(fonts::spleen_12x24, fonts::detail::spleen_12x24_bitmap));
static_assert(whole(fonts::spleen_16x32, fonts::detail::spleen_16x32_bitmap));
static_assert(whole(fonts::spleen_32x64, fonts::detail::spleen_32x64_bitmap));
static_assert(whole(fonts::spleen_5x8, fonts::detail::spleen_5x8_bitmap));
static_assert(whole(fonts::spleen_6x12, fonts::detail::spleen_6x12_bitmap));
static_assert(whole(fonts::spleen_8x16, fonts::detail::spleen_8x16_bitmap));
static_assert(whole(fonts::vegur_digits_48,
                    fonts::detail::vegur_digits_48_bitmap));
} // namespace

auto main() -> int {}
