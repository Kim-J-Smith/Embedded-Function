#include "test_function.hpp"

#include <cstdint>

#if defined(_MSC_VER)
# define NO_INLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
# define NO_INLINE __attribute__((noinline))
#endif

namespace {
struct F {
    uintptr_t operator()() {
        return reinterpret_cast<uintptr_t>(this);
    }
};
NO_INLINE uintptr_t func(ebd::fn<uintptr_t()>& f) {
    volatile int u = 42;
    auto* volatile d = &u;
    (void)d;
    return f();
}
}

TEST(Conformance_fn, empty_trivial_pass) {
    ebd::fn<uintptr_t()> f = F{};
    volatile uintptr_t a = f();
    volatile uintptr_t b = func(f);
    ASSERT_EQ(a, b);
}
