**🔧 Fixed Bugs**
- Fixed a compilation failure when calling `ebd::make_fn<ebd::fn_ref>` with a callable that is neither copyable nor movable. The return type of `make_fn` was previously deduced by instantiating the function body, which constructed an owning `fn` / `unique_fn` and triggered the copy/move `static_assert` even though `fn_ref` only stores a reference. The return type is now computed without instantiating the body. (#292, #293)

**⚠️ Breaking Changes**
- None.

**✨ New Features**
- None.

**🛠️ Optimizations and Improvements**
- Added the internal `ebd::detail::cxx::invoke` and replaced `std::invoke` with it to unify code style, with new tests covering `invoke` semantics. (#291)
- Optimized owning wrappers' move operations and, in C++20 and later, copy operations by constructing the stored callable directly in its destination storage instead of copying the raw type-erasure buffer first; the previous callable is still destroyed exactly once, and `noexcept(f = nullptr)` is preserved. (#294)
- Improved register passing for small trivially copyable types with deleted or trivial copy/move constructors by extending the internal `is_itanium_trivial_for_calls`; the trait now examines all cv/ref-qualified copy and move constructors, so a type with any non-trivial one (including explicit or non-public ones) is no longer considered trivial for calls. `smart_fwd` still avoids hard errors for non-implicitly-movable types. (#295, #298)

**📌 Notes**
- Removed the internal `EMBED_ABI_VISIBILITY` helper macro and the default visibility attribute previously applied to `namespace ebd`. The header no longer overrides the consumer's symbol visibility policy; use build options such as `-fvisibility=hidden` to control exported symbols. The C++ API and object layout are unchanged.
