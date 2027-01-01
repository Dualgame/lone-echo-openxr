#pragma once
// The light grid of the game has 16 depth slices of equal size between the near and the far plane. The far plane is at 57 km,
// so everything lies in slice 0 and each pixel tests all lights of its tile. Here the slices end at LEQ_SLICE metres instead,
// in the shaders that write the grid and in those that read it; what is farther lies in the last slice.
// The engine must use the same number (cgcomputelighting.cpp).
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <vector>

namespace NLeqVk {
inline std::vector<uint32_t> leqSlices(const std::vector<uint32_t>& c, float metres) {
  using U = uint32_t;
  if (!(metres > 0.0f) || c.size() < 5 || c[0] != 0x07230203) return c;
  auto each = [&c](auto f) {
    for (size_t i = 5; i < c.size(); ) {
      const U n = c[i] >> 16;
      if (!n || n > c.size() - i) return false;
      f(i, c[i] & 65535, n, c.data() + i + 1);
      i += n;
    }
    return true;
  };
  std::map<U, U> value;                 // integer and float constants
  std::map<U, std::pair<U, U>> row;     // id -> (buffer, 0 near | 1 far | 9 the whole row 93)
  std::map<U, std::pair<U, U>> range;   // far - near -> (word index of the instruction, 0)
  std::set<U> scale, share, clamped;
  std::map<U, size_t> clampAt;
  std::vector<size_t> rangeWords, clampWords;
  U f32 = 0; size_t functions = 0; bool hit = false;
  bool ok = each([&](size_t i, U op, U n, const U* a) {
    if (op == 22 && a[1] == 32) f32 = a[0];
    if (op == 43 && n == 4) value[a[1]] = a[2];
    if (op == 54 && !functions) functions = i;
    if (op == 65 && n >= 5) {
      const U last = a[n - 2], prev = a[n - 3];
      if (n >= 6 && value.count(prev) && value[prev] == 93 && value.count(last) && value[last] < 2) row[a[1]] = { a[2], value[last] };
      else if (value.count(last) && value[last] == 93) row[a[1]] = { a[2], 9 };
    }
    if ((op == 61 || op == 124) && row.count(a[2])) row[a[1]] = row[a[2]];
    if (op == 81 && n == 5 && row.count(a[2]) && row[a[2]].second == 9 && a[3] < 2) row[a[1]] = { row[a[2]].first, a[3] };
    if (op == 131 && row.count(a[2]) && row.count(a[3]) && row[a[2]].first == row[a[3]].first
        && row[a[2]].second == 1 && row[a[3]].second == 0) { range[a[1]] = { U(i), 0 }; rangeWords.push_back(i + 3); }
    if (op == 136 && range.count(a[3])) { if (value.count(a[2])) scale.insert(a[1]); else share.insert(a[1]); }  // 1 / range | depth / range
    if (op == 133 && (scale.count(a[2]) || scale.count(a[3]))) share.insert(a[1]);
    if (op == 12 && n == 8 && a[3] == 81 && share.count(a[4])) { clamped.insert(a[1]); clampAt[a[1]] = i + 7; }
    if (op == 133) for (int k = 2; k < 4; ++k)
      if (clamped.count(a[k]) && value.count(a[5 - k]) && value[a[5 - k]] == 0x41800000u) { hit = true; clampWords.push_back(clampAt[a[k]]); }
  });
  if (!ok || !hit || !f32 || !functions) return c;
  std::vector<U> d = c;
  const U end = d[3]++, most = d[3]++;
  for (size_t w : rangeWords) d[w] = end;
  for (size_t w : clampWords) d[w] = most;   // 16 x .99999 is still slice 15
  U bits; std::memcpy(&bits, &metres, 4);
  float top = 0.99999f; U tbits; std::memcpy(&tbits, &top, 4);
  const U add[] = { (4u << 16) | 43u, f32, end, bits, (4u << 16) | 43u, f32, most, tbits };
  d.insert(d.begin() + functions, add, add + 8);
  return d;
}

// LEQ_SLICE=0: as on the PC, where the engine has the grid of the original (both renderers, so that their pictures can be compared)
inline float leqSliceMetres() {
#ifdef _WIN32
  const float kDefault = 0.0f;
#else
  const float kDefault = 16.0f;
#endif
  static const float s = [kDefault] { const char* e = std::getenv("LEQ_SLICE"); return e ? float(std::atof(e)) : kDefault; }();
  return s;
}
}
