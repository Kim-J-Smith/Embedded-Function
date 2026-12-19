**🔧 Fixed Bugs**
- None.

**⚠️ Breaking Changes**
- None.

**✨ New Features**
- None.

**🛠️ Optimizations and Improvements**
- Refined register-passing detection: `is_register_passable` now selects MSVC or Itanium ABI rules explicitly, distinguishes x64 and ARM64 size limits for MSVC, restricts the MSVC path to `_MSC_VER`, and handles scalar and reference types via dedicated specializations.
- Force-inlined `member_variable_impl(init::one_byte)` with `EMBED_INLINE` to prevent missed inlining in GCC, improving construction performance. (#300)
- Enabled `-falign-functions=64` and `-falign-loops=32` for GCC and Clang benchmark builds to align function and loop entry points and reduce benchmark variance.
- Eliminated redundant vtable functions for trivially copyable callables: trivial copy and move now share a single implementation via `TrivialManager` keyed by storage layout and `sizeof(Functor)`, reducing ROM footprint.

**📌 Notes**
- None.
