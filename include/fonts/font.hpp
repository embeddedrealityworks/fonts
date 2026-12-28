#pragma once

/// @defgroup fonts Fonts
/// Bitmap fonts of one cell size, for any display: a font is a `font` object in
/// a header of its own, and only those a program uses take flash.
///
/// @code
/// #include <fonts/spleen_12x24.hpp>
/// for (std::string_view left = "21 °C"; not left.empty(); x += f.width) {
///   auto const glyph = f.glyph(fonts::next_char(left));
///   // f.lit(glyph, column, row) for each pixel of the cell
/// }
/// @endcode
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace erworks::fonts {
/// @addtogroup fonts
/// @{

/// Takes the first character off s, which is UTF-8 and not empty. U+FFFD for
/// anything after U+00FF, which no font here has, and for broken UTF-8.
constexpr auto next_char(std::string_view &s) -> char32_t;

/// A font: ASCII 0x20 to 0x7E, then with latin1 0xA0 to 0xFF; or, with only,
/// just those characters.
struct font {
  unsigned            width;    ///< A character's cell, its spacing included.
  unsigned            height;   ///< The cell's rows.
  bool                latin1;   ///< Has 0xA0 to 0xFF.
  std::uint8_t const *bitmap{}; ///< Glyph by glyph, row by row in whole bytes,
                                ///< the left pixel in the highest bit.
  std::string_view    only{}; ///< UTF-8, starts with a space; empty: see above.

  /// The bytes of a row.
  [[nodiscard]] constexpr auto stride() const -> unsigned {
    return (width + 7) / 8;
  }

  /// The bytes of a glyph.
  [[nodiscard]] constexpr auto glyph_bytes() const -> std::size_t {
    return std::size_t{height} * stride();
  }

  /// Where c's glyph starts in bitmap. For a character the font does not have
  /// that of '?', or with only of the space.
  [[nodiscard]] constexpr auto offset(char32_t c) const -> std::size_t {
    std::size_t index = only.empty() ? '?' - 0x20 : 0;
    if (not only.empty()) {
      std::size_t i = 0;
      for (auto left = only; not left.empty(); ++i) {
        if (next_char(left) == c) {
          index = i;
        }
      }
    } else if (c >= 0x20 and c <= 0x7E) {
      index = c - 0x20;
    } else if (latin1 and c >= 0xA0 and c <= 0xFF) {
      index = 95 + c - 0xA0;
    }
    return index * glyph_bytes();
  }

  /// c's glyph, for lit().
  [[nodiscard]] constexpr auto glyph(char32_t c) const -> std::uint8_t const * {
    return bitmap + offset(c);
  }

  /// Whether the glyph's pixel is on. x and y must be in the cell.
  [[nodiscard]] constexpr auto
    lit(std::uint8_t const *glyph, unsigned x, unsigned y) const -> bool {
    return ((glyph[y * stride() + x / 8] << (x % 8)) & 0x80U) != 0;
  }
};

constexpr auto next_char(std::string_view &s) -> char32_t {
  auto const byte = [&s] {
    return static_cast<std::uint8_t>(s.front());
  };
  auto const continues = [&] {
    return not s.empty() and (byte() & 0xC0U) == 0x80;
  };
  unsigned const lead = byte();
  s.remove_prefix(1);
  if (lead < 0x80) {
    return lead;
  }
  if ((lead == 0xC2 or lead == 0xC3) and continues()) {
    char32_t const c = (lead & 3U) << 6U | (byte() & 0x3FU);
    s.remove_prefix(1);
    return c;
  }
  while (continues()) {
    s.remove_prefix(1);
  }
  return 0xFFFD;
}

/// The start of s with at most n characters.
constexpr auto first_chars(std::string_view s, std::size_t n)
  -> std::string_view {
  auto left = s;
  for (; n != 0 and not left.empty(); --n) {
    next_char(left);
  }
  return s.substr(0, s.size() - left.size());
}

/// The characters in s.
constexpr auto length(std::string_view s) -> std::size_t {
  std::size_t n = 0;
  for (; not s.empty(); ++n) {
    next_char(s);
  }
  return n;
}

/// @}
} // namespace erworks::fonts
