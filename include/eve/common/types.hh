#include <cmath>
#include <cstdint>
#include <type_traits>

namespace eve {
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;
using f32 = std::float_t;
using f64 = std::double_t;

template <typename T> constexpr T implicit_cast(std::type_identity_t<T> x) {
  return x;
}
}; // namespace eve
