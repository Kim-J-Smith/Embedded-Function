**🔧 Fixed Bugs**
- Fixed a compilation failure when calling `ebd::make_fn<ebd::fn_ref>` with a callable that is neither copyable nor movable. The return type of `make_fn` was previously deduced by instantiating the function body, which constructed an owning `fn` / `unique_fn` and triggered the copy/move `static_assert` even though `fn_ref` only stores a reference. The return type is now computed without instantiating the body. (#292)

**⚠️ Breaking Changes**
- None.

**✨ New Features**
- None.

**🛠️ Optimizations and Improvements**
- Added the internal `ebd::detail::cxx::invoke` and replaced `std::invoke` with it to unify code style, with new tests covering `invoke` semantics.

**📌 Notes**
- None.
