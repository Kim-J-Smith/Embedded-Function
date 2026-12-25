**🔧 Fixed Bugs**
- Fixed a hard error when calling `make_fn<Signature>(union_callable)`: the functor requirement now accepts union types in addition to class types. (#305)

**⚠️ Breaking Changes**
- None.

**✨ New Features**
- None.

**🛠️ Optimizations and Improvements**
- Refined register-passing detection: `is_register_passable` now selects MSVC or Itanium ABI rules explicitly, distinguishes x64 and ARM64 size limits for MSVC, restricts the MSVC path to `_MSC_VER`, and handles scalar and reference types via dedicated specializations. (#299)
- Force-inlined `member_variable_impl(init::one_byte)` with `EMBED_INLINE` to prevent missed inlining in GCC, improving construction performance. (#300, #301)
- Enabled `-falign-functions=64` and `-falign-loops=32` for GCC and Clang benchmark builds to align function and loop entry points and reduce benchmark variance. (#302)
- Eliminated redundant vtable functions for trivially copyable callables: trivial copy and move now share a single implementation via `TrivialManager` keyed by storage layout and `sizeof(Functor)`, reducing ROM footprint. (#303)
- Centralized manager vtable construction into a shared `management::VirtualTable<ErBase, Nothrow>` with a `get_vtable<Cp, Mv, Des>()` factory, so identical vtables are emitted once per unique function-pointer combination instead of per `ManagerImpl` instantiation, removing redundant vtable instances. The implementation works around some MSVC and GCC compiler bugs while remaining valid C++11. (#304)
- Removed the `assignment_self_clear` mixin and made `member_variable_impl`'s owning copy/move operations no-ops, so copy/move construction and assignment no longer copy the raw erasure buffer before cloning or moving the callable. The special-member implementation is now unified across all C++ standards. (#306)

**📌 Notes**
- None.
