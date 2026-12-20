/**
 * @file        embed_function.hpp
 *
 * @date        2026-10-14
 *
 * @version     2.5.7
 *
 * @copyright   Copyright (c) 2025-2026 Kim-J-Smith
 *              All rights reserved.
 *              <https://github.com/Kim-J-Smith/Embedded-Function>
 *
 * @attention   This source is released under the MIT license
 *              SPDX-License-Identifier: MIT
 *              <http://opensource.org/licenses/MIT>
 */

// Lightweight and heap-free polymorphic function wrapper collection.

/// @b EMBED_FN_CONFIG_UNDEF_MACROS
/// If this macro is defined, EMBED_* macros will be undefined at the end of this file.

/// @b EMBED_FN_CONFIG_DISABLE_SMART_FORWARD [ATTENTION ABI BREAKING]
/// If this macro is defined, `smart_forward_t` will fall back to Perfect Forwarding.

/// @b EMBED_FN_HOOK_DEBUG(message) [ATTENTION ODR VIOLATION] [NO THROW]
/// If this macro is defined, it will be called to print debug message in debug mode.
/// @example `fputs(message, stderr)`

#ifndef EMBED_INCLUDED_EMBED_FUNCTION_HPP_
#define EMBED_INCLUDED_EMBED_FUNCTION_HPP_
#define EMBEDDED_FUNCTION_VERSION 2005007L // XYYYZZZ (version x.y.z)

#if defined(_MSC_VER) && !defined(__clang__)
# pragma warning(push)
# pragma warning(disable: 4514) // ignore "unreferenced inline function has been removed"
# pragma warning(disable: 4710) // ignore "inline function not inlined"
# pragma warning(disable: 4711) // ignore "inlined non-inline function"
# pragma warning(disable: 4625 5026) // ignore "implicit delete copy/move constructor"
# pragma warning(disable: 4626 5027) // ignore "implicit delete copy/move assignment"
# pragma warning(disable: 26495) // ignore "variable is uninitialized"
# pragma warning(disable: 4191) // ignore "unsafe reinterpret_cast"
#endif

#ifndef EMBED_CXX_VERSION
# if defined(_MSVC_LANG) && ( _MSVC_LANG > __cplusplus )
#  define EMBED_CXX_VERSION _MSVC_LANG
# else
#  define EMBED_CXX_VERSION __cplusplus
# endif
#endif

#ifndef EMBED_HAS_BUILTIN
# if defined(__has_builtin) && defined(__is_identifier)
#  define EMBED_HAS_BUILTIN(x) (__has_builtin(x) || !__is_identifier(x))
# elif defined(__has_builtin)
#  define EMBED_HAS_BUILTIN(x) __has_builtin(x)
# else
#  define EMBED_HAS_BUILTIN(x) 0
# endif
#endif

#ifndef EMBED_HAS_ATTRIBUTE
# if defined(__has_attribute)
#  define EMBED_HAS_ATTRIBUTE(x) __has_attribute(x)
# else
#  define EMBED_HAS_ATTRIBUTE(x) 0
# endif
#endif

#ifndef EMBED_HAS_CXX_ATTRIBUTE
# if defined(__has_cpp_attribute)
#  define EMBED_HAS_CXX_ATTRIBUTE(x) __has_cpp_attribute(x)
# else
#  define EMBED_HAS_CXX_ATTRIBUTE(x) 0
# endif
#endif

#ifndef EMBED_HAS_FEATURE
# if defined(__has_feature)
#  define EMBED_HAS_FEATURE(x) __has_feature(x)
# else
#  define EMBED_HAS_FEATURE(x) 0
# endif
#endif

#ifndef EMBED_HAS_INCLUDE
# if defined(__has_include)
#  define EMBED_HAS_INCLUDE(x) __has_include(x)
# else
#  define EMBED_HAS_INCLUDE(x) 0
# endif
#endif

#ifndef EMBED_CXX14_CONSTEXPR
# if (EMBED_CXX_VERSION >= 201402L && defined(__cpp_constexpr) && __cpp_constexpr >= 201304L)
#  define EMBED_CXX14_CONSTEXPR constexpr
# else
#  define EMBED_CXX14_CONSTEXPR
# endif
#endif

#ifndef EMBED_CXX20_CONSTEXPR
# if (EMBED_CXX_VERSION >= 202002L && defined(__cpp_constexpr) && __cpp_constexpr >= 202002L)
#  define EMBED_CXX20_CONSTEXPR constexpr
# else
#  define EMBED_CXX20_CONSTEXPR
# endif
#endif

#ifndef EMBED_CXX17_NOEXCEPT_
# if (EMBED_CXX_VERSION >= 201703L && \
    defined(__cpp_noexcept_function_type) && __cpp_noexcept_function_type >= 201510L)
#  define EMBED_CXX17_NOEXCEPT_(...) noexcept(__VA_ARGS__)
# else
#  define EMBED_CXX17_NOEXCEPT_(...)
# endif
#endif

#ifndef EMBED_INLINE
# if EMBED_HAS_ATTRIBUTE(always_inline)
#  define EMBED_INLINE inline __attribute__((always_inline))
# elif defined(_MSC_VER)
#  define EMBED_INLINE __forceinline
# else
#  define EMBED_INLINE inline
# endif
#endif

#ifndef EMBED_RESTRICT
# if defined(__GNUC__) || defined(__clang__)
#  define EMBED_RESTRICT __restrict__
# elif defined(_MSC_VER) || defined(__INTEL_COMPILER)
#  define EMBED_RESTRICT __restrict
# else
#  define EMBED_RESTRICT
# endif
#endif

#ifndef EMBED_NODISCARD
# if (EMBED_CXX_VERSION >= 201703L && EMBED_HAS_CXX_ATTRIBUTE(nodiscard))
#  define EMBED_NODISCARD [[nodiscard]]
# elif EMBED_HAS_ATTRIBUTE(warn_unused_result)
#  define EMBED_NODISCARD __attribute__((warn_unused_result))
# else
#  define EMBED_NODISCARD
# endif
#endif

#ifndef EMBED_DEPRECATED
# if (EMBED_CXX_VERSION >= 201402L && EMBED_HAS_CXX_ATTRIBUTE(deprecated))
#  define EMBED_DEPRECATED(msg) [[deprecated(msg)]]
# elif EMBED_HAS_CXX_ATTRIBUTE(gnu::deprecated)
#  define EMBED_DEPRECATED(msg) [[gnu::deprecated(msg)]]
# elif EMBED_HAS_ATTRIBUTE(deprecated)
#  define EMBED_DEPRECATED(msg) __attribute__((deprecated(msg)))
# else
#  define EMBED_DEPRECATED(msg)
# endif
#endif

#if EMBED_CXX_VERSION >= 201103L
# include <cstddef>     // std::size_t
# include <cstring>     // std::memcpy, std::memset
# include <exception>   // std::terminate
# include <functional>  // std::bad_function_call
# include <memory>      // std::addressof, std::assume_aligned(C++20)
# include <new>         // IWYU pragma: keep (placement new, std::launder(C++17))
# include <type_traits> // std::enable_if, ...
# include <utility>     // std::move, std::forward, std::unreachable(C++23)
# if EMBED_CXX_VERSION >= 201703L
#  include <initializer_list>
# endif // C++ >= 17
# if defined(__cpp_impl_reflection) && __cpp_impl_reflection >= 202506L && EMBED_HAS_INCLUDE(<meta>)
#  include <meta>       // std::meta::is_complete_type(C++26)
# endif // C++ >= 26
#else
# error The 'embed_function.hpp' requires the support of syntax features of C++11.\
 You can use the '-std=c++11' compilation option, or simply switch to a newer compiler.
#endif

#ifndef EMBED_CXX_ENABLE_EXCEPTION
# if defined(_MSC_VER) && defined(_HAS_EXCEPTIONS)
#  define EMBED_CXX_ENABLE_EXCEPTION (_HAS_EXCEPTIONS != 0)
# elif defined(__cpp_exceptions)
#  define EMBED_CXX_ENABLE_EXCEPTION (__cpp_exceptions >= 199711L)
# else
#  define EMBED_CXX_ENABLE_EXCEPTION 0
# endif
#endif

// const, volatile, {& | &&}, noexcept
#define EMBED_DETAIL_FN_EXPAND_IMPL(F, NOEXCEPT) \
  F(     ,         ,   , NOEXCEPT)\
  F(const,         ,   , NOEXCEPT)\
  F(     , volatile,   , NOEXCEPT)\
  F(     ,         , & , NOEXCEPT)\
  F(     ,         , &&, NOEXCEPT)\
  F(const, volatile,   , NOEXCEPT)\
  F(const,         , & , NOEXCEPT)\
  F(const,         , &&, NOEXCEPT)\
  F(     , volatile, & , NOEXCEPT)\
  F(     , volatile, &&, NOEXCEPT)\
  F(const, volatile, & , NOEXCEPT)\
  F(const, volatile, &&, NOEXCEPT)

#if (EMBED_CXX_VERSION >= 201703L && \
    defined(__cpp_noexcept_function_type) && __cpp_noexcept_function_type >= 201510L)
// The noexcept-specification is a part of the function type and
// may appear as part of any function declarator. (Since C++17)
// See <https://cppreference.com/w/cpp/language/noexcept_spec>.

# define EMBED_DETAIL_FN_EXPAND(F) \
  EMBED_DETAIL_FN_EXPAND_IMPL(F, ) EMBED_DETAIL_FN_EXPAND_IMPL(F, noexcept)
# define EMBED_DETAIL_NOEXCEPT_QUALIFIER(signature, nothrow) \
  ebd::detail::conditional_t<(nothrow), signature noexcept, signature>
#else
# define EMBED_DETAIL_FN_EXPAND(F) \
  EMBED_DETAIL_FN_EXPAND_IMPL(F, )
# define EMBED_DETAIL_NOEXCEPT_QUALIFIER(signature, nothrow) \
  signature
#endif

#if defined(_MSC_VER) && !defined(__clang__)
# define EMBED_DETAIL_FORCE_EBO __declspec(empty_bases)
#else
# define EMBED_DETAIL_FORCE_EBO
#endif

#if defined(_MSC_VER) && !defined(__clang__)
# define EMBED_DETAIL_VIRTUAL_INHERITANCE __virtual_inheritance
#else
# define EMBED_DETAIL_VIRTUAL_INHERITANCE
#endif

// Generate all default functions (Ctor, Dtor, and assignment) for specified class.
#define EMBED_DETAIL_ALL_DEFAULT(class_name) \
    class_name()                              = default;\
    ~class_name()                             = default;\
    class_name(class_name&&)                  = default;\
    class_name(const class_name&)             = default;\
    class_name& operator=(class_name&&)       = default;\
    class_name& operator=(const class_name&)  = default;

/**
 * @brief     Unify the two SFINAE writing methods of "enable_if" and
 *            "requires", eliminating the need to maintain two sets of code.
 *
 * @attention @b EMBED_TEMPLATE and @b EMBED_REQUIRES MUST be used
 *            simultaneously and cannot be used separately.
 *
 * @note      No "DETAIL" in name for readability because they are used widely.
 */
#if !defined(__cpp_concepts) || ( __cpp_concepts < 201907L )
// Using SFINAE trait `enable_if_t` to require the template arguments.
# define EMBED_TEMPLATE(...) template <__VA_ARGS__,
# define EMBED_REQUIRES(...) ::ebd::detail::enable_if_t<__VA_ARGS__, int> = 0>
#else
# define EMBED_TEMPLATE(...) template <__VA_ARGS__>
# define EMBED_REQUIRES(...) requires __VA_ARGS__
#endif

#define EMBED_DETAIL_TEXT(text) EMBED_DETAIL_TEXT_IMPL(text)
#define EMBED_DETAIL_TEXT_IMPL(text) #text

#if EMBED_HAS_ATTRIBUTE(may_alias)
# define EMBED_DETAIL_ALIAS __attribute__((may_alias))
#else
# define EMBED_DETAIL_ALIAS
#endif

#if ( !defined(NDEBUG) && !defined(__OPTIMIZE__) ) || defined(DEBUG)
# ifndef EMBED_FN_HOOK_DEBUG
#  define EMBED_FN_HOOK_DEBUG(message) // NOP
# endif

// Output message together with file name and line number.
# define EMBED_DETAIL_FAIL_MESSAGE(message) \
  do { EMBED_FN_HOOK_DEBUG(__FILE__ ":" EMBED_DETAIL_TEXT(__LINE__) ":\n\t" message "\n"); } while(false)

// Output message and terminate procedure if expression is false.
# define EMBED_DETAIL_ASSERT_MESSAGE(expression, message)                 \
  do {                                                                    \
    if (!(expression)) {                                                  \
      EMBED_DETAIL_FAIL_MESSAGE(message " [(" #expression ") == false]"); \
      std::terminate();                                                   \
    }                                                                     \
  } while(false)
#else
# define EMBED_DETAIL_FAIL_MESSAGE(message)
# define EMBED_DETAIL_ASSERT_MESSAGE(expression, message)
#endif

// Guidelines for reporting internal errors.
#define EMBED_DETAIL_REPORT_IE(error) \
  "An internal library error has occurred: [" error "] This is unexpected.\n" \
  "PLEASE report this bug at <https://github.com/Kim-J-Smith/Embedded-Function/issues>."

// [[gnu::nonnull]] is improper here because it contains [[assume]] semantics.
#if EMBED_HAS_FEATURE(nullability) && defined(__clang__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wnullability-completeness"
# pragma clang diagnostic ignored "-Wnullability-extension"
# define EMBED_DETAIL_NONNULL(T) T _Nonnull
#elif defined(_MSC_VER) && defined(_PREFAST_)
# include <sal.h>
# define EMBED_DETAIL_NONNULL(T) _Notnull_ T
#else
# define EMBED_DETAIL_NONNULL(T) T
#endif

#if EMBED_HAS_CXX_ATTRIBUTE(msvc::intrinsic)
# define EMBED_DETAIL_MSVC_INTRINSIC [[msvc::intrinsic]]
#else
# define EMBED_DETAIL_MSVC_INTRINSIC
#endif

#if EMBED_HAS_CXX_ATTRIBUTE(clang::lifetimebound)
# define EMBED_DETAIL_LIFETIMEBOUND [[clang::lifetimebound]]
#elif EMBED_HAS_CXX_ATTRIBUTE(msvc::lifetimebound) && defined(_PREFAST_)
# define EMBED_DETAIL_LIFETIMEBOUND [[msvc::lifetimebound]]
#else
# define EMBED_DETAIL_LIFETIMEBOUND
#endif

#if EMBED_HAS_ATTRIBUTE(cold)
# define EMBED_DETAIL_COLD __attribute__((cold))
#elif defined(_MSC_VER) && !defined(__clang__)
# define EMBED_DETAIL_COLD __declspec(noinline)
#else
# define EMBED_DETAIL_COLD
#endif

namespace ebd {
namespace detail {

/// @brief Here are some standard traits that are not supported in C++11.
inline namespace cxx {

  // See <https://www.open-std.org/jtc1/sc22/wg21/docs/cwg_defects.html#1558>.
  template <typename... Args> struct make_void { using type = void; };

  /// @brief Types from <type_traits> have been implemented,
  /// consistent with the standard behavior (C++14 ~ C++23).
  /// See <https://cppreference.com/w/cpp/header/type_traits.html>.

  template <typename... Args> using void_t = typename make_void<Args...>::type;

  template <typename T>
  using remove_cvref_t = typename std::remove_cv<
    typename std::remove_reference<T>::type
  >::type;

  template <bool Cond, typename T = void>
  using enable_if_t = typename std::enable_if<Cond, T>::type;

  template <typename T>
  using remove_reference_t = typename std::remove_reference<T>::type;

  template <typename T>
  using remove_cv_t = typename std::remove_cv<T>::type;

  template <bool Cond, typename IfTrue, typename IfFalse>
  using conditional_t = typename std::conditional<Cond, IfTrue, IfFalse>::type;

  template <typename T>
  using decay_t = typename std::decay<T>::type;

  template <typename T>
  using remove_const_t = typename std::remove_const<T>::type;

  template <typename T>
  using remove_volatile_t = typename std::remove_volatile<T>::type;

  template <bool Val>
  using bool_constant = std::integral_constant<bool, Val>;

  // (nonstandard) Tags that used in `invoke_result`, `invoke`, `invoke_r`, etc.
  class tag_call_normal {};
  class tag_call_memfn_ref_like {};
  class tag_call_memfn_pointer_like {};
  class tag_call_memobj_ref_like {};
  class tag_call_memobj_pointer_like {};

  // (nonstandard) Unwrap the `std::reference_wrapper` recursively.
  template <typename T, typename U = remove_cvref_t<T>>
  struct unwrap_ref_wrapper {
    using type = T;
    using unwrap_once = T;
  };

  template <typename T, typename UnderType>
  struct unwrap_ref_wrapper<T, std::reference_wrapper<UnderType>> {
    using type = typename unwrap_ref_wrapper<UnderType&>::type;
    using unwrap_once = UnderType&;
  };

  template <typename T>
  using unwrap_ref_wrapper_t = typename unwrap_ref_wrapper<T>::type;

  template <typename T>
  using unwrap_once_t = typename unwrap_ref_wrapper<T>::unwrap_once;

  // (nonstandard) Unwrap and forward std::reference_wrapper.
  EMBED_TEMPLATE(typename T)
    EMBED_REQUIRES(std::is_same<T, unwrap_once_t<T>>::value)
  EMBED_DETAIL_MSVC_INTRINSIC EMBED_INLINE constexpr T&&
  unwrap_ref_fwd(remove_reference_t<T>& obj) noexcept
  { return static_cast<T&&>(obj); }

  EMBED_TEMPLATE(typename T, typename Under = unwrap_once_t<T>)
    EMBED_REQUIRES((!std::is_same<T, Under>::value))
  EMBED_INLINE EMBED_CXX20_CONSTEXPR unwrap_ref_wrapper_t<T>&&
  unwrap_ref_fwd(remove_reference_t<T>& obj) noexcept {
    return unwrap_ref_fwd<Under>(obj.get());
  }

  // (nonstandard) Provide success type for invoke_result.
  template <typename T, typename Tag>
  struct success_type {
    using type  = T;
    using tag   = Tag;
  };

  // (nonstandard) Trigger the SFINAE.
  struct failure_type {};

  // (nonstandard) Get the invoke result of pointer to member
  // object with the given reference-like argument.
  template <typename MemObj, typename Arg>
  struct invoke_result_of_memobj_ref_like_helper {
    template<typename> static failure_type test(...) { return {}; }
    template<typename T> static success_type<
      /* type = */ decltype(std::declval<T>().*std::declval<MemObj>()),
      /* tag = */ tag_call_memobj_ref_like
    > test(int) { return {}; }

    using type = decltype(test<Arg>(0));
  };

  // (nonstandard) Get the invoke result of pointer to member
  // object with the given pointer-like argument.
  template <typename MemObj, typename Arg>
  struct invoke_result_of_memobj_pointer_like_helper {
    template<typename> static failure_type test(...) { return {}; }
    template<typename T> static success_type<
      /* type = */ decltype((*std::declval<T>()).*std::declval<MemObj>()),
      /* tag = */ tag_call_memobj_pointer_like
    > test(int) { return {}; }

    using type = decltype(test<Arg>(0));
  };

  // (nonstandard) Get the invoke result of pointer to member
  // object with the given argument (reference-like or pointer-like).
  template <typename T, typename U>
  struct invoke_result_of_memobj;  // Undefined

  template <typename Class, typename RetT, typename Arg>
  struct invoke_result_of_memobj<RetT Class::*, Arg> {
    using MemberObj = RetT Class::*;
    using ThisClass = remove_cvref_t<Arg>;

    using type = typename conditional_t<
      (std::is_same<Class, ThisClass>::value || std::is_base_of<Class, ThisClass>::value),
      invoke_result_of_memobj_ref_like_helper<MemberObj, Arg>,
      invoke_result_of_memobj_pointer_like_helper<MemberObj, Arg>
    >::type;
  };

  // (nonstandard) Get the invoke result of pointer to member
  // function with the given arguments. And the first argument is
  // reference-like object.
  template <typename MemFunc, typename Arg, typename... ArgsType>
  struct invoke_result_of_memfunc_ref_like_helper {
    template<typename> static failure_type test(...) { return {}; }
    template<typename T> static success_type<
      /* type = */ decltype((std::declval<T>().*std::declval<MemFunc>())(
        std::declval<ArgsType>()...
      )),
      /* tag = */ tag_call_memfn_ref_like
    > test(int) { return {}; }

    using type = decltype(test<Arg>(0));
  };

  // (nonstandard) Get the invoke result of pointer to member
  // function with the given arguments. And the first argument is
  // pointer-like object.
  template <typename MemFunc, typename Arg, typename... ArgsType>
  struct invoke_result_of_memfunc_pointer_like_helper {
    template<typename> static failure_type test(...) { return {}; }
    template<typename T> static success_type<
      /* type = */ decltype(((*std::declval<T>()).*std::declval<MemFunc>())(
        std::declval<ArgsType>()...
      )),
      /* tag = */ tag_call_memfn_pointer_like
    > test(int) { return {}; }

    using type = decltype(test<Arg>(0));
  };

  // (nonstandard) Get the invoke result of pointer to member
  // function with the given arguments.
  template <typename... T>
  struct invoke_result_of_memfunc;  // Undefined

  template <typename Class, typename RetT, typename Arg, typename... ArgsType>
  struct invoke_result_of_memfunc<RetT Class::*, Arg, ArgsType...> {
    using MemberFunc = RetT Class::*;
    using ThisClass = remove_cvref_t<Arg>;

    using type = typename conditional_t<
      (std::is_same<Class, ThisClass>::value || std::is_base_of<Class, ThisClass>::value),
      invoke_result_of_memfunc_ref_like_helper<MemberFunc, Arg, ArgsType...>,
      invoke_result_of_memfunc_pointer_like_helper<MemberFunc, Arg, ArgsType...>
    >::type;
  };

  // (nonstandard) Get invoke result of normal function with the given arguments.
  template <typename Functor, typename... ArgsType>
  struct invoke_result_of_normal {
    template<typename> static failure_type test(...) { return {}; }
    template<typename T> static success_type<
      /* type = */ decltype(std::declval<T>()(std::declval<ArgsType>()...)),
      /* tag = */ tag_call_normal
    > test(int) { return {}; }

#if defined(_MSC_VER) && !defined(__clang__) && (EMBED_CXX_VERSION >= 202302L && \
    defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)

    // MSVC 19.44~19.51 workaround. When T is qualified with `volatile`, MSVC
    // only accepts `T::operator()(args...)` but not accepts `T{}(args...)`.
    // See <https://developercommunity.visualstudio.com/t/MSVC-C-compiler-rejects-static-operato/11177751>.
    template<typename T, typename U = remove_reference_t<T>> static success_type<
      /* type = */ decltype(U::operator()(std::declval<ArgsType>()...)),
      /* tag = */ tag_call_normal
    > test(long) { return {}; }

#endif // MSVC && C++ >= 23

    using type = decltype(test<Functor>(0));
  };

  // (nonstandard) Implement the `invoke_result`.
  template <bool, bool, typename Func, typename... Args>
  struct invoke_result_impl {
    using type = failure_type;
  };

  template <typename PointerToMemObj, typename Arg>
  struct invoke_result_impl<
    /* is_memfunc_ptr = */ false,
    /* is_memobj_ptr = */ true,
    PointerToMemObj, Arg
  > {
    using type = typename invoke_result_of_memobj<
      typename std::decay<PointerToMemObj>::type,
      unwrap_ref_wrapper_t<Arg>
    >::type;
  };

  template <typename PointerToMemFunc, typename Arg, typename... ArgsType>
  struct invoke_result_impl<
    /* is_memfunc_ptr = */ true,
    /* is_memobj_ptr = */ false,
    PointerToMemFunc, Arg, ArgsType...
  > {
    using type = typename invoke_result_of_memfunc<
      typename std::decay<PointerToMemFunc>::type,
      unwrap_ref_wrapper_t<Arg>, ArgsType...
    >::type;
  };

  template <typename NormalFunc, typename... ArgsType>
  struct invoke_result_impl<
    /* is_memfunc_ptr = */ false,
    /* is_memobj_ptr = */ false,
    NormalFunc, ArgsType...
  > {
    using type = typename invoke_result_of_normal<
      NormalFunc, ArgsType...
    >::type;
  };

  // Get the invoke result and invoke tag.
  // See <https://cppreference.com/w/cpp/types/result_of.html>.
  template <typename Func, typename... ArgsT>
  struct invoke_result : public invoke_result_impl<
    std::is_member_function_pointer<remove_reference_t<Func>>::value,
    std::is_member_object_pointer<remove_reference_t<Func>>::value,
    Func, ArgsT...
  >::type {};

  // (nonstandard) Check whether the INVOKE expression itself can throw.
  template <typename Tag, typename...>
  struct call_is_nothrow_impl {
    static constexpr bool value = false;
  };

  template <typename NormalFunc, typename... Args>
  struct call_is_nothrow_impl<tag_call_normal, NormalFunc, Args...> {
    template <typename T> static bool_constant<
      noexcept(std::declval<T>()(std::declval<Args>()...))
    > check_nothrow(int) { return {}; }

#if defined(_MSC_VER) && !defined(__clang__) && (EMBED_CXX_VERSION >= 202302L && \
    defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)

    // MSVC 19.44~19.51 workaround. When T is qualified with `volatile`, MSVC
    // only accepts `T::operator()(args...)` but not accepts `T{}(args...)`.
    // See <https://developercommunity.visualstudio.com/t/MSVC-C-compiler-rejects-static-operato/11177751>.
    template <typename T> static bool_constant<
      noexcept(remove_reference_t<T>::operator()(std::declval<Args>()...))
    > check_nothrow(long) { return {}; }

#endif // MSVC && C++ >= 23

    static constexpr bool value = decltype(check_nothrow<NormalFunc>(0))::value;
  };

  template <typename MemObj, typename Arg>
  struct call_is_nothrow_impl<tag_call_memobj_ref_like, MemObj, Arg> {
    using U = unwrap_ref_wrapper_t<Arg>;
    static constexpr bool value = noexcept(
      std::declval<U>().*std::declval<MemObj>());
  };

  template <typename MemObj, typename Arg>
  struct call_is_nothrow_impl<tag_call_memobj_pointer_like, MemObj, Arg> {
    static constexpr bool value = noexcept(
      (*std::declval<Arg>()).*std::declval<MemObj>());
  };

  template <typename Memfunc, typename Arg, typename... Args>
  struct call_is_nothrow_impl<
    tag_call_memfn_ref_like, Memfunc, Arg, Args...> {
    using U = unwrap_ref_wrapper_t<Arg>;
    static constexpr bool value = noexcept(
      (std::declval<U>().*std::declval<Memfunc>()) (std::declval<Args>()...));
  };

  template <typename Memfunc, typename Arg, typename... Args>
  struct call_is_nothrow_impl<
    tag_call_memfn_pointer_like, Memfunc, Arg, Args...> {
    static constexpr bool value = noexcept(
      ((*std::declval<Arg>()).*std::declval<Memfunc>()) (std::declval<Args>()...));
  };

  template <typename, typename Fn, typename... Args>
  struct call_is_nothrow_helper : std::false_type {};

  template <typename Fn, typename... Args>
  struct call_is_nothrow_helper<void_t<typename invoke_result<Fn, Args...>::tag>, Fn, Args...>
  : call_is_nothrow_impl<typename invoke_result<Fn, Args...>::tag, Fn, Args...>
  {};

  template <typename Callee, typename... Args>
  using call_is_nothrow = call_is_nothrow_helper<void, Callee, Args...>;

  // See <https://cppreference.com/w/cpp/types/reference_converts_from_temporary.html>.
  template <typename To, typename From>
  struct reference_converts_from_temporary
  : public bool_constant<
#if defined(__cpp_lib_reference_from_temporary) && __cpp_lib_reference_from_temporary >= 202202L
    std::reference_converts_from_temporary_v<To, From>
#elif EMBED_HAS_BUILTIN(__reference_converts_from_temporary)
    __reference_converts_from_temporary(To, From)
#else
    false // After research, there is no better fall-back scheme.
#endif
  > {};

  // (nonstandard) Helper for the is_invocable, is_nothrow_invocable, etc.
  template <typename, typename Res, typename Ret, bool RetVoid = std::is_void<Ret>::value>
  struct is_invocable_helper : public std::false_type
  { using nothrow = std::false_type; };

  template <typename Res, typename Ret>
  struct is_invocable_helper<void_t<typename Res::type>, Res, Ret, /* RetVoid = */ true>
  : public std::true_type
  { using nothrow = std::true_type; };

  template <typename Res, typename Ret>
  struct is_invocable_helper<void_t<typename Res::type>, Res, Ret, /* RetVoid = */ false> {
    using Res_t = typename Res::type;

    static Res_t result() noexcept { return {}; }

    // Use `T` as the return type to reject array and function types.
    // Use `remove_volatile_t` because volatile-qualified parameter types
    // are deprecated since C++20. ("-Wdeprecated-volatile" since Clang 21)
    // See <https://github.com/llvm/llvm-project/pull/234218>.
    template <typename T>
    static remove_volatile_t<T> try_receive(remove_volatile_t<T>) noexcept { return {}; }

    template <typename, typename T>
    struct receive_status : std::false_type { using nothrow = std::false_type; };

    template <typename T>
    struct receive_status<void_t<decltype(try_receive<T>(result()))>, T> {
      using type = bool_constant<!reference_converts_from_temporary<Ret, Res_t>::value>;
      using nothrow = bool_constant<noexcept(try_receive<T>(result())) && type::value>;
    };

    using type = typename receive_status<void, Ret>::type;
    using nothrow = typename receive_status<void, Ret>::nothrow;
  };

  // See <https://cppreference.com/w/cpp/types/is_invocable.html>.
  // The semantics of `INVOKE` and `INVOKE<R>` have been updated
  // to add judgement for dangling based on P2255R2.
  template <typename Ret, typename Func, typename... Args>
  struct is_invocable_r : public bool_constant<
    is_invocable_helper<void, invoke_result<Func, Args...>, Ret>::type::value
  > {};

  template <typename Ret, typename Func, typename... Args>
  struct is_nothrow_invocable_r : public bool_constant<
    call_is_nothrow<Func, Args...>::value
    && is_invocable_helper<void, invoke_result<Func, Args...>, Ret>::nothrow::value
  > {};

  /// @fn invoke_impl
  // (nonstandard) Distribute the call of callable objects, including normal
  // functions, pointer to member functions, and pointer to member objects
  // (distinguish reference-like/pointer-like class object callers).

  // Invokes the callable object directly with the given arguments.
  // Used for free function, static member function, and functors (classes that overload operator()).
  template <typename RetT, typename Func, typename... Args>
  EMBED_CXX14_CONSTEXPR RetT
  invoke_impl(tag_call_normal, Func&& fn, Args&&... args)
    noexcept(is_nothrow_invocable_r<RetT, Func, Args...>::value)
  { return std::forward<Func>(fn)(std::forward<Args>(args)...); }

  // Invokes the pointer to member object by the given "reference" of class object.
  // Note: The `std::reference_wrapper` is also regarded as "reference".
  template <typename RetT, typename MemObj, typename Arg>
  EMBED_CXX14_CONSTEXPR RetT
  invoke_impl(tag_call_memobj_ref_like, MemObj&& obj, Arg&& arg)
    noexcept(is_nothrow_invocable_r<RetT, MemObj, Arg>::value)
  { return unwrap_ref_fwd<Arg>(arg).*std::forward<MemObj>(obj); }

  // Invokes the pointer to member object by the given "pointer" of class object.
  // Note: The `std::unique_ptr`, `std::shared_ptr` are also regarded as "pointer".
  template <typename RetT, typename MemObj, typename Arg>
  EMBED_CXX14_CONSTEXPR RetT
  invoke_impl(tag_call_memobj_pointer_like, MemObj&& obj, Arg&& arg)
    noexcept(is_nothrow_invocable_r<RetT, MemObj, Arg>::value)
  { return (*std::forward<Arg>(arg)).*std::forward<MemObj>(obj); }

  // Invokes the pointer to member function by the given "reference" of class object.
  // Note: The `std::reference_wrapper` is also regarded as "reference".
  template <typename RetT, typename MemFunc, typename Arg, typename... ArgsType>
  EMBED_CXX14_CONSTEXPR RetT
  invoke_impl(tag_call_memfn_ref_like, MemFunc&& memfn, Arg&& arg, ArgsType&&... args)
  noexcept(is_nothrow_invocable_r<RetT, MemFunc, Arg, ArgsType...>::value) {
    return (unwrap_ref_fwd<Arg>(arg).*std::forward<MemFunc>(memfn))(
      std::forward<ArgsType>(args)...
    );
  }

  // Invokes the pointer to member function by the given "pointer" of class object.
  // Note: The `std::unique_ptr`, `std::shared_ptr` are also regarded as "pointer".
  template <typename RetT, typename MemFunc, typename Arg, typename... ArgsType>
  EMBED_CXX14_CONSTEXPR RetT
  invoke_impl(tag_call_memfn_pointer_like, MemFunc&& memfn, Arg&& arg, ArgsType&&... args)
  noexcept(is_nothrow_invocable_r<RetT, MemFunc, Arg, ArgsType...>::value) {
    return ((*std::forward<Arg>(arg)).*std::forward<MemFunc>(memfn))(
      std::forward<ArgsType>(args)...
    );
  }

  // Implement INVOKE (`invoke`) and INVOKE<R> (`invoke_r`) semantics.
  // See <https://cppreference.com/w/cpp/utility/functional/invoke.html>.

  EMBED_TEMPLATE(typename Ret, typename Callee, typename... Args)
    EMBED_REQUIRES(
      is_invocable_r<Ret, Callee, Args...>::value
      && std::is_void<Ret>::value
    ) // requires the `Callee` to be invocable while `Ret` is `void`
  EMBED_CXX14_CONSTEXPR void invoke_r(Callee&& fn, Args&&... args)
    noexcept(is_nothrow_invocable_r<Ret, Callee, Args...>::value)
  {
    using invoke_t  = typename invoke_result<Callee, Args...>::type;
    using tag_t     = typename invoke_result<Callee, Args...>::tag;

    // The `Ret` is void, so there is no return.
    invoke_impl<invoke_t>(tag_t{}, std::forward<Callee>(fn),
      std::forward<Args>(args)...);
  }

  EMBED_TEMPLATE(typename Ret, typename Callee, typename... Args)
    EMBED_REQUIRES(
      is_invocable_r<Ret, Callee, Args...>::value
      && (!std::is_void<Ret>::value)
    ) // requires the `Callee` to be invocable while `Ret` is NOT `void`
  EMBED_CXX14_CONSTEXPR Ret invoke_r(Callee&& fn, Args&&... args)
    noexcept(is_nothrow_invocable_r<Ret, Callee, Args...>::value)
  {
    using invoke_t  = typename invoke_result<Callee, Args...>::type;
    using tag_t     = typename invoke_result<Callee, Args...>::tag;

    return invoke_impl<invoke_t>(tag_t{}, std::forward<Callee>(fn),
      std::forward<Args>(args)...);
  }

  template <typename Callee, typename... Args,
    typename Result = invoke_result<Callee, Args...>,
    typename Ret = typename Result::type,
    typename Tag = typename Result::tag>
  EMBED_CXX14_CONSTEXPR Ret invoke(Callee&& fn, Args&&... args)
    noexcept(is_nothrow_invocable_r<Ret, Callee, Args...>::value)
  {
    return invoke_impl<Ret>(Tag{}, std::forward<Callee>(fn),
      std::forward<Args>(args)...);
  }

  // [ptr.launder]
  template <typename T>
  EMBED_NODISCARD EMBED_INLINE T* launder(T* ptr) noexcept {
#if defined(__cpp_lib_launder) && __cpp_lib_launder >= 201606L
    return std::launder(ptr);
#elif EMBED_HAS_BUILTIN(__builtin_launder) || (defined(__GNUC__) && __GNUC__ >= 7)
    // `__builtin_launder` in MSVC is only accessible since C++17.
    return __builtin_launder(ptr);
#elif defined(__GNUC__) || defined(__clang__)
    __asm__("": "+r"(ptr)); // Cannot use `__asm__` in `constexpr` function.
    return ptr;
#else
# if defined(_MSC_VER) && !defined(__clang__)
#  pragma message("WARNING: `launder` is not implemented for this environment.")
# else
#  warning "`launder` is not implemented for this environment."
# endif
    return ptr;
#endif
  }

} // end namespace cxx

  template <std::size_t BufferSize, std::size_t Alignment, typename Config, typename Signature>
  class EMBED_DETAIL_FORCE_EBO function;

/// @brief Here are some self-defined traits.
inline namespace fn_traits {

  // The value is always false.
  template <typename... Args>
  struct always_false { static constexpr bool value = false; };

  template <typename T, typename Arg>
  using is_non_trivially_constructible = bool_constant<
    std::is_constructible<T, Arg>::value
    && !std::is_trivially_constructible<T, Arg>::value
  >;

  template <typename T, typename Arg>
  using is_implicit_constructible = std::is_convertible<Arg, T>;

  template <typename T>
  using has_non_trivial_copy_constructor = bool_constant<
    is_non_trivially_constructible<T, T&>::value
    || is_non_trivially_constructible<T, T const&>::value
    || std::is_constructible<T, T volatile&>::value
    || std::is_constructible<T, T const volatile&>::value
  >;

  template <typename T>
  using has_non_trivial_move_constructor = bool_constant<
    is_non_trivially_constructible<T, T&&>::value
    || is_non_trivially_constructible<T, T const&&>::value
    || std::is_constructible<T, T volatile&&>::value
    || std::is_constructible<T, T const volatile&&>::value
  >;

  // `const T&` and other cv-qualified parameters are also implicitly checked.
  template <typename T>
  using has_implicit_copy_or_move_constructor = bool_constant<
    is_implicit_constructible<T, T&>::value || is_implicit_constructible<T, T&&>::value
  >;

  // A type is considered non-trivial for the purposes of calls in Itanium C++ ABI if:
  // * it has a non-trivial copy constructor, move constructor, or destructor, or
  // * all of its copy and move constructors are deleted.
  // See <https://itanium-cxx-abi.github.io/cxx-abi/abi.html#non-trivial-parameters>
  // and <https://itanium-cxx-abi.github.io/cxx-abi/abi.html#non-trivial>.
  //
  // Non-conforming: We treat explicit and non-public copy/move constructors as deleted
  // here because the trivial-for-calls `T` takes the place of the `T&&` in `m_invoker`,
  // which leads to a copy or move that cannot be optimized by copy/move elision.
  //
  // Preconditions: `T` is complete type, is NOT reference type, and is NOT scalar type. 
  template <typename T>
  struct is_itanium_trivial_for_calls : public bool_constant<
    std::is_trivially_destructible<T>::value
    && !has_non_trivial_copy_constructor<T>::value
    && !has_non_trivial_move_constructor<T>::value
    // Explicit copy and move constructors are excluded in argument passing because:
    // 1. Argument passing is a kind of copy-initialization;
    // 2. The candidate functions for it are all the converting constructors of that class;
    // 3. A constructor declared with explicit is not a converting constructor.
    && has_implicit_copy_or_move_constructor<T>::value
  > {};

  // TODO: It is not accurate to use `is_itanium_trivial_for_calls` here.
  //       We won't implement this trait alone until there is sufficient
  //       evidence to prove that the benefits will be considerable.
  // A type is considered trivial for the purposes of calls in MSVC C++ ABI if:
  // * it has at least one non-deleted, eligible, trivial copy constructor, and
  // * it has trivial destructor or its size <= 8 bytes (<= 16 bytes in AArch64).
  template <typename T>
  using is_msvc_trivial_for_calls = is_itanium_trivial_for_calls<T>;

  // std::is_trivial is deprecated in C++26. But we need it.
  template <typename T>
  struct is_traditional_trivial : public bool_constant<
    std::is_trivially_default_constructible<T>::value
    && std::is_trivially_copyable<T>::value
  > {};

  // Check self.
  template <typename A, typename B>
  using is_self = std::is_same<remove_cvref_t<A>, remove_cvref_t<B>>;

  // Configuration parameter package.
  template <
    bool IsCopyable,
    bool IsView,
    bool IsThrowing,
    bool AssertObjectNoThrow
  >
  struct config_package {
    // Whether the function wrapper is copyable.
    static constexpr bool isCopyable = IsCopyable;
    // Whether the function wrapper is actually a non-owning wrapper.
    static constexpr bool isView = IsView;
    // Whether the function wrapper throws `std::bad_function_call`
    // when it is called in an empty state.
    static constexpr bool isThrowing = IsThrowing;
    // Whether the owning function wrapper additionally asserts that
    // the copy constructor and move constructor are noexcept.
    static constexpr bool assertNoThrow = AssertObjectNoThrow;
  };

  // Uses empty class as the package of arguments.
  template <typename... Args>
  struct args_package {};

  // Unwrap the function signature.
  template <typename T>
  struct unwrap_signature {
    static constexpr bool isSignature = false;
    using ret   = void;
    using args  = args_package<>;
    using pure_sig = void();
    using pure_sig_noex = void();
    static constexpr bool hasConst = false;
    static constexpr bool hasVolatile = false;
    static constexpr bool hasRRef = false;
    static constexpr bool hasLRef = false;
    static constexpr bool isNoexcept = false;

    template <typename U>
    using add_cv_like = U;
    template <typename U>
    using add_cvref_like = U;
  };

#define EMBED_DETAIL_UNWRAP_SIGNATURE_DEFINE(C, V, REF, NOEXCEPT)             \
  template <typename Ret, typename... Args>                                   \
  struct unwrap_signature<Ret(Args...) C V REF NOEXCEPT> {                    \
  private:                                                                    \
    using is_ = std::false_type;                                              \
    using is_noexcept = std::true_type;                                       \
  public:                                                                     \
    static constexpr bool isSignature = true;                                 \
    using ret   = Ret;                                                        \
    using args  = args_package<Args...>;                                      \
    using pure_sig = Ret(Args...);                                            \
    using pure_sig_noex = Ret(Args...) NOEXCEPT;                              \
    static constexpr bool hasConst = std::is_const<int C>::value;             \
    static constexpr bool hasVolatile = std::is_volatile<int V>::value;       \
    static constexpr bool hasRRef = std::is_rvalue_reference<int REF>::value; \
    static constexpr bool hasLRef = std::is_lvalue_reference<int REF>::value; \
    static constexpr bool isNoexcept = is_ ## NOEXCEPT::value;                \
                                                                              \
    template <typename T>                                                     \
    using add_cv_like = T C V;                                                \
    template <typename T>                                                     \
    using add_cvref_like = T C V REF;                                         \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_UNWRAP_SIGNATURE_DEFINE)

#undef EMBED_DETAIL_UNWRAP_SIGNATURE_DEFINE

  // Implement the "is_ebd_fn" trait.
  template <typename T>
  struct is_ebd_fn_impl : public std::false_type {
    using signature = void;
    using config = void;
  };

  template <std::size_t Buf, std::size_t Align, typename Cfg, typename Sig>
  struct is_ebd_fn_impl<function<Buf, Align, Cfg, Sig>>
  : public bool_constant<unwrap_signature<Sig>::isSignature> {
    using signature = Sig;
    using config = Cfg;
  };

  // Check whether the type is `ebd::detail::function` or not.
  template <typename T>
  using is_ebd_fn = is_ebd_fn_impl<remove_cvref_t<T>>;

  inline void report_empty_call() noexcept
  { EMBED_DETAIL_FAIL_MESSAGE("Empty function has been called!"); }

  // Throw std::bad_function_call or just call std::terminate().
  EMBED_TEMPLATE(bool IsThrowing)
    EMBED_REQUIRES((!IsThrowing))
  [[noreturn]] void throw_or_terminate() noexcept {
    report_empty_call();
    std::terminate();
  }

  EMBED_TEMPLATE(bool IsThrowing)
    EMBED_REQUIRES(IsThrowing)
  [[noreturn]] void throw_or_terminate() {
    report_empty_call();
#if !EMBED_CXX_ENABLE_EXCEPTION || !__STDC_HOSTED__
    std::terminate();
#else
    throw std::bad_function_call{};
#endif
  }

  // Check whether the callable object is function pointer or not.
  template <typename T>
  struct is_function_ptr : public std::is_function<
    typename std::remove_pointer<T>::type
  > {};

  // Check to store origin type or not (store the pointer).
  template <typename T, bool IsView,
    typename DecT = decay_t<T>,
    bool IsStoredOrigin = IsView ? is_function_ptr<DecT>::value : true
  >
  struct is_stored_origin
  : public bool_constant<IsStoredOrigin> {
    static constexpr bool isTrivial = is_traditional_trivial<DecT>::value;
    static_assert(!IsView || !IsStoredOrigin || isTrivial,
      EMBED_DETAIL_REPORT_IE(
        "Stored origin type in non-owning mode must be trivially"
        " copyable/destructible. Here Functor is stored originally,"
        " but it is NOT trivial."));
  };

  // [func.wrap.move.ctor]/1
  template <typename Signature, typename Fn, typename Ret, typename ArgsPackage>
  struct is_callable_from_pkg;

  template <typename Signature, typename Fn, typename Ret, typename... Args>
  struct is_callable_from_pkg<Signature, Fn, Ret, args_package<Args...>> {
    using unwrap_sig  = unwrap_signature<Signature>;
    using f_cv        = typename unwrap_sig::template add_cv_like<Fn>;
    using f_cvref     = typename unwrap_sig::template add_cvref_like<Fn>;
    using f_inv_quals = conditional_t<unwrap_sig::hasRRef, f_cv&&, f_cv&>;

    static constexpr bool value = unwrap_sig::isNoexcept
      ? is_nothrow_invocable_r<Ret, f_cvref, Args...>::value
        && is_nothrow_invocable_r<Ret, f_inv_quals, Args...>::value
      : is_invocable_r<Ret, f_cvref, Args...>::value
        && is_invocable_r<Ret, f_inv_quals, Args...>::value;
  };

  // Check the `Fn` is callable with given arguments.
  // [func.wrap.move.ctor]/1
  template <typename Fn, typename Signature>
  struct is_callable_from_impl {
    using unwrap_sig = unwrap_signature<Signature>;
    using ret       = typename unwrap_sig::ret;
    using args_pack = typename unwrap_sig::args;

    static constexpr bool value =
      is_callable_from_pkg<Signature, Fn, ret, args_pack>::value;
  };

  // Check the `Config` convertible.
  template <typename CfgTo, typename CfgFrom>
  struct is_config_convertible {
    static constexpr bool value =
      CfgTo::isCopyable <= CfgFrom::isCopyable // Copyable to Move-only is OK.
      && CfgTo::isView == CfgFrom::isView
      && CfgTo::isThrowing == CfgFrom::isThrowing
      && CfgTo::assertNoThrow <= CfgFrom::assertNoThrow; // Assert to non-assert is OK.
  };

#if defined(__cpp_lib_reflection) && __cpp_lib_reflection >= 202506L
  // Use template parameter `Val` to avoid violating ODR.
  template <typename T, bool Val = std::meta::is_complete_type(^^T)>
  consteval bool is_complete_here() noexcept { return Val; }
#else
  template <typename T>
  constexpr bool is_complete_here_impl(...) noexcept {
    return std::is_reference<T>::value || std::is_function<T>::value;
  }

  // Do not replace this overload set with a concept: `sizeof(T)` is invalid for
  // an incomplete `T`, so identical atomic constraints with the same template
  // arguments can be satisfied differently at different points in the program;
  // such a program is ill-formed, no diagnostic required ([temp.constr.atomic]/3).
  // See <https://eel.is/c++draft/temp.constr#atomic-3.sentence-5>
  // and <https://eel.is/c++draft/ifndr:temp.constr.atomic.sat.result.diff>.
  template <typename T, typename = enable_if_t<sizeof(T) && std::is_object<T>::value>>
  constexpr bool is_complete_here_impl(int) noexcept { return true; }

  // Use template parameter `Val` to avoid violating ODR.
  template <typename T, bool Val = is_complete_here_impl<T>(0)>
  constexpr bool is_complete_here() noexcept { return Val; }
#endif

  // MSVC 19.21 and earlier have a bug when using `sizeof(T) <= sizeof(void*)`
  // in `conditional_t`. To work around this issue and facilitate targeted
  // optimization for each platform, we create `is_register_passable`.
  template <typename T, typename = void, bool IsScalar = std::is_scalar<T>::value>
  struct is_register_passable {
    static_assert(!IsScalar, EMBED_DETAIL_REPORT_IE("IsScalar should be false here"));
    static constexpr std::size_t obj_size = sizeof(T);

#if defined(_MSC_VER) && defined(_WIN64)
# if defined(_M_X64) && !defined(_M_ARM64EC)
    // See <https://learn.microsoft.com/en-us/cpp/preprocessor/predefined-macros?view=msvc-170>
    // and <https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention?view=msvc-180#parameter-passing>.
    static_assert(sizeof(void*) == 8, EMBED_DETAIL_REPORT_IE("sizeof(void*) != 8 in Windows x64."));
    static constexpr bool size_is_ok = obj_size == 1 || obj_size == 2 || obj_size == 4 || obj_size == 8;
# else // ^^^ x86_64 / aarch64 vvv
    // See <https://learn.microsoft.com/en-us/cpp/build/arm64-windows-abi-conventions?view=msvc-180>.
    static constexpr bool size_is_ok = obj_size <= 2 * sizeof(void*);
# endif
    static constexpr bool value = is_msvc_trivial_for_calls<T>::value && size_is_ok;
#else // ^^^ MSVC C++ ABI / Itanium C++ ABI vvv
    static constexpr bool size_is_ok = obj_size <= 2 * sizeof(void*);
    static constexpr bool value = is_itanium_trivial_for_calls<T>::value && size_is_ok;
#endif
  };

  // Reference types are sure to be register-passable.
  // Avoid triggering hard error by `sizeof(T&)` or `sizeof(T&&)` when T is an incomplete type.
  template <typename T> struct is_register_passable<T&, void, false> : std::true_type {};
  template <typename T> struct is_register_passable<T&&, void, false> : std::true_type {};

  // Scalar types are sure to be register-passable.
  template <typename T> struct is_register_passable<T, void, /*IsScalar=*/true> : std::true_type {};

  // Avoid triggering repeated error messages caused by incompleteness.
  // According to [temp.point]/7, this specialization should only be used in error situations.
  template <typename T, bool IsScalar> // use `enable_if_t` as MSVC workaround
  struct is_register_passable<T, enable_if_t<!is_complete_here<T>()>, IsScalar>
  : std::false_type {};

  // Used to choose either perfect forwarding or pass-by-value.
  // Pass-by-value is faster for scalar types because they can
  // be passed by the register rather than the stack.
#if !defined(EMBED_FN_CONFIG_DISABLE_SMART_FORWARD)
  template <typename T>
  using smart_forward_t = // vvv MSVC 19.10~19.14 workaround: avoid using `conditional_t`.
    typename std::conditional<is_register_passable<T>::value, T, T&&>::type;
#else
  template <typename T>
  using smart_forward_t = T&&;
#endif

  // If `IsRef` and `CanMove` both equal to false, `T` is register-passable but
  // is not implicit MoveConstructible. So foward it as `T&` instead of `T&&`.
  template <typename T,
    typename Fwd = smart_forward_t<T>,
    bool CanMove = is_implicit_constructible<Fwd, Fwd&&>::value,
    bool IsRef = std::is_reference<Fwd>::value,
    typename Ret = conditional_t<IsRef || CanMove, T&&, T&>>
  EMBED_DETAIL_MSVC_INTRINSIC EMBED_INLINE constexpr
  Ret smart_fwd(remove_reference_t<T>& obj) noexcept {
    return static_cast<Ret>(obj);
  }

  // Check whether the parameters of invoker (`smart_forward_t<Args>...`) are same.
  template <typename T, typename U, bool = true>
  struct has_same_invoker_params : std::false_type {};

  template <>
  struct has_same_invoker_params<args_package<>, args_package<>, true>
  : std::true_type {};

  template <typename T, typename... Ts, typename U, typename... Us>
  struct has_same_invoker_params<args_package<T, Ts...>, args_package<U, Us...>, true>
  : bool_constant<
    std::is_same<smart_forward_t<T>, smart_forward_t<U>>::value
    && has_same_invoker_params<args_package<Ts...>, args_package<Us...>,
      sizeof...(Ts) == sizeof...(Us)>::value
  > {};

  // Implement `is_convertible_from_specialization`.
  template <typename To, typename From>
  struct is_convertible_from_specialization_impl : public std::false_type {};

  template <std::size_t BufTo, std::size_t AlignTo, typename CfgTo, typename SigTo,
    std::size_t BufFrom, std::size_t AlignFrom, typename CfgFrom, typename SigFrom>
  struct is_convertible_from_specialization_impl<
    function<BufTo, AlignTo, CfgTo, SigTo>, function<BufFrom, AlignFrom, CfgFrom, SigFrom>
  > {
    // Get the unwrap trait.
    using unwrap_to   = unwrap_signature<SigTo>;
    using unwrap_from = unwrap_signature<SigFrom>;

    // Get the return type and arguments package.
    using sig_to_ret    = typename unwrap_to::ret;
    using sig_from_ret  = typename unwrap_from::ret;
    using sig_to_args   = typename unwrap_to::args;
    using sig_from_args = typename unwrap_from::args;

    // Check the return type of `From` and `To` are same and argument types are "similar".
    static constexpr bool sig_ret_ok = std::is_same<sig_to_ret, sig_from_ret>::value;
    static constexpr bool sig_args_ok = has_same_invoker_params<sig_to_args, sig_from_args>::value;

    // Check the buffer size of `To` is bigger `From` or equals.
    static constexpr bool buf_ok = BufTo >= BufFrom;

    // Check the alignment is ok.
    static constexpr bool align_ok = AlignTo >= AlignFrom;

    // Check the Configuration.
    static constexpr bool cfg_ok = is_config_convertible<CfgTo, CfgFrom>::value;

    // In view mode, the requires is special.
    // See <https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2026/p3961r1.html>.
    static constexpr bool noexcept_qualifier_ok = unwrap_to::isNoexcept == unwrap_from::isNoexcept
      || (CfgTo::isView && CfgFrom::isView && unwrap_to::isNoexcept < unwrap_from::isNoexcept);

    static constexpr bool qualifier_ok =
      // The `const` and `noexcept` checks in the Non-owning context have certain peculiarities.
      noexcept_qualifier_ok && unwrap_to::hasConst <= unwrap_from::hasConst
      && is_callable_from_impl<function<BufFrom, AlignFrom, CfgFrom, SigFrom>, SigTo>::value;

    static constexpr bool value =
      buf_ok && cfg_ok && sig_ret_ok && sig_args_ok && qualifier_ok && align_ok;
  };

  // If the `From` type can be converted to the `To` type, then the value is `true`.
  template <typename To, typename From>
  struct is_convertible_from_specialization : public bool_constant<
    is_convertible_from_specialization_impl<To, From>::value
  >::type {};

  template <typename Fn, typename Cfg, typename Erasure, typename DecFn = decay_t<Fn>>
  struct buffer_size_is_enough : bool_constant<
    !is_stored_origin<DecFn, Cfg::isView>::value || sizeof(DecFn) <= sizeof(Erasure)
  > {};

  template <typename Fn, typename Cfg, typename Erasure, typename DecFn = decay_t<Fn>>
  struct buffer_alignment_is_enough : bool_constant<
    // In MSVC, sizeof(pointer-to-member) % alignof(pointer-to-member) != 0
    !is_stored_origin<DecFn, Cfg::isView>::value || alignof(DecFn) <= alignof(Erasure)
  > {};

  /// @brief Undefined class.
  /// @e EMBED_DETAIL_VIRTUAL_INHERITANCE - This macro is used to inform the MSVC
  /// compiler that this is a declaration of a virtual inheritance class, in order
  /// to obtain the theoretically maximum size of "pointers to member functions".
  class EMBED_DETAIL_VIRTUAL_INHERITANCE UndefinedClass;

  // The default buffer size. Usually is 2 * sizeof(void*).
  struct default_values {
    struct owning {
      static constexpr std::size_t buffer_size = sizeof(void(UndefinedClass::*)());

      // The alignment for owning wrappers (ebd::fn, ebd::unique_fn, ebd::classic_fn).
      // Using alignof(std::max_align_t) ensures that objects with the maximum
      // fundamental alignment can be stored in the internal buffer.
      static constexpr std::size_t alignment = alignof(std::max_align_t);
    };

    struct non_owning {
      // The buffer size for ebd::fn_ref. Stop supporting pointer-to-members.
      static constexpr std::size_t buffer_size = sizeof(void(*)());

      // The alignment for non-owning wrapper (ebd::fn_ref).
      static constexpr std::size_t alignment = alignof(void(*)());
    };
  };

  // Get aligned size. Rounds up to the nearest Alignment size.
  template <std::size_t Alignment>
  constexpr std::size_t get_aligned_size(std::size_t size) {
    static_assert(Alignment >= alignof(void(*)()),
      "The alignment must be greater than or equal to `alignof(void(*)())`.");
    static_assert((Alignment & (Alignment-1)) == 0, "The alignment must be a power of two.");
    return size == 0 ? Alignment : (((size - 1) / Alignment) + 1) * Alignment;
  }

  // Check whether throwing operations are acceptable.
  template <bool IsView, bool AssertNothrow, typename Functor, typename DecFn = decay_t<Functor>>
  struct lifetime_throw_is_ok : std::is_nothrow_destructible<DecFn> {};

  template <bool AssertNothrow, typename Functor, typename DecFn>
  struct lifetime_throw_is_ok</*IsView=*/true, AssertNothrow, Functor, DecFn> : std::true_type {};

  template <typename Functor, typename DecFn>
  struct lifetime_throw_is_ok</*IsView=*/false, /*AssertNothrow=*/true, Functor, DecFn>
  : bool_constant<
    std::is_nothrow_destructible<DecFn>::value
    && (std::is_nothrow_copy_constructible<DecFn>::value || !std::is_copy_constructible<DecFn>::value)
    && (std::is_nothrow_move_constructible<DecFn>::value || !std::is_move_constructible<DecFn>::value)
  > {};

  // Utility struct to check if a callable object is not empty.
  struct check_not_empty {
    template <typename T>
    static constexpr bool not_empty(T* f) noexcept { return f != nullptr; }
    template <typename Class, typename T>
    static constexpr bool not_empty(T Class::* f) noexcept { return f != nullptr; }
    template <typename T>
    static constexpr bool not_empty(const T&) noexcept { return true; }

    EMBED_TEMPLATE(std::size_t Buf, std::size_t Align, typename Cfg, typename Sig)
      EMBED_REQUIRES((!Cfg::isView)) // OWNING
    EMBED_CXX14_CONSTEXPR static bool
    not_empty(const function<Buf, Align, Cfg, Sig>& f) noexcept
    { return !f.is_empty(); }

#if __STDC_HOSTED__

    template <typename Sig>
    static bool not_empty(const std::function<Sig>& f) noexcept
    { return static_cast<bool>(f); }

#endif // __STDC_HOSTED__

#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L

    template <typename Sig>
    static bool not_empty(const std::move_only_function<Sig>& f) noexcept
    { return static_cast<bool>(f); }

#endif // ^^^ __cpp_lib_move_only_function >= 202110L

#if defined(__cpp_lib_copyable_function) && __cpp_lib_copyable_function >= 202306L

    template <typename Sig>
    static bool not_empty(const std::copyable_function<Sig>& f) noexcept
    { return static_cast<bool>(f); }

#endif // ^^^ __cpp_lib_copyable_function >= 202306L

#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L

    template <auto Val, typename T>
    static constexpr bool not_empty(const std::constant_wrapper<Val, T>&) noexcept {
      // `std::constant_wrapper<Val, T>::value` does not equal to `Val` before P4206R0.
      // [const.wrap.class]/2 `is_same_v<T, value_type>` should be true.
      if constexpr (std::is_pointer_v<T> || std::is_member_pointer_v<T>) {
        return std::constant_wrapper<Val, T>::value != nullptr;
      } else {
        return true;
      }
    }

#endif // __cpp_lib_constant_wrapper >= 202603L

  };

  // Trait to check if a functor's copy/move capabilities match the configuration.
  template <typename Functor, typename Config,
    bool IsView = Config::isView, typename DecFunctor = decay_t<Functor>>
  struct copyable_and_movable_are_ok : std::true_type {};

  template <typename Functor, typename Config, typename DecFunctor>
  struct copyable_and_movable_are_ok<Functor, Config, /*IsView=*/false, DecFunctor> {
    static constexpr bool copy_ok = std::is_copy_constructible<DecFunctor>::value;
    static constexpr bool move_ok = std::is_move_constructible<DecFunctor>::value;
    static constexpr bool value = Config::isCopyable ? copy_ok : move_ok;
  };

  // `true` if the operator() is overloaded only once.
  template <typename Functor, typename = void>
  struct is_unique_callable : public std::false_type {};

  template <typename Functor>
  struct is_unique_callable<
    Functor, void_t<decltype(&Functor::operator())>>
  : public std::true_type {};

  // Check statically callable functor. ([func.wrap.func.con]/16.2 Static operator())
#if (EMBED_CXX_VERSION >= 202302L && \
    defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)
  template <typename Fn, typename... Args>
  struct is_statically_callable : bool_constant<
    requires (Args&&... args) { Fn::operator()(std::forward<Args>(args)...); }
  > {};
#else // ^^^ C++ >= 23 / C++ <= 20 vvv
  template <typename Fn, typename... Args>
  struct is_statically_callable : std::false_type {};
#endif

  // Trait to add qualifiers (const, volatile, &, &&, noexcept) to a function
  // signature by mapping a `This` type and a base signature to a qualified function type.
  template <typename This, typename Signature>
  struct add_qualifier_like;

#define EMBED_DETAIL_ADD_QUALIFIER_WITH_THIS_DEFINE(C, V, REF, NOEXCEPT)    \
  template <typename This, typename Ret, typename... Args>                  \
  struct add_qualifier_like<This C V REF, Ret(Args...) NOEXCEPT> {          \
    /* Non-ref parameter means that only one copy of the object is used. */ \
    using type = conditional_t<std::is_reference<int REF>::value,           \
      Ret(Args...) C V REF NOEXCEPT, Ret(Args...) const V REF NOEXCEPT>;    \
    using no_ref_type = conditional_t<std::is_reference<int REF>::value,    \
      Ret(Args...) C V NOEXCEPT, Ret(Args...) const V NOEXCEPT>;            \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_ADD_QUALIFIER_WITH_THIS_DEFINE)

#undef EMBED_DETAIL_ADD_QUALIFIER_WITH_THIS_DEFINE

  // Implement the `get_unique_signature`.
  template <typename Fn, typename T, typename = void>
  struct get_unique_signature_impl {
    static_assert(always_false<T>::value,
      "T must be a function pointer or pointer to member function.");
  };

#define EMBED_DETAIL_GET_UNIQUE_SIGNATURE_IMPL_DEFINE(C, V, REF, NOEXCEPT)        \
  template <typename Fn, typename Class, typename Ret, typename... Args>          \
  struct get_unique_signature_impl<Fn, Ret(Class::*)(Args...) C V REF NOEXCEPT> { \
    using type = Ret(Args...) C V REF NOEXCEPT;                                   \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_GET_UNIQUE_SIGNATURE_IMPL_DEFINE)

#undef EMBED_DETAIL_GET_UNIQUE_SIGNATURE_IMPL_DEFINE

#if (EMBED_CXX_VERSION >= 202302L && \
    defined(__cpp_explicit_this_parameter) && __cpp_explicit_this_parameter >= 202110L)

  // [dcl.fct]/6 Deducing this.
  // See <https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2021/p0847r7.html>.

  // `true` if the operator() of Fn is deducing this.
  template <typename Fn, typename This, typename Sig, typename... Args>
  concept deducing_this_call =
    // Functors with static operator() with default argument should be ruled out.
    (!is_statically_callable<Fn, This, Args...>::value)
    && requires (Fn f, Args&&... args) {
      static_cast<typename unwrap_signature<
        typename add_qualifier_like<This, Sig>::type
      >::template add_cvref_like<Fn>>(f)(std::forward<Args>(args)...);
    };

  // noexcept(false)
  template <typename Fn, typename This, typename Ret, typename... Args>
    requires deducing_this_call<Fn, This, Ret(Args...), Args...>
  struct get_unique_signature_impl<Fn, Ret(*)(This, Args...)>
  : public add_qualifier_like<This, Ret(Args...)> {};

  // noexcept(true)
  template <typename Fn, typename This, typename Ret, typename... Args>
    requires deducing_this_call<Fn, This, Ret(Args...) noexcept, Args...>
  struct get_unique_signature_impl<Fn, Ret(*)(This, Args...) noexcept>
  : public add_qualifier_like<This, Ret(Args...) noexcept> {};

#endif // C++ >= 23

#if (EMBED_CXX_VERSION >= 202302L && \
    defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)

  // [func.wrap.func.con]/16.2 Static operator().
  // See <https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/p1169r4.html>.

  // noexcept(false)
  template <typename Fn, typename Ret, typename... Args>
    requires is_statically_callable<Fn, Args...>::value
  struct get_unique_signature_impl<Fn, Ret(*)(Args...)> {
    using type = Ret(Args...) const;
  };

  // noexcept(true)
  template <typename Fn, typename Ret, typename... Args>
    requires is_statically_callable<Fn, Args...>::value
  struct get_unique_signature_impl<Fn, Ret(*)(Args...) noexcept> {
    using type = Ret(Args...) const noexcept;
  };

#endif // C++ >= 23

  // Get the signature of unique callable class.
  template <typename Functor,
    bool Unique = is_unique_callable<Functor>::value>
  struct get_unique_signature {
    using type = void;
  };

  template <typename Functor>
  struct get_unique_signature<Functor, /* Unique = */ true> {
    using impl_t = get_unique_signature_impl<Functor, decltype(&Functor::operator())>;
    using type = typename impl_t::type;
  };

  template <typename T>
  using get_unique_signature_t = typename get_unique_signature<T>::type;

  // Get class parameter type with qualifier.
  template <typename With, typename T,
    bool IsClass = std::is_class<remove_cvref_t<T>>::value /* false */>
  struct get_qualified_with {
    using type = void;
  };

  template <typename With, typename T>
  struct get_qualified_with<With, T, /* IsClass = */ true> {
    using type = conditional_t<
      std::is_rvalue_reference<With>::value,
      remove_reference_t<T>&&, remove_reference_t<T>&
    >;
  };

  template <typename With, typename T>
  using get_qualified_with_t = typename get_qualified_with<With, T>::type;

  // Implement the `get_member_fn_type`.
  template <typename Class, typename Signature,
    bool IsLRef, bool IsRRef,
    bool IsClass = std::is_class<remove_cvref_t<Class>>::value
  >
  struct get_member_fn_type_impl { using type = void; };

#define EMBED_DETAIL_GET_MEMBER_FN_TYPE_IMPL_DEFINE(C, V, REF, NOEXCEPT)  \
  template <typename Ret, typename Class,                                 \
    bool IsLRef, bool IsRRef, typename... Args>                           \
  struct get_member_fn_type_impl<Class C V REF,                           \
    Ret(Args...) NOEXCEPT, IsLRef, IsRRef, /* IsClass = */ true           \
  > {                                                                     \
    using type = conditional_t<IsLRef,                                    \
      Ret (Class::*) (Args...) C V & NOEXCEPT,                            \
      conditional_t<IsRRef || std::is_rvalue_reference<int REF>::value,   \
      Ret (Class::*) (Args...) C V && NOEXCEPT,                           \
      Ret (Class::*) (Args...) C V NOEXCEPT>>;                            \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_GET_MEMBER_FN_TYPE_IMPL_DEFINE)

#undef EMBED_DETAIL_GET_MEMBER_FN_TYPE_IMPL_DEFINE

  // From signature deduce the type of pointer to member function.
  template <typename Signature>
  struct get_member_fn_type {};

#define EMBED_DETAIL_GET_MEMBER_FN_TYPE_DEFINE(C, V, REF, NOEXCEPT) \
  template <typename Ret, typename Class, typename... Args>         \
  struct get_member_fn_type<Ret(Class, Args...) C V REF NOEXCEPT> { \
    using type = typename get_member_fn_type_impl<                  \
      Class, Ret(Args...) NOEXCEPT,                                 \
      std::is_lvalue_reference<int REF>::value,                     \
      std::is_rvalue_reference<int REF>::value                      \
    >::type;                                                        \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_GET_MEMBER_FN_TYPE_DEFINE)

#undef EMBED_DETAIL_GET_MEMBER_FN_TYPE_DEFINE

  // Get the type of pointer to member function.
  template <typename Signature>
  using get_member_fn_type_t = typename get_member_fn_type<Signature>::type;

  // If IsView is true, it cannot be qualified with '&' or '&&'. [P0792]
  template <bool IsView, typename Signature>
  struct view_mode_qualifier_is_ok : std::true_type {};

  template <typename Signature>
  struct view_mode_qualifier_is_ok</*IsView=*/ true, Signature> {
    static constexpr bool value =
      !(unwrap_signature<Signature>::hasRRef || unwrap_signature<Signature>::hasLRef);
  };

  // Assertions for functor.
  template <std::size_t BufferSize, typename Config, typename Signature,
            typename Functor, typename Object, typename ErasureT>
  struct assertions_for_functor {

    static_assert(buffer_size_is_enough<Functor, Config, ErasureT>::value,
      "The `BufferSize` is smaller than the size of the callable object. "
      "Please use a larger `BufferSize` and try again:\n\n"
      "        FnWrapper<Signature, Bigger-BufferSize> f = CallableObject;\n"
      "                             ^^^^^^^^^^^^^^^^^\n"
      "                                     |\n"
      "      The value should be greater than or equal to `sizeof(CallableObject)`\n\n"
      "`FnWrapper` can be `ebd::fn`, `ebd::unique_fn`, `ebd::classic_fn`, etc."
    );

    static_assert(buffer_alignment_is_enough<Functor, Config, ErasureT>::value,
      "The alignment of the callable object is not supported by this function wrapper.");

    static_assert(lifetime_throw_is_ok<Config::isView, Config::assertNoThrow, Functor>::value,
      "The destructor of the callable object must be noexcept. If the `AssertObjectNoThrow` "
      "is set to `true`, then the move/copy constructors of it are also required to be noexcept.");

    static_assert(copyable_and_movable_are_ok<Functor, Config>::value,
      "The callable object must be copyable if `Config::isCopyable` "
      "equals true, otherwise the callable object must be movable.");
  };

  // Is type std::in_place_type_t<T>.
  template <typename>
  struct is_in_place_type : public std::false_type {};

#if EMBED_CXX_VERSION >= 201703L

  template <typename T>
  struct is_in_place_type<std::in_place_type_t<T>> : public std::true_type {};

#endif // C++ >= 17

  // <https://eel.is/c++draft/func.wrap#ref.ctor-1>.
  // [func.wrap.ref.ctor]/1 is-invocable-using
  template <typename Sig, typename Tuple,
    typename PureSig = typename unwrap_signature<Sig>::pure_sig>
  struct is_invocable_using_impl;
  template <typename Sig, typename... TArgs, typename Ret, typename... Args>
  struct is_invocable_using_impl<Sig, args_package<TArgs...>, Ret(Args...)>
  : conditional_t<
      unwrap_signature<Sig>::isNoexcept,
      is_nothrow_invocable_r<Ret, TArgs..., Args...>,
      is_invocable_r<Ret, TArgs..., Args...>
    >
  {};

  template <typename T>
  struct is_constant_wrapper : std::false_type {};

#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L
  template <auto Val, typename T>
  struct is_constant_wrapper<std::constant_wrapper<Val, T>> : std::true_type {};
#endif

  template <typename Function, typename Signature>
  struct get_correct_signature; // Undefined

#define EMBED_DETAIL_GET_CORRECT_SIGNATURE_DEFINE(C, V, REF, NOEXCEPT)                          \
  template <std::size_t Buf, std::size_t Align, typename Cfg,                                   \
    typename Sig, typename Ret, typename... Args>                                               \
  struct get_correct_signature<function<Buf, Align, Cfg, Sig>, Ret(Args...) C V REF NOEXCEPT> { \
    /* MSVC 14.36~14.44 regression: noexcept(!Cfg::isThrowing) trigger ICE. */                  \
    using sig_normal = conditional_t<!Cfg::isThrowing,                                          \
      Ret(Args...) C V REF NOEXCEPT, Ret(Args...) C V REF>;                                     \
    using sig_view = Ret(Args...) C V NOEXCEPT;                                                 \
    using type = conditional_t<Cfg::isView, sig_view, sig_normal>;                              \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_GET_CORRECT_SIGNATURE_DEFINE)

#undef EMBED_DETAIL_GET_CORRECT_SIGNATURE_DEFINE

  // Remove `noexcept` qualifier if the `Fn` is configured to `IsThrowing = true`
  // as well as `IsView = false`, and remove `&` or `&&` qualifier if the `Fn` is
  // configured to `IsView = true`.
  template <template <class, std::size_t, std::size_t> class Fn, typename Sig>
  using get_correct_signature_t =
    typename get_correct_signature<Fn<Sig, sizeof(int*), alignof(int*)>, Sig>::type;

  /**
   * @brief Check if `T` is the standard stateless function object type.
   *
   * @note  Providing stateful specializations of standard template classes, especially
   *        standard operators (e.g., `std::plus`, `std::less`) is neither explicitly
   *        permitted nor explicitly prohibited by the standard. To be safe, use is_empty
   *        and is_traditional_trivial to ensure safety.
   *        ([namespace.std] [utility.arg.requirements])
   */
  template <typename T> struct is_standard_stateless_function_object : std::false_type {};

#define EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(func_obj) \
  template <typename T> struct is_standard_stateless_function_object<std::func_obj<T>> : bool_constant<\
    std::is_empty<std::func_obj<T>>::value && is_traditional_trivial<std::func_obj<T>>::value> {};
#define EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(func_obj) \
  template <> struct is_standard_stateless_function_object<std::func_obj> : std::true_type {};

  // C++11 standard stateless function object types.
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(equal_to)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(not_equal_to)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(greater)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(less)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(greater_equal)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(less_equal)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(plus)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(minus)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(multiplies)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(divides)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(modulus)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(negate)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(logical_and)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(logical_or)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(logical_not)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(bit_and)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(bit_or)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(bit_xor)

#if EMBED_CXX_VERSION >= 201402L
  // C++14 standard stateless function object types.
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1(bit_not)
#endif // C++ >= 14

#if EMBED_CXX_VERSION >= 202002L
  // C++20 standard stateless function object types.
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(identity)
# if defined(__cpp_lib_ranges) && __cpp_lib_ranges >= 201911L
  // C++20 [Ranges]
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(ranges::equal_to)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(ranges::not_equal_to)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(ranges::less)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(ranges::greater)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(ranges::less_equal)
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(ranges::greater_equal)
# endif
# if defined(__cpp_lib_three_way_comparison) && __cpp_lib_three_way_comparison >= 201907L
  // C++20 [Three way comparison]
  EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0(compare_three_way)
# endif
#endif // C++ >= 20

#undef EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_1
#undef EMBED_DETAIL_STD_FUNC_OBJ_DEFINE_0

  // Check whether the functor is stateless.
  // Lambda has trivially default constructor since C++20.
  // See <https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/p0624r2.pdf>.
  template <bool IsView, typename Fn, typename... Args>
  struct is_stateless : bool_constant<
    (std::is_trivially_copyable<Fn>::value || IsView) &&
    (is_statically_callable<Fn, Args...>::value || is_standard_stateless_function_object<Fn>::value)
  > {};

  // Log error for make_fn.
  template <typename Unused>
  void make_fn_log_error() noexcept {
    static_assert(always_false<Unused>::value,
      "`make_fn()` CANNOT infer the template arguments of `ebd::basic_fn` from the given "
      "arguments.\nYou can specify the signature and try again:\n\n"
      "        auto f = ebd::make_fn<Signature[, BufferSize[, Alignment]]>();\n"
      "                              ^^^^^^^^^\n"
      "        auto f = ebd::make_fn<Signature[, BufferSize[, Alignment]]>(nullptr);\n"
      "                              ^^^^^^^^^\n"
      "        auto f = ebd::make_fn<[FnWrapper, ]Signature>(CallableObject);\n"
      "                                           ^^^^^^^^^\n\n"
    );
  }

  // The trait is expression-equivalent to `Cfg::assertNoThrow || Cfg::isView`.
  template <typename Cfg>
  struct is_cfg_noexcept : bool_constant<Cfg::assertNoThrow || Cfg::isView> {};

  template <typename Signature>
  struct skip_first_param_sig;

#define EMBED_DETAIL_SKIP_FIRST_PARAM_SIG_DEFINE(C, V, REF, NOEXCEPT) \
  template <typename Ret, typename First, typename... Args>           \
  struct skip_first_param_sig<Ret(First, Args...) C V REF NOEXCEPT>   \
  : add_qualifier_like<First, Ret(Args...) NOEXCEPT> {};

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_SKIP_FIRST_PARAM_SIG_DEFINE)

#undef EMBED_DETAIL_SKIP_FIRST_PARAM_SIG_DEFINE

  template <typename T>
  struct is_noref_member_function : std::false_type {};

#define EMBED_DETAIL_IS_NOREF_MEMBER_FUNCTION_DEFINE(C, V, REF, NOEXCEPT) \
  template <typename Ret, typename Class, typename... Args>               \
  struct is_noref_member_function<Ret(Class::*)(Args...) C V REF NOEXCEPT>\
  : bool_constant<!std::is_reference<int REF>::value> {};

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_IS_NOREF_MEMBER_FUNCTION_DEFINE)

#undef EMBED_DETAIL_IS_NOREF_MEMBER_FUNCTION_DEFINE

  // Skip the first parameter of the function signature, and move the
  // qualifiers of the first parameter to the function signature. For
  // example, `skip_first_param_sig<int(int&)>::type` equals `int() &`.
  // If the `Fn` is a member function that is not qualified with `&`
  // or `&&`, the `&` and `&&` of the first parameter will be ignored.
  template <typename Signature, typename Fn>
  using skip_first_param_sig_t = conditional_t<
    is_noref_member_function<Fn>::value,
    typename skip_first_param_sig<Signature>::no_ref_type,
    typename skip_first_param_sig<Signature>::type>;

#if (EMBED_CXX_VERSION >= 201703L && \
    defined(__cpp_fold_expressions) && __cpp_fold_expressions >= 201603L)
  template <bool... Vals>
  struct logical_and { static constexpr bool value = (Vals && ...); };
#else
  template <bool...>
  struct logical_and { static constexpr bool value = true; };
  template <bool Val, bool... VArgs>
  struct logical_and<Val, VArgs...> { static constexpr bool value = Val && logical_and<VArgs...>::value; };
#endif

  template <template <class...> class T, typename... Args,
    // Use template parameter `Val` to avoid violating ODR.
    bool Val = logical_and<is_complete_here<Args>()...>::value>
  constexpr bool each_param_is_complete_here(T<Args...>) noexcept { return Val; }

  template <bool IsWrapper /*=false*/, typename FnWrapper, std::size_t Candidate, typename Arg>
  struct get_correct_buffer_size_helper { static constexpr std::size_t value = Candidate; };
  template <typename FnWrapper, std::size_t Candidate, typename OtherWrapper>
  struct get_correct_buffer_size_helper</*IsWrapper=*/true, FnWrapper, Candidate, OtherWrapper> {
    static constexpr std::size_t value =
      is_convertible_from_specialization<FnWrapper, remove_cvref_t<OtherWrapper>>::value
      ? Candidate : sizeof(remove_cvref_t<OtherWrapper>);
  };

  // Get the correct buffer size for `make_fn<FnWrapper>`.
  template <typename FnWrapper, std::size_t Candidate, typename... Args>
  struct get_correct_buffer_size { static constexpr std::size_t value = Candidate; };

  template <typename FnWrapper, std::size_t Candidate, typename Arg>
  struct get_correct_buffer_size<FnWrapper, Candidate, Arg>
  : public get_correct_buffer_size_helper<is_ebd_fn<Arg>::value, FnWrapper, Candidate, Arg> {};

  template <std::size_t Alignment>
  struct enough_alignment {
    static constexpr std::size_t value =
      Alignment > default_values::owning::alignment ? Alignment : default_values::owning::alignment;
  };

  // Passing typed pointers to `memcpy` (which takes `void*`) loses their
  // alignment information, so re-assume it with `assume_aligned`.
  // See <https://github.com/Kim-J-Smith/Embedded-Function/issues/272>.
  template <typename T, typename U>
  EMBED_INLINE static void aligned_memcpy(T* dst, U const* src, std::size_t size) noexcept {
#if defined(__cpp_lib_assume_aligned) && __cpp_lib_assume_aligned >= 201811L
    dst = std::assume_aligned<alignof(T)>(dst);
    src = std::assume_aligned<alignof(U)>(src);
#elif EMBED_HAS_BUILTIN(__builtin_assume_aligned) || (defined(__GNUC__) && __GNUC__ >= 5)
    dst = static_cast<T*>(__builtin_assume_aligned(dst, alignof(T)));
    src = static_cast<U const*>(__builtin_assume_aligned(src, alignof(U)));
#endif
    std::memcpy(dst, src, size);
  }

} // end namespace fn_traits

// In the namespace "erasure_type", we define a series of
// types for objects that implement type erasure.
namespace erasure_type {

  // Reference storage, which used in view mode.
  union ErasureRefStorage {
    void*       fill_ptr;
    const void* fill_const_ptr;
    void (*fill_func_ptr) ();
  };

  template <std::size_t Size>
  union EMBED_DETAIL_ALIAS ErasureCore {
    // An array of `unsigned char` can be used to hold other objects.
    // See <https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2016/p0137r1.html>.
    unsigned char pod[get_aligned_size<alignof(void*)>(Size)];
    ErasureRefStorage ref_storage; // alignas(ref_storage)
  };

  // Passing the `ErasureBase*` as a parameter can avoid the
  // ABI incompatibility issue between `Erasure<A>&` and `Erasure<B>&`.
  struct ErasureBase {};

  /// @note Erasure is trivial.
  // The well-defined operation of reusing its storage space is to use
  // placement new. After that, using `access` to obtain the address or reference
  // (rather than the content) is also in accordance with the C++ standard.
  // See <https://eel.is/c++draft/basic.life#7>.
  template <bool IsView, std::size_t Size, std::size_t Align>
  struct EMBED_DETAIL_ALIAS Erasure : public ErasureBase {
    alignas(Align) ErasureCore<Size> m_core;

    // Access the pointer of erasureCore that qualified with nothing or const.
    void* access() noexcept { return &m_core.pod[0]; }
    const void* access() const noexcept { return &m_core.pod[0]; }

    // Access the pointer of erasureCore that qualified with volatile or const volatile.
    volatile void* access() volatile noexcept { return &m_core.pod[0]; }
    const volatile void* access() const volatile noexcept { return &m_core.pod[0]; }

    template <typename T>
    T& access() noexcept
    { return *cxx::launder(static_cast<T*>(access())); }

    template <typename T>
    const T& access() const noexcept
    { return *cxx::launder(static_cast<const T*>(access())); }

    template <typename T>
    volatile T& access() volatile noexcept
    { return *cxx::launder(static_cast<volatile T*>(access())); }

    template <typename T>
    const volatile T& access() const volatile noexcept
    { return *cxx::launder(static_cast<const volatile T*>(access())); }
  };

  // ABI for passing either pointer or value.
  union ErasurePass {
    // Avoid qualifying `ptr` with top-level `const`. Because MSVC 19.10~19.26,
    // ICC 16~19, TI 20.2.0.LTS, and some other compilers may incorrectly treat
    // `ErasurePass` as Non-TrivialCopyable and trigger static assertion.
    ErasureBase*        ptr;
    ErasureRefStorage   val;

    using Ptr_t = ErasureBase*;
    using Val_t = ErasureRefStorage&;

    // These `const_cast`s only strip cv-qualifiers to fit the union member;
    // the qualifiers are restored from the function signature before access.
    ErasurePass(ErasureBase* erased) noexcept : ptr(erased) {}
    ErasurePass(ErasureBase const* erased) noexcept : ptr(const_cast<Ptr_t>(erased)) {}
    ErasurePass(ErasureBase volatile* erased) noexcept : ptr(const_cast<Ptr_t>(erased)) {}
    ErasurePass(ErasureBase const volatile* erased) noexcept : ptr(const_cast<Ptr_t>(erased)) {}

    ErasurePass(ErasureRefStorage& erased) noexcept : val(erased) {}
    ErasurePass(ErasureRefStorage const& erased) noexcept : val(const_cast<Val_t>(erased)) {}
    ErasurePass(ErasureRefStorage volatile& erased) noexcept : val(const_cast<Val_t>(erased)) {}
    ErasurePass(ErasureRefStorage const volatile& erased) noexcept : val(const_cast<Val_t>(erased)) {}
  };

  static_assert(std::is_trivially_copyable<ErasurePass>::value,
    EMBED_DETAIL_REPORT_IE("ErasurePass is not TriviallyCopyable."));

  static_assert(sizeof(ErasurePass) <= sizeof(void*) || sizeof(ErasurePass) <= sizeof(void(*)()),
    EMBED_DETAIL_REPORT_IE("ErasurePass is too large."));

} // end namespace erasure_type

// In the namespace "management", we define a series of
// types for objects that implement the behaviour of management.
namespace management {

  template <typename ErBase, bool Nothrow>
  struct VirtualTable {
    // MSVC 19.50 workaround: use `conditional_t<cond, ... noexcept, ...>` instead of `noexcept(cond)`.
    using clone_method_t    = EMBED_DETAIL_NOEXCEPT_QUALIFIER(void(*)(ErBase*, ErBase const*), Nothrow);
    using move_method_t     = EMBED_DETAIL_NOEXCEPT_QUALIFIER(void(*)(ErBase*, ErBase*), Nothrow);
    using destroy_method_t  = EMBED_DETAIL_NOEXCEPT_QUALIFIER(void(*)(ErBase*), true);

    clone_method_t    clone;
    move_method_t     move;
    destroy_method_t  destroy;

    template <clone_method_t Cp, move_method_t Mv, destroy_method_t Des>
    static VirtualTable const* get_vtable() noexcept {
      static constexpr VirtualTable vtable = {Cp, Mv, Des};
      return &vtable;
    }
  };

  template <typename ErBase, typename Er, std::size_t CopySize>
  struct TrivialManager {
    // Clone trivial type-erased object from `src` to `dst`.
    static void clone(ErBase* dst, ErBase const* src) noexcept {
      // Copying the whole `m_erasure` is unnecessary.
      aligned_memcpy(static_cast<Er*>(dst), static_cast<Er const*>(src), CopySize);
    }

    // Move trivial type-erased object from `src` to `dst`.
    static void move(ErBase* dst, ErBase* src) noexcept {
      // Moving the whole `m_erasure` is unnecessary.
      aligned_memcpy(static_cast<Er*>(dst), static_cast<Er*>(src), CopySize);
    }
  };

  template <std::size_t Size, std::size_t Align, typename Config>
  struct ManagerImpl {
    using erasure_base_t  = erasure_type::ErasureBase;
    using erasure_t       = erasure_type::Erasure<Config::isView, Size, Align>;

    using VTable = VirtualTable<erasure_base_t, Config::assertNoThrow>;
    using manager_type = VTable const*;

    template <typename Functor>
    using trivial_manager = TrivialManager<erasure_base_t, erasure_t, sizeof(Functor)>;

    // Use placement new to create a type-erased object.
    template <typename Functor, typename Object>
    static void create(erasure_base_t* target, Object&& obj)
    noexcept(std::is_nothrow_constructible<Functor, Object&&>::value) {
      ::new (static_cast<erasure_t*>(target)->access()) Functor(std::forward<Object>(obj));
    }

    /// @brief Store the object pointer from function reference without placement new.
    /// @note Avoid using placement new to make the function constexpr in C++20.
    template <typename Object>
    static EMBED_CXX20_CONSTEXPR void
    ref_create(erasure_base_t* target, Object* obj) noexcept {
      auto* pure_ptr = const_cast<remove_cv_t<Object>*>(obj);
      static_cast<erasure_t*>(target)->m_core.ref_storage.fill_ptr = pure_ptr;
    }

#if EMBED_CXX_VERSION >= 201703L

    // In-place create target object. (Cooperate with std::in_place_type)
    template <typename Functor, typename... CArgs>
    static void emplace_create(erasure_base_t* target, CArgs&&... args)
    noexcept(std::is_nothrow_constructible<Functor, CArgs&&...>::value) {
      ::new (static_cast<erasure_t*>(target)->access()) Functor(std::forward<CArgs>(args)...);
    }

#endif // C++ >= 17

    // Destroy a type-erased object.
    template <typename Functor>
    static void destroy(erasure_base_t* victim)
    noexcept(std::is_nothrow_destructible<Functor>::value) {
      auto* victim_ = static_cast<erasure_t*>(victim);
      // `access` shouldn't be qualified with `EMBED_NODISCARD` because of MSVC bug.
      // MSVC /analyze triggers "warning C6031: Return value ignored" as a bug here.
      victim_->template access<Functor>().~Functor();
    }

    // Clone type-erased object from `src` to `dst`.
    /// @attention `clone` will never change @a src.
    template <typename Functor>
    static void clone(erasure_base_t* EMBED_RESTRICT dst, erasure_base_t const* EMBED_RESTRICT src)
    noexcept(std::is_nothrow_copy_constructible<Functor>::value) {
      auto* src_erasure = static_cast<erasure_t const*>(src);
      auto& src_obj = src_erasure->template access<Functor>();
      create<Functor>(dst, src_obj);
    }

    // Move type-erased object from `src` to `dst`.
    EMBED_TEMPLATE(typename Functor)
      EMBED_REQUIRES(std::is_move_constructible<Functor>::value) // Movable
    static void move(erasure_base_t* EMBED_RESTRICT dst, erasure_base_t* EMBED_RESTRICT src)
    noexcept(std::is_nothrow_move_constructible<Functor>::value) {
      auto* src_erasure = static_cast<erasure_t*>(src);
      auto& src_obj = src_erasure->template access<Functor>();
      create<Functor>(dst, std::move(src_obj));
    }

    // Clone type-erased object from `src` to `dst` as fallback.
    EMBED_TEMPLATE(typename Functor)
      EMBED_REQUIRES((!std::is_move_constructible<Functor>::value)) // Non-movable
    static void move(erasure_base_t* EMBED_RESTRICT dst, erasure_base_t* EMBED_RESTRICT src)
    noexcept(std::is_nothrow_copy_constructible<Functor>::value) {
      auto* src_erasure = static_cast<erasure_t*>(src);
      auto& src_obj = src_erasure->template access<Functor>();
      create<Functor>(dst, src_obj);
    }

    // Using when M_erasure is empty.
    struct empty {
      static manager_type get_manager() noexcept
      { return VTable::template get_vtable<nullptr, nullptr, nullptr>(); }
    };

    // Using when Config::isView == false.
    struct inplace {
      /// @attention [basic.types.general]
      /// Only trivially copyable objects can be copied or moved by
      /// `std::memcpy`; otherwise, this would be undefined behaviour.

      // Using when the Functor is copyable and not trivially copyable.
      EMBED_TEMPLATE(typename Functor, bool IsCopyable)
        EMBED_REQUIRES(IsCopyable && (!std::is_trivially_copyable<Functor>::value))
      static manager_type get_manager() noexcept {
#if defined(_MSC_VER) && _MSC_VER >= 1927 && _MSC_VER <= 1935 && !defined(__clang__)
        auto _msvc_workaround_unused_1 = &ManagerImpl::clone<Functor>;
        auto _msvc_workaround_unused_2 = &ManagerImpl::move<Functor>;
        auto _msvc_workaround_unused_3 = &ManagerImpl::destroy<Functor>;
        (void)_msvc_workaround_unused_1;
        (void)_msvc_workaround_unused_2;
        (void)_msvc_workaround_unused_3;
#endif // ^^^ MSVC 19.27~19.35 workaround: force instantiate these functions.
        // GCC 5.1~8.5 workaround: use `ManagerImpl::` to avoid identifier parse bug.
        return VTable::template get_vtable<
          &ManagerImpl::clone<Functor>,
          &ManagerImpl::move<Functor>,
          &ManagerImpl::destroy<Functor>>();
      }

      // Using when the Functor is move-only and not trivially copyable.
      EMBED_TEMPLATE(typename Functor, bool IsCopyable)
        EMBED_REQUIRES((!IsCopyable) && (!std::is_trivially_copyable<Functor>::value))
      static manager_type get_manager() noexcept {
#if defined(_MSC_VER) && _MSC_VER >= 1927 && _MSC_VER <= 1935 && !defined(__clang__)
        auto _msvc_workaround_unused_1 = &ManagerImpl::move<Functor>;
        auto _msvc_workaround_unused_2 = &ManagerImpl::destroy<Functor>;
        (void)_msvc_workaround_unused_1;
        (void)_msvc_workaround_unused_2;
#endif // ^^^ MSVC 19.27~19.35 workaround: force instantiate these functions.
        // GCC 5.1~8.5 workaround: use `ManagerImpl::` to avoid identifier parse bug.
        return VTable::template get_vtable<
          nullptr, &ManagerImpl::move<Functor>, &ManagerImpl::destroy<Functor>>();
      }

      // Using when the Functor is copyable and trivially copyable.
      EMBED_TEMPLATE(typename Functor, bool IsCopyable)
        EMBED_REQUIRES(IsCopyable && std::is_trivially_copyable<Functor>::value)
      static manager_type get_manager() noexcept {
        return VTable::template get_vtable<
          &trivial_manager<Functor>::clone, &trivial_manager<Functor>::move, nullptr>();
      }

      // Using when the Functor is move-only and trivially copyable.
      EMBED_TEMPLATE(typename Functor, bool IsCopyable)
        EMBED_REQUIRES((!IsCopyable) && std::is_trivially_copyable<Functor>::value)
      static manager_type get_manager() noexcept {
        return VTable::template get_vtable<nullptr, &trivial_manager<Functor>::move, nullptr>();
      }

    }; // end inplace
  };

} // end namespace management

// In the namespace "invocation", we define a series of
// types for objects that implement the behaviour of invocation.
namespace invocation {

// Implement invocation for static call operator.
#if (EMBED_CXX_VERSION >= 202302L && \
    defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)
# define EMBED_DETAIL_STATIC_CALL_INVOKER_IMPL(C, V, REF, NOEXCEPT)             \
  struct static_call {                                                          \
    template <typename Functor>                                                 \
    static Ret invoke(erasure_pass_t, smart_forward_t<Args>... args) NOEXCEPT { \
      if constexpr (std::is_void_v<Ret>)                                        \
        Functor::operator()(std::forward<Args>(args)...);                       \
      else                                                                      \
        return Functor::operator()(std::forward<Args>(args)...);                \
    }                                                                           \
  }; /* end static_call */
#else // ^^^ C++ >= 23 / C++ <= 20 vvv
# define EMBED_DETAIL_STATIC_CALL_INVOKER_IMPL(C, V, REF, NOEXCEPT) \
  struct static_call { /* empty struct */ };
#endif

// Implement invocation for constant_wrapper.
#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L
# define EMBED_DETAIL_CW_INVOKER_IMPL(C, V, REF, NOEXCEPT)                            \
  struct view_cw {                                                                    \
    template <typename Cw>                                                            \
    static Ret invoke(erasure_pass_t, smart_forward_t<Args>... args) NOEXCEPT {       \
      return cxx::invoke_r<Ret>(Cw::value, std::forward<Args>(args)...);              \
    }                                                                                 \
    template <typename Cw, typename Obj, bool CallPointer>                            \
    static Ret invoke(erasure_pass_t base, smart_forward_t<Args>... args) NOEXCEPT {  \
      if constexpr (CallPointer) {                                                    \
        auto* obj_ptr = static_cast<Obj C V*>(base.val.fill_ptr);                     \
        return cxx::invoke_r<Ret>(Cw::value, obj_ptr, std::forward<Args>(args)...);   \
      } else {                                                                        \
        auto& obj = *static_cast<Obj C V*>(base.val.fill_ptr);                        \
        return cxx::invoke_r<Ret>(Cw::value, obj, std::forward<Args>(args)...);       \
      }                                                                               \
    }                                                                                 \
  }; /* end view_cw */                                                                \
                                                                                      \
  struct inplace_cw {                                                                 \
    template <typename Cw, typename Functor>                                          \
    static Ret invoke(erasure_pass_t base, smart_forward_t<Args>... args) NOEXCEPT {  \
      auto* erased = static_cast<erasure_t C V*>(base.ptr);                           \
      auto& fn = erased->template access<Functor>();                                  \
      using Fn = conditional_t<is_rvalue_ref,                                         \
        remove_reference_t<decltype(fn)>&&,                                           \
        remove_reference_t<decltype(fn)>&>;                                           \
      return cxx::invoke_r<Ret>(                                                      \
        Cw::value, static_cast<Fn>(fn), std::forward<Args>(args)...);                 \
    }                                                                                 \
  }; /* end inplace_cw */
#else
# define EMBED_DETAIL_CW_INVOKER_IMPL(C, V, REF, NOEXCEPT)
#endif

  template <std::size_t Size, std::size_t Align, typename Config, typename Signature>
  struct InvokerImpl;

#define EMBED_DETAIL_INVOKER_IMPL_DEFINE(C, V, REF, NOEXCEPT)                         \
  template <std::size_t Size, std::size_t Align, typename Config,                     \
    typename Ret, typename... Args>                                                   \
  struct InvokerImpl<Size, Align, Config, Ret(Args...) C V REF NOEXCEPT> {            \
    /* `manager_impl_t` is used to keep consistency. */                               \
    using manager_impl_t  = management::ManagerImpl<Size, Align, Config>;             \
    using erasure_base_t  = typename manager_impl_t::erasure_base_t;                  \
    using erasure_t       = typename manager_impl_t::erasure_t;                       \
    using erasure_pass_t  = erasure_type::ErasurePass C;                              \
    static constexpr bool is_rvalue_ref = std::is_rvalue_reference<int REF>::value;   \
    using invoker_type =                                                              \
      Ret (*) (erasure_pass_t erased, smart_forward_t<Args>... args) NOEXCEPT;        \
                                                                                      \
    /* Using when M_erasure is empty. */                                              \
    struct empty {                                                                    \
      EMBED_DETAIL_COLD /* MSVC mistakenly regarded this function as the hot path. */ \
      static Ret invoke(erasure_pass_t, smart_forward_t<Args>...) NOEXCEPT {          \
        throw_or_terminate<Config::isThrowing>();                                     \
        /* Unreachable: throw_or_terminate() is [[noreturn]] */                       \
      }                                                                               \
    };                                                                                \
                                                                                      \
    /* Using when Config::isView == false. */                                         \
    struct inplace {                                                                  \
      template <typename Functor>                                                     \
      static Ret invoke(erasure_pass_t base, smart_forward_t<Args>... args) NOEXCEPT {\
        /* The TI 20.2.0 compiler cannot deduce the cv-qualifiers of `auto*`. */      \
        auto C V* erased = static_cast<erasure_t C V*>(base.ptr);                     \
        auto& fn = erased->template access<Functor>();                                \
        using Fn = conditional_t<is_rvalue_ref,                                       \
          remove_reference_t<decltype(fn)>&&,                                         \
          remove_reference_t<decltype(fn)>&>;                                         \
        return cxx::invoke_r<Ret>(static_cast<Fn>(fn), std::forward<Args>(args)...);  \
      }                                                                               \
    };                                                                                \
                                                                                      \
    /* Using when Config::isView == true. */                                          \
    struct view {                                                                     \
      /* Using when the `Functor` is function pointer. */                             \
      EMBED_TEMPLATE(typename Functor)                                                \
        EMBED_REQUIRES(is_stored_origin<Functor, true>::value)                        \
      static Ret invoke(erasure_pass_t base, smart_forward_t<Args>... args) NOEXCEPT {\
        auto* fn = reinterpret_cast<Functor>(base.val.fill_func_ptr);                 \
        return cxx::invoke_r<Ret>(fn, std::forward<Args>(args)...);                   \
      }                                                                               \
                                                                                      \
      /* Using when the `Functor` is NOT function pointer. */                         \
      EMBED_TEMPLATE(typename Functor)                                                \
        EMBED_REQUIRES((!is_stored_origin<Functor, true>::value))                     \
      static Ret invoke(erasure_pass_t base, smart_forward_t<Args>... args) NOEXCEPT {\
        auto& fn = *static_cast<Functor C V*>(base.val.fill_ptr);                     \
        using Fn = remove_reference_t<decltype(fn)>&;                                 \
        return cxx::invoke_r<Ret>(static_cast<Fn>(fn), std::forward<Args>(args)...);  \
      }                                                                               \
    };                                                                                \
                                                                                      \
    /* Used for stateless(empty) Functor (like std::less). */                         \
    struct empty_trivial_class {                                                      \
      template <typename EmptyFn>                                                     \
      static Ret invoke(erasure_pass_t, smart_forward_t<Args>... args) NOEXCEPT {     \
        C V EmptyFn fn{};  /* Empty and trivial class. It is stateless */             \
        using Fn = conditional_t<is_rvalue_ref,                                       \
          remove_reference_t<decltype(fn)>&&,                                         \
          remove_reference_t<decltype(fn)>&>;                                         \
        return cxx::invoke_r<Ret>(static_cast<Fn>(fn), std::forward<Args>(args)...);  \
      }                                                                               \
    };                                                                                \
                                                                                      \
    EMBED_DETAIL_STATIC_CALL_INVOKER_IMPL(C, V, REF, NOEXCEPT)                        \
    EMBED_DETAIL_CW_INVOKER_IMPL(C, V, REF, NOEXCEPT)                                 \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_INVOKER_IMPL_DEFINE)

#undef EMBED_DETAIL_INVOKER_IMPL_DEFINE
#undef EMBED_DETAIL_STATIC_CALL_INVOKER_IMPL
#undef EMBED_DETAIL_CW_INVOKER_IMPL

} // end namespace invocation

namespace command {

  /// @note CommandTable is trivial
  template <bool IsView, std::size_t Size, std::size_t Align,
    typename Config, typename Signature, typename ArgsPackage>
  struct CommandTable;

  // Command Table for inplace mode.
  template <std::size_t Size, std::size_t Align, typename Config, typename Signature, typename... Args>
  struct CommandTable</* IsView = */ false, Size, Align, Config, Signature, args_package<Args...>> {
    using invoker_impl_t  = invocation::InvokerImpl<Size, Align, Config, Signature>;
    using manager_impl_t  = management::ManagerImpl<Size, Align, Config>;
    using invoker_t       = typename invoker_impl_t::invoker_type;
    using erasure_base_t  = typename invoker_impl_t::erasure_base_t;
    using erasure_pass_t  = typename invoker_impl_t::erasure_pass_t;
    using manager_t       = typename manager_impl_t::manager_type;

    manager_t m_manager;
    invoker_t m_invoker;

    // Preconditions: m_manager, dst and src must not be null. dst must not equal src (restrict).
    void clone(erasure_base_t* dst, erasure_base_t const* src) const noexcept(Config::assertNoThrow) {
      if (m_manager->clone != nullptr) { m_manager->clone(dst, src); }
    }

    // Preconditions: m_manager, dst and src must not be null. dst must not equal src (restrict).
    void move(erasure_base_t* dst, erasure_base_t* src) const noexcept(Config::assertNoThrow) {
      if (m_manager->move != nullptr) { m_manager->move(dst, src); }
    }

    // Preconditions: m_manager, dst must not be null.
    void destroy(erasure_base_t* dst) const noexcept {
      if (m_manager->destroy != nullptr) { m_manager->destroy(dst); }
    }

    // Empty init.
    void set_empty() noexcept {
      m_invoker = &invoker_impl_t::empty::invoke;
      m_manager = manager_impl_t::empty::get_manager();
    }

    // Check the `m_invoker` is empty::invoke. (constexpr && noexcept)
    EMBED_NODISCARD constexpr bool is_empty() const noexcept {
      return m_invoker == &invoker_impl_t::empty::invoke;
    }

    // Initialize owning function wrapper. (Enable if Functor is NOT stateless.)
    EMBED_TEMPLATE(typename Functor, typename DecFunctor = decay_t<Functor>)
      EMBED_REQUIRES((!is_stateless</*IsView*/false, DecFunctor, Args...>::value))
    void init(erasure_base_t* target, Functor&& obj)
    noexcept(std::is_nothrow_constructible<DecFunctor, Functor&&>::value) {
      manager_impl_t::template create<DecFunctor>(target, std::forward<Functor>(obj));
      m_invoker = &invoker_impl_t::inplace::template invoke<DecFunctor>;
      m_manager = manager_impl_t::inplace::template get_manager<DecFunctor, Config::isCopyable>();
    }

    // Initialize owning function wrapper. (Enable if Functor is stateless.)
    EMBED_TEMPLATE(typename Functor, typename DecFunctor = decay_t<Functor>)
      EMBED_REQUIRES(is_stateless</*IsView*/false, DecFunctor, Args...>::value)
    EMBED_CXX20_CONSTEXPR void init(erasure_base_t*, Functor&&) noexcept {
      using invoker_impl_target_t = conditional_t<
        is_statically_callable<DecFunctor, Args...>::value,
        typename invoker_impl_t::static_call,
        typename invoker_impl_t::empty_trivial_class
      >;
      m_invoker = &invoker_impl_target_t::template invoke<DecFunctor>;
      m_manager = manager_impl_t::empty::get_manager();
    }

#if EMBED_CXX_VERSION >= 201703L

    // In-place initialize the target with specified arguments.
    template <typename Functor, typename DecFunctor = decay_t<Functor>, typename... CArgs>
    void emplace_init(erasure_base_t* target, CArgs&&... args)
    noexcept(std::is_nothrow_constructible<DecFunctor, CArgs&&...>::value) {
      manager_impl_t::template emplace_create<DecFunctor>(
        target, std::forward<CArgs>(args)...);
      m_invoker = &invoker_impl_t::inplace::template invoke<DecFunctor>;
      m_manager = manager_impl_t::inplace::template get_manager<DecFunctor, Config::isCopyable>();
    }

#endif // C++ >= 17

#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L

    /// @brief Initialize the wrapper from given std::constant_wrapper and functor.

    // This method cannot be `constexpr` because `create` uses placement
    // new and `unsigned char` is not similar to `DecFunctor`.
    template <typename Cw, typename Functor, typename DecFunctor = decay_t<Functor>>
    void cw_init(erasure_base_t* target, Functor&& obj)
        noexcept(std::is_nothrow_constructible_v<DecFunctor, Functor&&>) {
      manager_impl_t::template create<DecFunctor>(target, std::forward<Functor>(obj));
      m_invoker = &invoker_impl_t::inplace_cw::template invoke<Cw, DecFunctor>;
      m_manager = manager_impl_t::inplace::template get_manager<DecFunctor, Config::isCopyable>();
    }

    template <typename Cw, typename Functor, typename... CArgs>
    void cw_inplace_init(erasure_base_t* target, CArgs&&... args)
        noexcept(std::is_nothrow_constructible_v<Functor, CArgs...>) {
      // `Functor` is the same as `decay_t<Functor>`.
      manager_impl_t::template emplace_create<Functor>(target, std::forward<CArgs>(args)...);
      m_invoker = &invoker_impl_t::inplace_cw::template invoke<Cw, Functor>;
      m_manager = manager_impl_t::inplace::template get_manager<Functor, Config::isCopyable>();
    }

#endif // C++ >= 26
  };

  // Command Table for view mode.
  template <std::size_t Size, std::size_t Align, typename Config, typename Signature, typename... Args>
  struct CommandTable</* IsView = */ true, Size, Align, Config, Signature, args_package<Args...>> {
    using invoker_impl_t  = invocation::InvokerImpl<Size, Align, Config, Signature>;
    using manager_impl_t  = management::ManagerImpl<Size, Align, Config>;
    using invoker_t       = typename invoker_impl_t::invoker_type;
    using erasure_base_t  = typename invoker_impl_t::erasure_base_t;
    using erasure_pass_t  = typename invoker_impl_t::erasure_pass_t;
    using erasure_t       = typename invoker_impl_t::erasure_t;

    // No m_manager because IsView = true.
    invoker_t m_invoker;

    // Initialize non-owning function wrapper. (FP)
    EMBED_TEMPLATE(bool IsStoredOrigin, typename Functor)
      EMBED_REQUIRES(IsStoredOrigin) // requires the type of `Functor` is function pointer
    void init(erasure_base_t* target, Functor&& obj) noexcept {
      // Since the `is_stored_origin<Functor>` is true, then it must
      // be function pointer which have nothing about ownership.
      static_cast<erasure_t*>(target)->m_core.ref_storage.fill_func_ptr
        = reinterpret_cast<void(*)()>(obj); // using manager_impl_t::create is UB here
      m_invoker = &invoker_impl_t::view::template invoke<decay_t<Functor>>;
    }

    // Initialize non-owning function wrapper. (Not FP and not stateless)
    EMBED_TEMPLATE(bool IsStoredOrigin, typename Functor)
      EMBED_REQUIRES(
        (!IsStoredOrigin) && (!is_stateless</*IsView*/true, decay_t<Functor>, Args...>::value)
      ) // requires the type of `Functor` is neither function pointer or stateless functor
    EMBED_CXX20_CONSTEXPR void init(erasure_base_t* target, Functor&& obj) noexcept {
      // User has to make sure the callable object must remain alive while the function_ref is in use.
      manager_impl_t::template ref_create<>(target, std::addressof(obj));
      m_invoker = &invoker_impl_t::view::template invoke<remove_reference_t<Functor>>;
    }

    // Initialize non-owning function wrapper. (Not FP and is stateless)
    EMBED_TEMPLATE(bool IsStoredOrigin, typename Functor)
      EMBED_REQUIRES(
        (!IsStoredOrigin) && is_stateless</*IsView*/true, decay_t<Functor>, Args...>::value
      ) // requires the type of `Functor` is not function pointer but stateless functor
    EMBED_CXX20_CONSTEXPR void init(erasure_base_t*, Functor&&) noexcept {
      using invoker_impl_target_t = conditional_t<
        is_statically_callable<decay_t<Functor>, Args...>::value,
        typename invoker_impl_t::static_call,
        typename invoker_impl_t::empty_trivial_class
      >;
      m_invoker = &invoker_impl_target_t::template invoke<decay_t<Functor>>;
    }

#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L

    /// @brief Initialize the m_invoker from given std::constant_wrapper.

    template <typename Cw>
    constexpr void cw_init() noexcept {
      m_invoker = &invoker_impl_t::view_cw::template invoke<Cw>;

      // Mandates are as follows.
      if constexpr (sizeof...(Args) > 0 && (requires {
          typename std::constant_wrapper<remove_cvref_t<Args>::value>; } && ...)) {
        static_assert(!requires { typename std::constant_wrapper<
              cxx::invoke(Cw::value, remove_cvref_t<Args>::value...)>; },
          "`cw<fn>(args...)` must be equivalent to `fn(args...)`, otherwise the "
          "intended behavior for a non-owning function wrapper constructed from "
          "`cw<fn>` would be ambiguous. ([func.wrap.ref.ctor]/11.2)"
        );
      }
    }

    template <typename Cw, bool CallPointer, typename Obj>
    constexpr void cw_init(erasure_base_t* target, Obj* obj_ptr) noexcept {
      manager_impl_t::template ref_create<>(target, obj_ptr);
      m_invoker = &invoker_impl_t::view_cw::template invoke<Cw, Obj, CallPointer>;
    }

#endif // C++ >= 26
  };

} // end namespace command

// Move the function's implementation to the base class to simplify the code.
namespace crtp_mixins {

#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ >= 16
  /// @todo TODO: `__GNUC__ >= 16` is temporary.

  /**
   * GCC 16's ipa-cp optimization tracks indirect calls via function pointers
   * stored in records. The lookup is keyed on the record type using pointer
   * equality, which includes type identity. Therefore, accessing `m_invoker`
   * through a const-qualified path yields type `const CommandTable` rather
   * than `CommandTable`, causing the lookup to miss the recorded target.
   * As a result, indirect calls are not devirtualized early enough for inlining.
   *
   * See <https://github.com/Kim-J-Smith/Embedded-Function/issues/133>.
   *
   * This helper casts away `const` to work around this limitation.
   */
  template <typename Self, typename CRTP_Base>
  EMBED_INLINE remove_const_t<Self>* gcc_ipa_cp_friendly_cast(CRTP_Base* self) noexcept
  { return const_cast<remove_const_t<Self>*>(static_cast<Self*>(self)); }
#else
  template <typename Self, typename CRTP_Base>
  EMBED_DETAIL_MSVC_INTRINSIC EMBED_INLINE Self*
  gcc_ipa_cp_friendly_cast(CRTP_Base* self) noexcept { return static_cast<Self*>(self); }
#endif

  // Implement the 'operator()' for function.
  template <bool IsView, typename Signature, typename Self>
  struct operator_call_impl; // Undefined

#define EMBED_DETAIL_OPERATOR_CALL_IMPL_DEFINE(C, V, REF, NOEXCEPT)         \
  template <bool IsView, typename Ret, typename Self, typename... Args>     \
  struct operator_call_impl<IsView, Ret(Args...) C V REF NOEXCEPT, Self> {  \
  public:                                                                   \
    EMBED_DETAIL_ALL_DEFAULT(operator_call_impl)                            \
                                                                            \
    Ret operator()(Args... args) C V REF NOEXCEPT {                         \
      auto* const self = gcc_ipa_cp_friendly_cast<Self C V>(this);          \
      auto& command = self->m_command;                                      \
      auto& erasure = self->m_erasure;                                      \
    /* Pass the `m_erasure` by pointer (reference) in owning mode. */       \
    /* Because the usage size of `m_erasure` is uncertain. */               \
      return command.m_invoker(&erasure, smart_fwd<Args>(args)...);         \
    }                                                                       \
  };                                                                        \
                                                                            \
  /* Specialized for `ebd::fn_ref`, to make its operator() behavior */      \
  /* consistent with `std::function_ref`. */                                \
  template <typename Ret, typename Self, typename... Args>                  \
  struct operator_call_impl</* IsView = */ true,                            \
    Ret(Args...) C V REF NOEXCEPT, Self> {                                  \
  public:                                                                   \
    EMBED_DETAIL_ALL_DEFAULT(operator_call_impl)                            \
                                                                            \
    Ret operator()(Args... args) const V NOEXCEPT {                         \
      auto* const self = static_cast<Self const V*>(this);                  \
      auto& command = self->m_command;                                      \
      auto& erasure = self->m_erasure;                                      \
      auto& ref_storage = erasure.m_core.ref_storage;                       \
    /* Pass the `m_erasure` by value in non-owning mode to avoid ODR use. */\
    /* Because the ODR use forces compilers to reserve stack memory. */     \
      return command.m_invoker(ref_storage, smart_fwd<Args>(args)...);      \
    }                                                                       \
  };

  EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_OPERATOR_CALL_IMPL_DEFINE)

#undef EMBED_DETAIL_OPERATOR_CALL_IMPL_DEFINE

  // Implement the move constructor and move assignment.
  template <typename Config, typename Self>
  struct move_impl {
    move_impl()                             = default;
    ~move_impl()                            = default;
    move_impl(const move_impl&)             = default;
    move_impl& operator=(const move_impl&)  = default;

    move_impl(move_impl&& other_raw) noexcept(Config::assertNoThrow) {
      // Get the real `self` and `other`.
      auto& self = static_cast<Self&>(*this);
      auto&& other = static_cast<Self&&>(other_raw);

      // Move from `other` to `self`.
      other.m_command.move(&self.m_erasure, &other.m_erasure);
      self.m_command = other.m_command;
      other.m_command.destroy(&other.m_erasure);
      other.m_command.set_empty();
    }

    move_impl& operator=(move_impl&& other_raw) noexcept(Config::assertNoThrow) {
      // Get the real `self` and `other`.
      auto& self = static_cast<Self&>(*this);
      auto&& other = static_cast<Self&&>(other_raw);

      if (this != std::addressof(other_raw)) {
        // Self-destroy already done in `crtp_mixins::assignment_self_clear`.
        self.m_command.set_empty(); // Keep `self` empty if `move` throws.

        other.m_command.move(&self.m_erasure, &other.m_erasure);
        self.m_command = other.m_command;

        other.m_command.destroy(&other.m_erasure);
        other.m_command.set_empty();
      }
      return *this;
    }
  };

  // Implement the copy constructor and copy assignment.
  template <typename Config, typename Self>
  struct copy_impl {
    copy_impl()                       = default;
    ~copy_impl()                      = default;
    copy_impl(copy_impl&&)            = default;
    copy_impl& operator=(copy_impl&&) = default;

    copy_impl(const copy_impl& other_raw) noexcept(Config::assertNoThrow) {
      // Get the real `self` and `other`.
      auto& self = static_cast<Self&>(*this);
      auto& other = static_cast<const Self&>(other_raw);

      // Copy from `other` to `self`.
      other.m_command.clone(&self.m_erasure, &other.m_erasure);
      self.m_command = other.m_command;
    }

    copy_impl& operator=(const copy_impl& other_raw) noexcept(Config::assertNoThrow) {
      auto& self = static_cast<Self&>(*this);
      auto& other = static_cast<const Self&>(other_raw);

      if (this != std::addressof(other_raw)) {
        // Self-destroy already done in `crtp_mixins::assignment_self_clear`.
        self.m_command.set_empty(); // Keep `self` empty if `clone` throws.

        other.m_command.clone(&self.m_erasure, &other.m_erasure);
        self.m_command = other.m_command;
      }
      return *this;
    }
  };

  template <bool IsView, bool IsCopyable, typename Config, typename Self>
  struct EMBED_DETAIL_FORCE_EBO lifetime_operations_impl; // Undefined

  // Implement clone constructor, move constructor, destructor, clone assignment,
  // and move assignment when `IsView` is false and `IsCopyable` is false.
  template <typename Config, typename Self>
  struct lifetime_operations_impl<
    /* IsView = */ false, /* IsCopyable = */ false, Config, Self
  >
    : public move_impl<Config, Self>
  {
    lifetime_operations_impl()                                      = default;
    ~lifetime_operations_impl()                                     = default;
    lifetime_operations_impl(lifetime_operations_impl&&)            = default;
    lifetime_operations_impl& operator=(lifetime_operations_impl&&) = default;
    lifetime_operations_impl(const lifetime_operations_impl&)             = delete;
    lifetime_operations_impl& operator=(const lifetime_operations_impl&)  = delete;
  };

  // Implement clone constructor, move constructor, destructor, clone assignment,
  // and move assignment when `IsView` is false and `IsCopyable` is true.
  template <typename Config, typename Self>
  struct lifetime_operations_impl<
    /* IsView = */ false, /* IsCopyable = */ true, Config, Self
  >
    : public move_impl<Config, Self>,
      public copy_impl<Config, Self>
  { EMBED_DETAIL_ALL_DEFAULT(lifetime_operations_impl) };

  /**
   * @brief   If the value stored in `m_erasure` is a pointer to function, which
   *          has exactly same function type with `Signature`, then return that
   *          pointer. Otherwise, return `nullptr`.
   *
   * @note    [expr.eq]/4 Two function pointers compare equal, if and only if
   *          both of them point to the same function.
   *          See <https://eel.is/c++draft/expr.eq#4.2>.
   *
   * @warning Some implementations do not comply with the standard.
   *          For example, in MSVC release mode, `/OPT:NOICF` is needed to
   *          avoid unexpected behaviour.
   */
  template <typename Signature, typename Self, bool IsView,
    typename ArgsPackage = typename unwrap_signature<Signature>::args>
  struct operator_dereference_impl;

  template <typename Signature, typename Self, typename... Args>
  struct operator_dereference_impl<Signature, Self, /*IsView=*/false, args_package<Args...>> {
  private:
    using function_ptr_t = typename unwrap_signature<Signature>::pure_sig_noex*;
  public:
    function_ptr_t operator*() const noexcept {
      using invoker_impl_t = typename Self::command_t::invoker_impl_t;
      using invoker_t = typename invoker_impl_t::inplace;
      const auto& self = static_cast<const Self&>(*this);
      if (self.m_command.m_invoker == &invoker_t::template invoke<function_ptr_t>) {
        return self.m_erasure.template access<function_ptr_t>();
      }
      return nullptr;
    }
  };

  template <typename Signature, typename Self, typename... Args>
  struct operator_dereference_impl<Signature, Self, /*IsView=*/true, args_package<Args...>> {
  private:
    using function_ptr_t = typename unwrap_signature<Signature>::pure_sig_noex*;
  public:
    function_ptr_t operator*() const noexcept {
      using invoker_impl_t = typename Self::command_t::invoker_impl_t;
      using invoker_t = typename invoker_impl_t::view;
      const auto& self = static_cast<const Self&>(*this);
      if (self.m_command.m_invoker == &invoker_t::template invoke<function_ptr_t>) {
        // Using `access<function_ptr_t>()` is undefined behavior here.
        return reinterpret_cast<function_ptr_t>(self.m_erasure.m_core.ref_storage.fill_func_ptr);
      }
      return nullptr;
    }
  };

  // The self-clear must happen before the default copy/move assignment in
  // `member_variable_impl`; otherwise the assignment would overwrite
  // `self.m_command` first, and the subsequent clear would destroy the
  // newly assigned state.
  // See <https://github.com/Kim-J-Smith/Embedded-Function/issues/75>.
  template <typename Self, typename Config, bool IsView /*= false*/>
  struct assignment_self_clear {
    static_assert(!IsView,
      EMBED_DETAIL_REPORT_IE("`assignment_self_clear` should not be used in view mode."));

    assignment_self_clear()                             = default;
    ~assignment_self_clear()                            = default;
    assignment_self_clear(const assignment_self_clear&) = default;
    assignment_self_clear(assignment_self_clear&&)      = default;

    assignment_self_clear& // Destroy the callable object in `m_erasure` before copy assignment.
    operator=(const assignment_self_clear& other_raw) noexcept(Config::assertNoThrow) {
      auto& self = static_cast<Self&>(*this);
      if (this != std::addressof(other_raw)) { self.m_command.destroy(&self.m_erasure); }
      return *this;
    }
    assignment_self_clear& // Destroy the callable object in `m_erasure` before move assignment.
    operator=(assignment_self_clear&& other_raw) noexcept(Config::assertNoThrow) {
      auto& self = static_cast<Self&>(*this);
      if (this != std::addressof(other_raw)) { self.m_command.destroy(&self.m_erasure); }
      return *this;
    }
  };

  // Used in the constructor of `member_variable_impl`.
  namespace init {
    struct one_byte {};
    struct nothing {};
  }

  // Implement the member variables. Transplant the member variables
  // to the base class to achieve greater flexibility.
  /// @attention This class must be placed before `lifetime_operations_impl`
  /// in the inheritance list; otherwise, there will be an out-of-order error
  /// when it comes to move constructors and move assignments.
  template <std::size_t Size, std::size_t Align, typename Config, typename Signature>
  struct member_variable_impl {
    // The `m_erasure` is sometimes uninitialized.
    EMBED_DETAIL_ALL_DEFAULT(member_variable_impl)

    // Do nothing in this constructor but suppress GCC warning:
    // "-Wmaybe-uninitialized" and "-Wuninitialized".
    // Use `EMBED_INLINE` to avoid missing inlining in GCC.
    // See <https://github.com/Kim-J-Smith/Embedded-Function/issues/300>.
    EMBED_INLINE member_variable_impl(init::one_byte) noexcept {
      std::memset(&m_erasure, 0, sizeof(char));
    }

    // Do nothing in this constructor but suppress GCC warning:
    // "-Wextra": 'base class should be explicitly initialized in the copy constructor'.
    member_variable_impl(init::nothing) noexcept {}

    using erasure_t = erasure_type::Erasure<Config::isView, Size, Align>;
    using command_t = command::CommandTable<
      Config::isView, Size, Align, Config, Signature,
      typename unwrap_signature<Signature>::args>;

    // Assert the `erasure_t` is trivial.
    static_assert(is_traditional_trivial<erasure_t>::value,
      EMBED_DETAIL_REPORT_IE("erasure_t should be trivial."));

    // Assert the `command_t` is trivial.
    static_assert(is_traditional_trivial<command_t>::value,
      EMBED_DETAIL_REPORT_IE("command_t should be trivial."));

    // Assert the `Signature` is well-formed.
    static_assert(unwrap_signature<Signature>::isSignature,
      "The `Signature` of the function wrapper is invalid:\n\n"
      "        FnWrapper<Signature, BufferSize> f = CallableObject;\n"
      "                  ^^^^^^^^^\n"
      "                      |\n"
      " should be like `void()`, `int(int) const`, etc\n\n"
      "`FnWrapper` can be `ebd::fn`, `ebd::unique_fn`, `ebd::classic_fn`, `ebd::fn_ref`, etc."
    );

    // Assert each parameter type is a complete class.
    static_assert(
      each_param_is_complete_here(typename unwrap_signature<Signature>::args{}),
      "Each parameter type must be a complete class.");

    // Assert the noexcept-qualifier in `Signature` matches the `Config`.
    static_assert(!Config::isThrowing || !unwrap_signature<Signature>::isNoexcept,
      "The `Signature` cannot be qualified with `noexcept` because it may throw an exception.");

    // Assert the `Signature` is valid in non-owning mode.
    static_assert(view_mode_qualifier_is_ok<Config::isView, Signature>::value,
      "The signature should not be qualified with `&` or `&&` in non-owning mode.");

    erasure_t m_erasure;
    command_t m_command;
  };

  /// @brief Implement core components for function wrapper.
  template <bool IsView, typename Config, typename Signature, typename Self>
  struct core_components_impl; // undefined

  // Implement the Ctor, assignment operator, swap(), is_empty()
  // operator bool, etc for normal function wrapper.
  template <typename Config, typename Signature, typename Self>
  struct core_components_impl</*IsView=*/ false, Config, Signature, Self> {
    EMBED_DETAIL_ALL_DEFAULT(core_components_impl)

    // Construct an empty wrapper.
    core_components_impl(std::nullptr_t) noexcept {
      auto& self = static_cast<Self&>(*this);
      self.m_command.set_empty();
    }

    // Return `true` if the object is empty.
    EMBED_NODISCARD constexpr bool is_empty() const noexcept
    { return static_cast<const Self&>(*this).m_command.is_empty(); }

    /// @deprecated This method usually indicates a bug. Use explicit `!f.is_empty()` instead.
    EMBED_DEPRECATED("Use `!f.is_empty()` instead")
    constexpr explicit operator bool() const noexcept { return !is_empty(); }

    // Clear the object.
    void clear() noexcept {
      auto& self = static_cast<Self&>(*this);
      self.m_command.destroy(&self.m_erasure);
      self.m_command.set_empty();
    }

    // Swap the contents of two function objects. (Inplace mode)
    void swap(core_components_impl& fn_raw) noexcept(Config::assertNoThrow) {
      // Avoid self swap.
      if (this == std::addressof(fn_raw)) { return; }

      auto& self = static_cast<Self&>(*this);
      auto& fn = static_cast<Self&>(fn_raw);

      // Fast path: both sides store trivially copyable functors.
      // In this case the VTable's destroy slot is nullptr, meaning the
      // erasures are plain byte blobs that can be swapped directly
      // without construction or destruction.
      if (self.m_command.m_manager->destroy == nullptr &&
          fn.m_command.m_manager->destroy == nullptr) {
        std::swap(self.m_erasure, fn.m_erasure);
        std::swap(self.m_command, fn.m_command);
        return;
      }

      Self tmp_fn; // RAII for temporary object.

      // Move source from `self` to `tmp_fn`.
      self.m_command.move(&tmp_fn.m_erasure, &self.m_erasure);
      self.m_command.destroy(&self.m_erasure);
      tmp_fn.m_command = self.m_command;
      self.m_command.set_empty();

      // Move source from `fn` to `self`.
      fn.m_command.move(&self.m_erasure, &fn.m_erasure);
      fn.m_command.destroy(&fn.m_erasure);
      self.m_command = fn.m_command;
      fn.m_command.set_empty();

      // Move source from `tmp_fn` to `fn`.
      tmp_fn.m_command.move(&fn.m_erasure, &tmp_fn.m_erasure);
      tmp_fn.m_command.destroy(&tmp_fn.m_erasure);
      fn.m_command = tmp_fn.m_command;
      tmp_fn.m_command.set_empty();
    }
  };

  // Implement the Ctor, assignment operator, swap(), is_empty()
  // operator bool, etc for function reference (function view).
  template <typename Config, typename Signature, typename Self>
  struct core_components_impl</*IsView=*/ true, Config, Signature, Self> {
    EMBED_DETAIL_ALL_DEFAULT(core_components_impl)

    // Empty state of function view is removed.
    core_components_impl(std::nullptr_t)            = delete; // no empty state in view mode
    EMBED_CXX14_CONSTEXPR bool is_empty()           = delete; // no empty state in view mode
    EMBED_CXX14_CONSTEXPR explicit operator bool()  = delete; // no empty state in view mode
    void clear()                                    = delete; // no empty state in view mode
    core_components_impl& operator=(std::nullptr_t) = delete; // no empty state in view mode
    EMBED_TEMPLATE(typename T)
      EMBED_REQUIRES(
        (!std::is_pointer<T>::value)
        && (!is_constant_wrapper<T>::value)
        && (!is_convertible_from_specialization<Self, T>::value)
      )
    core_components_impl& operator=(T)              = delete;

    // Swap the contents of two function objects. (View mode)
    void swap(core_components_impl& fn_raw) noexcept {
      auto& self = static_cast<Self&>(*this);
      auto& fn = static_cast<Self&>(fn_raw);
      std::swap(self.m_erasure, fn.m_erasure);
      std::swap(self.m_command, fn.m_command);
    }
  };

} // end namespace crtp_mixins

  /**
   * @brief   Lightweight and heap-free wrapper for callable objects.
   *
   * @tparam  BufferSize  Size of the internal storage (in bytes).
   * @tparam  Alignment   Alignment of the internal storage (in bytes).
   * @tparam  Config      Attributes of the wrapper. See @ref `config_package`.
   * @tparam  Signature   The signature of the wrapper, e.g., `Ret(Args...)`.
   *
   * @note    Member variables are defined in @ref `member_variable_impl`.
   *          Method `operator()` is defined in @ref `operator_call_impl`.
   *          Method `operator*` is defined in @ref `operator_dereference_impl`.
   */
  template <std::size_t BufferSize, std::size_t Alignment, typename Config, typename Signature>
  class EMBED_DETAIL_FORCE_EBO function {
    static_assert(always_false<Config>::value, "Template arguments are invalid.");
  };

  /// Specialization for owning function wrappers. ( @b IsView = @a false )
  template <std::size_t Buf, std::size_t Align, typename Sig, bool Cp, bool Tr, bool AsNt>
  class EMBED_DETAIL_FORCE_EBO function<Buf, Align, config_package<Cp, false, Tr, AsNt>, Sig> final
    : public crtp_mixins::assignment_self_clear<
        function<Buf, Align, config_package<Cp, false, Tr, AsNt>, Sig>,
        config_package<Cp, false, Tr, AsNt>, false
      >,
      protected crtp_mixins::member_variable_impl<
        Buf, Align, config_package<Cp, false, Tr, AsNt>, Sig
      >,
      public crtp_mixins::core_components_impl<
        false, config_package<Cp, false, Tr, AsNt>, Sig,
        function<Buf, Align, config_package<Cp, false, Tr, AsNt>, Sig>
      >,
      public crtp_mixins::operator_call_impl<
        false, Sig, function<Buf, Align, config_package<Cp, false, Tr, AsNt>, Sig>
      >,
      public crtp_mixins::operator_dereference_impl<
        Sig, function<Buf, Align, config_package<Cp, false, Tr, AsNt>, Sig>, false
      >,
      public crtp_mixins::lifetime_operations_impl<
        false, Cp, config_package<Cp, false, Tr, AsNt>,
        function<Buf, Align, config_package<Cp, false, Tr, AsNt>, Sig>
      >
  {
  private:
    template <std::size_t, std::size_t, typename, typename>
    friend class function;

    template <bool, typename, typename>
    friend struct crtp_mixins::operator_call_impl;

    template <typename, typename>
    friend struct crtp_mixins::copy_impl;
    template <typename, typename>
    friend struct crtp_mixins::move_impl;
    template <typename, typename, bool>
    friend struct crtp_mixins::assignment_self_clear;

    template <typename, typename, bool, typename>
    friend struct crtp_mixins::operator_dereference_impl;

    template <bool, typename, typename, typename>
    friend struct crtp_mixins::core_components_impl;

    using Cfg             = config_package<Cp, false, Tr, AsNt>;
    using Base_SelfClear  = crtp_mixins::assignment_self_clear<function, Cfg, false>;
    using Base_MemberVar  = crtp_mixins::member_variable_impl<Buf, Align, Cfg, Sig>;
    using Base_CoreCompo  = crtp_mixins::core_components_impl</*IsView*/false, Cfg, Sig, function>;
    using Base_Lifetime   = crtp_mixins::lifetime_operations_impl<false, Cp, Cfg, function>;

    using erasure_t = typename Base_MemberVar::erasure_t;
    using command_t = typename Base_MemberVar::command_t;

    using Base_MemberVar::m_erasure;
    using Base_MemberVar::m_command;

    template <typename T>     // [func.wrap.move.ctor]/1 is-callable-from
    using is_callable_from    = is_callable_from_impl<T, Sig>;
    template <typename... T>  // [func.wrap.ref.ctor]/1 is-invocable-using
    using is_invocable_using  = is_invocable_using_impl<Sig, args_package<T...>>;

    template <typename T>
    using add_cv_like_sig_t     = typename unwrap_signature<Sig>::template add_cv_like<T>;
    template <typename T>
    using add_cvref_like_sig_t  = typename unwrap_signature<Sig>::template add_cvref_like<T>;

    static constexpr bool internal_is_copyable = Cp;

  public:
#if EMBED_CXX_VERSION >= 202002L && defined(__cpp_concepts) && __cpp_concepts >= 202002L
    // No `Base_MemberVar` to avoid redundant clone.
    function(const function& other) noexcept(Cfg::assertNoThrow)
      requires std::is_copy_constructible_v<Base_Lifetime>
    : Base_MemberVar(crtp_mixins::init::nothing{}),
      Base_CoreCompo(),
      Base_Lifetime(other)
    {}

    function& operator=(const function& other) noexcept(Cfg::assertNoThrow)
      requires std::is_copy_assignable_v<Base_Lifetime>
    {
      Base_SelfClear::operator=(other);
      Base_Lifetime::operator=(other);
      return *this;
    }
#else // ^^^ C++ >= 20 / C++ < 20 vvv
    function(const function&)             = default;
    function& operator=(const function&)  = default;
#endif

    // No `Base_MemberVar` to avoid redundant clone.
    function(function&& other) noexcept(Cfg::assertNoThrow)
    : Base_MemberVar(crtp_mixins::init::nothing{}),
      Base_CoreCompo(),
      Base_Lifetime(std::move(other))
    {}

    function& operator=(function&& other) noexcept(Cfg::assertNoThrow) {
      Base_SelfClear::operator=(std::move(other));
      Base_Lifetime::operator=(std::move(other));
      return *this;
    }

    ~function() { m_command.destroy(&m_erasure); }

    function() noexcept
    : Base_MemberVar(crtp_mixins::init::one_byte{}),
      Base_CoreCompo(nullptr)
    {}

    function(std::nullptr_t) noexcept
    : Base_MemberVar(crtp_mixins::init::one_byte{}),
      Base_CoreCompo(nullptr)
    {}

    // Overload the function specifically for the case where nullptr is
    // passed as a parameter, in order to improve the program's running
    // efficiency. (Using the `swap` method would be much slower.)
    function& operator=(std::nullptr_t) noexcept {
      if (!this->is_empty()) { this->clear(); }
      return *this;
    }

    // Use `placement new` to create new functor during construction. (Copy)
    // From `function<Buffer_small, ...>` to `function<Buffer_big, ...>`.
    EMBED_TEMPLATE(std::size_t FSize, std::size_t FAlign, typename FCfg, typename FSig)
      EMBED_REQUIRES(
        function<FSize, FAlign, FCfg, FSig>::internal_is_copyable
        && is_convertible_from_specialization<function, function<FSize, FAlign, FCfg, FSig>>::value
      )
    function(const function<FSize, FAlign, FCfg, FSig>& other)
      noexcept(is_cfg_noexcept<Cfg>::value && is_cfg_noexcept<FCfg>::value)
      : Base_MemberVar(crtp_mixins::init::one_byte{})
    {
      if (other.is_empty()) {
        m_command.set_empty();
      } else {
        other.m_command.clone(&m_erasure, &other.m_erasure);
        aligned_memcpy(&m_command, &other.m_command, sizeof(command_t));
      }
    }

    // Use `placement new` to create new functor during construction. (Move)
    // From `function<Buffer_small, ...>` to `function<Buffer_big, ...>`.
    EMBED_TEMPLATE(std::size_t FSize, std::size_t FAlign, typename FCfg, typename FSig)
      EMBED_REQUIRES(
        is_convertible_from_specialization<function, function<FSize, FAlign, FCfg, FSig>>::value
      )
    function(function<FSize, FAlign, FCfg, FSig>&& other)
      noexcept(is_cfg_noexcept<Cfg>::value && is_cfg_noexcept<FCfg>::value)
      : Base_MemberVar(crtp_mixins::init::one_byte{})
    {
      if (other.is_empty()) {
        m_command.set_empty();
      } else {
        other.m_command.move(&m_erasure, &other.m_erasure);
        aligned_memcpy(&m_command, &other.m_command, sizeof(command_t));
        other.m_command.destroy(&other.m_erasure);
        other.m_command.set_empty();
      }
    }

    /// @brief Builds a Fn that targets a copy/move of the incoming function object.
    /// @param functor - A callable object with parameters of type `Args...`
    /// and returns a value convertible to `Ret`. (The Signature is `Ret(Args...)`)
    EMBED_TEMPLATE(typename Functor, typename DecFn = decay_t<Functor>)
      EMBED_REQUIRES(
        (!is_convertible_from_specialization<function, DecFn>::value)
        && (!is_self<Functor, function>::value)
        && (!is_in_place_type<DecFn>::value)
        && is_callable_from<DecFn>::value
      )
    function(Functor&& functor)
      noexcept(std::is_nothrow_constructible<DecFn, Functor>::value)
      : Base_MemberVar(crtp_mixins::init::one_byte{})
    {
      (void)assertions_for_functor<Buf, Cfg, Sig, Functor, Functor&&, erasure_t>{};

      if (check_not_empty::not_empty(functor)) {
        m_command.template init<>(&m_erasure, std::forward<Functor>(functor));
      } else {
        m_command.set_empty();
      }
    }

#if EMBED_CXX_VERSION >= 201703L

    /// @brief In-place constructs the Fn within the internal storage with specified arguments.
    /// @param args - The arguments for constructing the Fn.
    EMBED_TEMPLATE(typename Fn, typename... CArgs)
      EMBED_REQUIRES(
        std::is_constructible<Fn, CArgs...>::value
        && is_callable_from<Fn>::value
      )
    explicit function(std::in_place_type_t<Fn>, CArgs&&... args)
      noexcept(std::is_nothrow_constructible<Fn, CArgs...>::value)
    {
      // Mandates.
      static_assert(std::is_same<Fn, decay_t<Fn>>::value, "decay_t<Fn> should be the same type as Fn.");
      (void)assertions_for_functor<Buf, Cfg, Sig, Fn, Fn, erasure_t>{};

      m_command.template emplace_init<Fn>(&m_erasure, std::forward<CArgs>(args)...);
    }

    /// @brief In-place constructs the Fn within the internal storage with init_list and specified arguments.
    /// @param il - The initializer_list for constructing the Fn.
    /// @param args - The arguments for constructing the Fn.
    EMBED_TEMPLATE(typename Fn, typename U, typename... CArgs)
      EMBED_REQUIRES(
        std::is_constructible<Fn, std::initializer_list<U>&, CArgs...>::value
        && is_callable_from<Fn>::value
      )
    explicit function(std::in_place_type_t<Fn>, std::initializer_list<U> il, CArgs&&... args)
      noexcept(std::is_nothrow_constructible<Fn, std::initializer_list<U>&, CArgs...>::value)
    {
      // Mandates.
      static_assert(std::is_same<Fn, decay_t<Fn>>::value, "decay_t<Fn> should be the same type as Fn.");
      (void)assertions_for_functor<Buf, Cfg, Sig, Fn, Fn, erasure_t>{};

      m_command.template emplace_init<Fn>(&m_erasure, il, std::forward<CArgs>(args)...);
    }

#endif // C++ >= 17

#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L
  private:
    /// @private `true` if the `Sig` is qualified with `&&`.
    static constexpr bool RightRef = unwrap_signature<Sig>::hasRRef;
  public:

    /// @implements <https://wg21.link/P2511>
    // Create owning function wrapper with given `std::constant_wrapper` and object params.
    template <auto Val, typename Fn, typename Obj, typename Obj_cv = add_cv_like_sig_t<decay_t<Obj>>>
      requires is_invocable_using<const Fn&, conditional_t<RightRef, Obj_cv&&, Obj_cv&>>::value
      && is_invocable_using<const Fn&, add_cvref_like_sig_t<decay_t<Obj>>>::value
    function(std::constant_wrapper<Val, Fn>, Obj&& obj)
      noexcept(std::is_nothrow_constructible_v<Obj_cv, Obj&&>)
    {
      using Cw = std::constant_wrapper<Val, Fn>;

      // Mandates.
      (void)assertions_for_functor<Buf, Cfg, Sig, Obj, Obj&&, erasure_t>{};
      if constexpr (std::is_pointer_v<Fn> || std::is_member_pointer_v<Fn>) {
        /// @bug GCC bug 100313: <https://gcc.gnu.org/bugzilla/show_bug.cgi?id=100313>.
        /// When using `-fsanitize=undefined` or `-fsanitize=null` with GCC, pointers to inline
        /// free functions and pointers to member functions are not considered constant expressions.
        static_assert(Cw::value != nullptr, "Cannot create fn from null constant_wrapper.");
      }

      m_command.template cw_init<Cw>(&m_erasure, std::forward<Obj>(obj));
    }

    /// @implements <https://wg21.link/P2511>
    // Create owning function wrapper with given `std::constant_wrapper` and in-place object params.
    template <auto Val, typename Fn, typename Obj, typename... CArgs,
      typename Obj_cv = add_cv_like_sig_t<Obj>>
        requires std::is_constructible_v<Obj, CArgs...>
        && is_invocable_using<const Fn&, conditional_t<RightRef, Obj_cv&&, Obj_cv&>>::value
        && is_invocable_using<const Fn&, add_cvref_like_sig_t<decay_t<Obj>>>::value
    explicit function(std::constant_wrapper<Val, Fn>, std::in_place_type_t<Obj>, CArgs&&... args)
      noexcept(std::is_nothrow_constructible_v<Obj, CArgs...>)
    {
      using Cw = std::constant_wrapper<Val, Fn>;

      // Mandates.
      static_assert(std::is_same_v<Obj, decay_t<Obj>>, "decay_t<Obj> should be the same type as Obj.");
      (void)assertions_for_functor<Buf, Cfg, Sig, Obj, Obj, erasure_t>{};
      if constexpr (std::is_pointer_v<Fn> || std::is_member_pointer_v<Fn>) {
        /// @bug GCC bug 100313.
        static_assert(Cw::value != nullptr, "Cannot create fn from null constant_wrapper.");
      }

      m_command.template cw_inplace_init<Cw, Obj>(&m_erasure, std::forward<CArgs>(args)...);
    }

    /// @implements <https://wg21.link/P2511>
    // Create owning function wrapper with given `std::constant_wrapper` and in-place object params.
    // The object is constructed in-place from `std::initializer_list` and the specified arguments.
    template <auto Val, typename Fn, typename Obj, typename... CArgs, typename U,
      typename Obj_cv = add_cv_like_sig_t<Obj>>
        requires std::is_constructible_v<Obj, std::initializer_list<U>&, CArgs...>
        && is_invocable_using<const Fn&, conditional_t<RightRef, Obj_cv&&, Obj_cv&>>::value
        && is_invocable_using<const Fn&, add_cvref_like_sig_t<decay_t<Obj>>>::value
    explicit function(std::constant_wrapper<Val, Fn>, std::in_place_type_t<Obj>,
        std::initializer_list<U> il, CArgs&&... args)
      noexcept(std::is_nothrow_constructible_v<Obj, decltype(il)&, CArgs...>)
    {
      using Cw = std::constant_wrapper<Val, Fn>;

      // Mandates.
      static_assert(std::is_same_v<Obj, decay_t<Obj>>, "decay_t<Obj> should be the same type as Obj.");
      (void)assertions_for_functor<Buf, Cfg, Sig, Obj, Obj, erasure_t>{};
      if constexpr (std::is_pointer_v<Fn> || std::is_member_pointer_v<Fn>) {
        /// @bug GCC bug 100313.
        static_assert(Cw::value != nullptr, "Cannot create fn from null constant_wrapper.");
      }

      m_command.template cw_inplace_init<Cw, Obj>(&m_erasure, il, std::forward<CArgs>(args)...);
    }

#endif // C++ >= 26

    // The return type.
    using result_type = typename unwrap_signature<Sig>::ret;

    /// @brief Get the buffer size.
    EMBED_NODISCARD EMBED_INLINE static constexpr std::size_t
    get_buffer_size() noexcept { return Buf; }

    /// @brief Get the alignment.
    EMBED_NODISCARD EMBED_INLINE static constexpr std::size_t
    get_alignment() noexcept { return Align; }

    /// @brief Return `true` if the function is copyable.
    EMBED_NODISCARD EMBED_INLINE static constexpr bool
    is_copyable() noexcept { return internal_is_copyable; }
  };

  /// Specialization for non-owning function wrappers. ( @b IsView = @a true )
  template <std::size_t Buf, std::size_t Align, typename Sig, bool Cp, bool Tr, bool AsNt>
  class EMBED_DETAIL_FORCE_EBO function<Buf, Align, config_package<Cp, true, Tr, AsNt>, Sig> final
    : protected crtp_mixins::member_variable_impl<
        Buf, Align, config_package<Cp, true, Tr, AsNt>, Sig
      >,
      public crtp_mixins::core_components_impl<
        true, config_package<Cp, true, Tr, AsNt>, Sig,
        function<Buf, Align, config_package<Cp, true, Tr, AsNt>, Sig>
      >,
      public crtp_mixins::operator_call_impl<
        true, Sig, function<Buf, Align, config_package<Cp, true, Tr, AsNt>, Sig>
      >,
      public crtp_mixins::operator_dereference_impl<
        Sig, function<Buf, Align, config_package<Cp, true, Tr, AsNt>, Sig>, true
      >
  {
  private:
    template <std::size_t, std::size_t, typename, typename>
    friend class function;

    template <bool, typename, typename>
    friend struct crtp_mixins::operator_call_impl;

    template <typename, typename, bool, typename>
    friend struct crtp_mixins::operator_dereference_impl;

    template <bool, typename, typename, typename>
    friend struct crtp_mixins::core_components_impl;

    using Cfg            = config_package<Cp, true, Tr, AsNt>;
    using Base_MemberVar = crtp_mixins::member_variable_impl<Buf, Align, Cfg, Sig>;
    using Base_CoreCompo = crtp_mixins::core_components_impl</*IsView*/true, Cfg, Sig, function>;

    using erasure_t = typename Base_MemberVar::erasure_t;
    using command_t = typename Base_MemberVar::command_t;

    using Base_MemberVar::m_erasure;
    using Base_MemberVar::m_command;

    template <typename... T> // [func.wrap.ref.ctor]/1 is-invocable-using
    using is_invocable_using = is_invocable_using_impl<Sig, args_package<T...>>;

    template <typename T>
    using add_cv_like_sig_t = typename unwrap_signature<Sig>::template add_cv_like<T>;

    // Non-owning function wrapper is unconditionally copyable.
    static constexpr bool internal_is_copyable = true;

  public:
    function()                = delete; // no empty state in view mode
    function(std::nullptr_t)  = delete; // no empty state in view mode

    // Use `placement new` to create new functor during construction. (Copy)
    // From `function<Buffer_small, ...>` to `function<Buffer_big, ...>`.
    EMBED_TEMPLATE(std::size_t FSize, std::size_t FAlign, typename FCfg, typename FSig)
      EMBED_REQUIRES(
        is_convertible_from_specialization<function, function<FSize, FAlign, FCfg, FSig>>::value
      )
    function(const function<FSize, FAlign, FCfg, FSig>& other)
      noexcept(is_cfg_noexcept<FCfg>::value)
      : Base_MemberVar(crtp_mixins::init::one_byte{})
    {
      aligned_memcpy(&m_erasure, &other.m_erasure, sizeof(erasure_type::ErasureRefStorage));
      aligned_memcpy(&m_command, &other.m_command, sizeof(command_t));
    }

    /// @brief Builds a function reference from function pointer.
    /// @param function_ptr - A function pointer that is NOT a null pointer.
    EMBED_TEMPLATE(typename Func)
      EMBED_REQUIRES(
        std::is_function<Func>::value
        && is_invocable_using<Func>::value
      )
    function(EMBED_DETAIL_NONNULL(Func*) function_ptr) noexcept {
      (void)assertions_for_functor<Buf, Cfg, Sig, Func*, Func*&&, erasure_t>{};

      EMBED_DETAIL_ASSERT_MESSAGE(function_ptr != nullptr, "function pointer cannot be nullptr.");

      m_command.template init</* IsStoredOrigin = */ true>(
        &m_erasure, std::forward<Func*>(function_ptr));
    }

    /// @brief Builds a function reference from given functor.
    /// @param functor - A callable object with parameters of type `Args...`
    /// and returns a value convertible to `Ret`. (The Signature is `Ret(Args...)`)
    EMBED_TEMPLATE(typename Functor, typename Tp = remove_reference_t<Functor>)
      EMBED_REQUIRES(
        (!is_self<Functor, function>::value)
        && (!is_convertible_from_specialization<function, remove_cv_t<Tp>>::value)
        && (!std::is_member_pointer<Tp>::value)
        && is_invocable_using<add_cv_like_sig_t<Tp>&>::value
      )
    EMBED_CXX20_CONSTEXPR function(Functor&& functor EMBED_DETAIL_LIFETIMEBOUND) noexcept
      : Base_MemberVar()
    {
      (void)assertions_for_functor<Buf, Cfg, Sig, Functor, Functor&&, erasure_t>{};

      m_command.template init</* IsStoredOrigin = */ false>(
        &m_erasure, std::forward<Functor>(functor));
    }

#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L

    // Create function reference with given `std::constant_wrapper` param.
    template <auto Val, typename Fn>
      requires is_invocable_using<const Fn&>::value
    constexpr function(std::constant_wrapper<Val, Fn>) noexcept
      : Base_MemberVar()
    {
      using Cw = std::constant_wrapper<Val, Fn>;

      // Mandates.
      if constexpr (std::is_pointer_v<Fn> || std::is_member_pointer_v<Fn>) {
        /// @bug GCC bug 100313.
        static_assert(Cw::value != nullptr, "Cannot create fn_ref from null constant_wrapper.");
      }

      m_command.template cw_init<Cw>();
    }

    // Create function reference with given `std::constant_wrapper` and object params.
    template <auto Val, typename Fn, typename Obj>
      requires (!std::is_rvalue_reference_v<Obj&&>)
        && is_invocable_using<const Fn&, add_cv_like_sig_t<remove_reference_t<Obj>>&>::value
    constexpr function(std::constant_wrapper<Val, Fn>, Obj&& obj) noexcept
      : Base_MemberVar()
    {
      using Cw = std::constant_wrapper<Val, Fn>;

      // Mandates.
      if constexpr (std::is_pointer_v<Fn> || std::is_member_pointer_v<Fn>) {
        /// @bug GCC bug 100313.
        static_assert(Cw::value != nullptr, "Cannot create fn_ref from null constant_wrapper.");
      }

      m_command.template cw_init<Cw, /*CallPointer*/false>(&m_erasure, std::addressof(obj));
    }

    // Create function reference with given `std::constant_wrapper` and pointer params.
    template <auto Val, typename Fn, typename Obj, typename Obj_cv = add_cv_like_sig_t<Obj>>
      requires std::is_convertible_v<Obj*, Obj_cv*>
        && is_invocable_using<const Fn&, Obj_cv*>::value
    constexpr function(std::constant_wrapper<Val, Fn>, Obj* obj) noexcept
      : Base_MemberVar()
    {
      using Cw = std::constant_wrapper<Val, Fn>;

      // Mandates.
      if constexpr (std::is_pointer_v<Fn> || std::is_member_pointer_v<Fn>) {
        /// @bug GCC bug 100313.
        static_assert(Cw::value != nullptr, "Cannot create fn_ref from null constant_wrapper.");
      }
      if constexpr (std::is_member_pointer_v<Fn>) {
        EMBED_DETAIL_ASSERT_MESSAGE(obj != nullptr, "object pointer cannot be nullptr.");
      }

      m_command.template cw_init<Cw, /*CallPointer*/true>(&m_erasure, obj);
    }

#endif // C++ >= 26

    // Import `= delete` methods.
    using Base_CoreCompo::operator=;

    // The return type.
    using result_type = typename unwrap_signature<Sig>::ret;

    /// @brief Get the buffer size.
    EMBED_NODISCARD EMBED_INLINE static constexpr std::size_t
    get_buffer_size() noexcept { return Buf; }

    /// @brief Get the alignment.
    EMBED_NODISCARD EMBED_INLINE static constexpr std::size_t
    get_alignment() noexcept { return Align; }

    /// @brief Return `true` if the function is copyable.
    EMBED_NODISCARD EMBED_INLINE static constexpr bool
    is_copyable() noexcept { return internal_is_copyable; }
  };

  // `true` if the wrapper has no target, `false` otherwise. (noexcept)
  EMBED_TEMPLATE(std::size_t Buf, std::size_t Align, typename Cfg, typename Sig)
    EMBED_REQUIRES((!Cfg::isView)) // no empty state in view mode
  EMBED_NODISCARD constexpr bool
  operator==(const function<Buf, Align, Cfg, Sig>& fn, std::nullptr_t) noexcept {
    return fn.is_empty();
  }

  // `true` if the wrapper has no target, `false` otherwise. (noexcept)
  EMBED_TEMPLATE(std::size_t Buf, std::size_t Align, typename Cfg, typename Sig)
    EMBED_REQUIRES((!Cfg::isView)) // no empty state in view mode
  EMBED_NODISCARD constexpr bool
  operator==(std::nullptr_t, const function<Buf, Align, Cfg, Sig>& fn) noexcept {
    return fn.is_empty();
  }

  // `true` if the wrapper does have target, `false` otherwise. (noexcept)
  EMBED_TEMPLATE(std::size_t Buf, std::size_t Align, typename Cfg, typename Sig)
    EMBED_REQUIRES((!Cfg::isView)) // no empty state in view mode
  EMBED_NODISCARD constexpr bool
  operator!=(const function<Buf, Align, Cfg, Sig>& fn, std::nullptr_t) noexcept {
    return !fn.is_empty();
  }

  // `true` if the wrapper does have target, `false` otherwise. (noexcept)
  EMBED_TEMPLATE(std::size_t Buf, std::size_t Align, typename Cfg, typename Sig)
    EMBED_REQUIRES((!Cfg::isView)) // no empty state in view mode
  EMBED_NODISCARD constexpr bool
  operator!=(std::nullptr_t, const function<Buf, Align, Cfg, Sig>& fn) noexcept {
    return !fn.is_empty();
  }

  // Exchange the function wrapper `a` with the wrapper `b`.
  template <std::size_t Buf, std::size_t Align, typename Cfg, typename Sig>
  void swap(function<Buf, Align, Cfg, Sig>& a, function<Buf, Align, Cfg, Sig>& b)
    noexcept(noexcept(a.swap(b)))
  { a.swap(b); }

  // Make a function.
  template <typename Fn, bool NoThrow, typename... CArgs>
  EMBED_CXX20_CONSTEXPR inline
  Fn make_function_impl(CArgs&&... args) noexcept(NoThrow) {
    static_assert(is_ebd_fn<Fn>::value,
      "Fn must be the alias of `ebd::detail::function`.");
    return Fn{std::forward<CArgs>(args)...};
  }

} // end namespace detail


/**
 * @brief Basic polymorphic function wrapper.
 *
 * This alias provides the most flexible way to instantiate a function wrapper
 * by directly specifying all configuration parameters. It is intended for
 * advanced use cases where none of the predefined aliases (`fn`, `unique_fn`,
 * `classic_fn`, `fn_ref`) satisfy the required combination of copyability,
 * view semantics, exception behavior, and no-throw assertions.
 *
 * @tparam Signature              Function signature, e.g., `void(int, char)`,
 *                                `int(int, float) const`, `void() &&`, etc.
 *
 * @tparam BufferSize             Size of the internal storage (in bytes).
 *                                The value will be automatically aligned.
 *
 * @tparam Alignment              Alignment of the internal storage (in bytes).
 *
 * @tparam IsCopyable             If `true`, the stored callable object must be
 *                                copy-constructible; otherwise, the stored
 *                                callable object must be move-constructible.
 *
 * @tparam IsView                 If `true`, the wrapper acts as a non-owning
 *                                view (no copy/move/destroy of the target).
 *                                The stored object is either stored directly
 *                                (if it is a function pointer) or by pointer.
 *                                *Empty state has been removed in view mode.*
 *
 * @tparam IsThrowing             If `true`, calling an empty wrapper throws
 *                                `std::bad_function_call` (if exceptions are
 *                                enabled); otherwise, `std::terminate` is
 *                                called. When @arg `IsView` is `true`, this
 *                                config argument will be ignored because there
 *                                is no empty state in view mode.
 *
 * @tparam AssertObjectNoThrow    If `true`, an owning wrapper additionally
 *                                requires the callable object's copy and move
 *                                constructors to be `noexcept`.
 *                                Violations trigger a `static_assert`.
 *
 * @note                          Prefer using the predefined aliases (`fn`,
 *                                `unique_fn`, `classic_fn`, `fn_ref`) unless you
 *                                need a combination not covered by them.
 *
 * @example                       A move-only, non-throwing wrapper:
 * ```cpp
 * template <typename Signature, std::size_t BufferSize, std::size_t Alignment>
 * using unique_safe_fn = ebd::basic_fn<Signature, BufferSize, Alignment,
 *                                      false, // IsCopyable
 *                                      false, // IsView
 *                                      false, // IsThrowing
 *                                      true>; // AssertObjectNoThrow
 * ```
 */
template <
  typename Signature,
  std::size_t BufferSize,
  std::size_t Alignment,
  bool IsCopyable,
  bool IsView,
  bool IsThrowing,
  bool AssertObjectNoThrow
>
using basic_fn = detail::function<
  /* BufferSize = */  detail::get_aligned_size<Alignment>(BufferSize),
  /* Alignment = */   Alignment,
  /* Config = */      detail::config_package<
    /* IsCopyable = */          IsCopyable,
    /* IsView = */              IsView,
    /* IsThrowing = */          IsThrowing,
    /* AssertObjectNoThrow = */ AssertObjectNoThrow>,
  /* Signature = */   Signature
>;

/// @brief Owning polymorphic copyable function wrapper.
/// @note Invoking the wrapper in an empty state calls `std::terminate`.
/// @tparam Signature - Function signature. Seems like `Ret(Args...)`.
/// @tparam BufferSize - Buffer size. Used for storing the callable object.
///         And the buffer size will be aligned automatically.
/// @tparam Alignment - Alignment size. Used for storing the callable object.
template <
  typename Signature,
  std::size_t BufferSize = detail::default_values::owning::buffer_size,
  std::size_t Alignment = detail::default_values::owning::alignment
>
using fn = basic_fn<
  /* Signature = */           Signature,
  /* BufferSize = */          BufferSize,
  /* Alignment = */           Alignment,
  /* IsCopyable = */          true,
  /* IsView = */              false,
  /* IsThrowing = */          false,
  /* AssertObjectNoThrow = */ false
>;

/// @brief Owning polymorphic function wrapper.
/// @note Invoking the wrapper in an empty state calls `std::terminate`.
/// @tparam Signature - Function signature. Seems like `Ret(Args...)`.
/// @tparam BufferSize - Buffer size. Used for storing the callable object.
///         And the buffer size will be aligned automatically.
/// @tparam Alignment - Alignment size. Used for storing the callable object.
template <
  typename Signature,
  std::size_t BufferSize = detail::default_values::owning::buffer_size,
  std::size_t Alignment = detail::default_values::owning::alignment
>
using unique_fn = basic_fn<
  /* Signature = */           Signature,
  /* BufferSize = */          BufferSize,
  /* Alignment = */           Alignment,
  /* IsCopyable = */          false,
  /* IsView = */              false,
  /* IsThrowing = */          false,
  /* AssertObjectNoThrow = */ false
>;

/// @brief Classic owning polymorphic function wrapper. (like `std::function`)
/// @throws `std::bad_function_call` if invoked in an empty state and exceptions
///         are enabled; otherwise, `std::terminate` is called.
/// @tparam Signature - Function signature. Seems like `Ret(Args...)`.
/// @tparam BufferSize - Buffer size. Used for storing the callable object.
///         And the buffer size will be aligned automatically.
/// @tparam Alignment - Alignment size. Used for storing the callable object.
template <
  typename Signature,
  std::size_t BufferSize = detail::default_values::owning::buffer_size,
  std::size_t Alignment = detail::default_values::owning::alignment
>
using classic_fn = basic_fn<
  /* Signature = */           Signature,
  /* BufferSize = */          BufferSize,
  /* Alignment = */           Alignment,
  /* IsCopyable = */          true,
  /* IsView = */              false,
  /* IsThrowing = */          true,
  /* AssertObjectNoThrow = */ false
>;

/// @brief Non-owning polymorphic function wrapper.
/// @note Empty state of this wrapper has been removed.
/// @tparam Signature - Function signature. Seems like `Ret(Args...)`.
template <typename Signature, std::size_t /*Unused*/ = 0, std::size_t /*Unused*/ = 0>
using fn_ref = basic_fn<
  /* Signature = */           Signature,
  /* BufferSize = */          detail::default_values::non_owning::buffer_size,
  /* Alignment = */           detail::default_values::non_owning::alignment,
  /* IsCopyable = */          true,
  /* IsView = */              true,
  /* IsThrowing = */          false,
  /* AssertObjectNoThrow = */ false
>;

/// @deprecated Use `fn_ref` instead.
template <typename Signature, std::size_t Unused = 0 /* Unused */>
using fn_view EMBED_DEPRECATED("Use fn_ref instead") = fn_ref<Signature>;

/// @deprecated Use `fn` instead.
template <typename Signature, std::size_t BufferSize = detail::default_values::owning::buffer_size>
using safe_fn EMBED_DEPRECATED("Use fn instead") = basic_fn<
  Signature, BufferSize, detail::default_values::owning::alignment, true, false, false, true>;

/// @brief make_fn[0]: Make function with specified signature for copyable functor.
/// @return `fn<Signature, sizeof(Functor), Alignment>`
EMBED_TEMPLATE(
  typename Signature, // [User specify] function signature.
  typename Functor,   // [Auto] Functor type.
  typename Class = detail::remove_cvref_t<Functor>,
  // [Auto] Get the nothrow guarantee in construction of functor.
  bool NoThrow = std::is_nothrow_constructible<detail::decay_t<Functor>, Functor>::value,
  std::size_t Alignment = detail::enough_alignment<alignof(Class)>::value
)
  EMBED_REQUIRES(
    // [Require] Functor cannot be the function pointer or pointer to member function.
    (std::is_class<Class>::value || std::is_union<Class>::value)
    // [Require] Functor must be copyable.
    && std::is_copy_constructible<Functor>::value
    // [Require] First template argument must be signature.
    && detail::unwrap_signature<Signature>::isSignature
  )
EMBED_NODISCARD inline fn<Signature, sizeof(Class), Alignment>
make_fn(Functor&& functor) noexcept(NoThrow) {
  return detail::make_function_impl<
    fn<Signature, sizeof(Class), Alignment>, /* NoThrow = */ NoThrow
  >(std::forward<Functor>(functor));
}

/// @brief make_fn[1]: Make function with specified signature for move-only functor.
/// @return `unique_fn<Signature, sizeof(Functor), Alignment>`
EMBED_TEMPLATE(
  typename Signature, // [User specify] function signature.
  typename Functor,   // [Auto] Functor type.
  // [Auto] Get the nothrow guarantee of functor.
  bool NoThrow = std::is_nothrow_move_constructible<Functor>::value,
  std::size_t Alignment = detail::enough_alignment<alignof(Functor)>::value
)
  EMBED_REQUIRES(
    // [Require] Functor must be movable.
    std::is_move_constructible<Functor>::value
    // [Require] Functor must be non-copyable.
    && (!std::is_copy_constructible<Functor>::value)
    // [Require] First template argument must be signature.
    && detail::unwrap_signature<Signature>::isSignature
  )
EMBED_NODISCARD inline unique_fn<Signature, sizeof(Functor), Alignment>
make_fn(Functor&& functor) noexcept(NoThrow) {
  return detail::make_function_impl<
    unique_fn<Signature, sizeof(Functor), Alignment>, NoThrow
  >(std::forward<Functor>(functor));
}

/// @brief make_fn[2]: Make an empty function with specified signature and buffer size.
/// @return `fn<Signature, BufferSize, Alignment>`
EMBED_TEMPLATE(
  typename Signature, // [User specify] function signature.
  std::size_t BufferSize = detail::default_values::owning::buffer_size,
  std::size_t Alignment = detail::default_values::owning::alignment
)
  EMBED_REQUIRES(
    // [Require] First template argument must be signature.
    detail::unwrap_signature<Signature>::isSignature
  )
EMBED_NODISCARD inline fn<Signature, BufferSize, Alignment>
make_fn(std::nullptr_t = nullptr) noexcept {
  return detail::make_function_impl<
    fn<Signature, BufferSize, Alignment>, /* NoThrow = */ true
  >(nullptr);
}

/// @brief make_fn[3]: Make function for function pointer. (auto deduce signature and buffer size)
/// @return `fn<Ret(Args...) const, sizeof(Ret(*)(Args...))>`
template <typename Ret, typename... Args>
EMBED_NODISCARD inline fn<Ret(Args...) const, sizeof(Ret(*)(Args...))>
make_fn(Ret (*func_ptr) (Args...)) noexcept {
  return detail::make_function_impl<
    fn<Ret(Args...) const, sizeof(Ret(*)(Args...))>,
    /* NoThrow = */ true
  >(func_ptr);
}
#if (EMBED_CXX_VERSION >= 201703L && \
    defined(__cpp_noexcept_function_type) && __cpp_noexcept_function_type >= 201510L)

/// @brief make_fn[3.5]: Make function for noexcept function pointer.
/// (auto deduce signature and buffer size; the `noexcept` qualifier is preserved)
/// @return `fn<Ret(Args...) const noexcept, sizeof(Ret(*)(Args...) noexcept)>`
template <typename Ret, typename... Args>
EMBED_NODISCARD inline fn<Ret(Args...) const noexcept, sizeof(Ret(*)(Args...) noexcept)>
make_fn(Ret (*func_ptr) (Args...) noexcept) noexcept {
  return detail::make_function_impl<
    fn<Ret(Args...) const noexcept, sizeof(Ret(*)(Args...) noexcept)>,
    /* NoThrow = */ true
  >(func_ptr);
}

#endif // C++ >= 17

/// @brief make_fn[4]: Make function for function pointer with specified signature.
/// @return `fn<Signature, sizeof(FunctionPtr)>`
EMBED_TEMPLATE(
  typename Signature, // [User specify] function signature.
  // [Auto] The type of the function pointer.
  typename FunctionPtr = typename detail::unwrap_signature<Signature>::pure_sig_noex*
)
  EMBED_REQUIRES(
    // [Require] First template argument must be signature.
    detail::unwrap_signature<Signature>::isSignature
    // [Require] The `FunctionPtr` must be the function pointer.
    && detail::is_function_ptr<FunctionPtr>::value
  )
EMBED_NODISCARD inline fn<Signature, sizeof(FunctionPtr)>
make_fn(FunctionPtr func_ptr) noexcept {
  return detail::make_function_impl<
    fn<Signature, sizeof(FunctionPtr)>,
    /* NoThrow = */ true
  >(func_ptr);
}

/// @brief make_fn[5]: Create a function from another function. (Copy)
/// @return `detail::function<Buf, Align, Cfg, Sig>`
template <std::size_t Buf, std::size_t Align, typename Cfg, typename Sig>
EMBED_NODISCARD inline detail::function<Buf, Align, Cfg, Sig>
make_fn(const detail::function<Buf, Align, Cfg, Sig>& fn)
noexcept(Cfg::isView || Cfg::assertNoThrow) {
  return detail::make_function_impl<
    detail::function<Buf, Align, Cfg, Sig>,
    /* NoThrow = */ Cfg::isView || Cfg::assertNoThrow
  >(fn);
}

/// @brief make_fn[6]: Create a function from another function. (Move)
/// @return `detail::function<Buf, Align, Cfg, Sig>`
template <std::size_t Buf, std::size_t Align, typename Cfg, typename Sig>
EMBED_NODISCARD inline detail::function<Buf, Align, Cfg, Sig>
make_fn(detail::function<Buf, Align, Cfg, Sig>&& fn)
noexcept(Cfg::isView || Cfg::assertNoThrow) {
  return detail::make_function_impl<
    detail::function<Buf, Align, Cfg, Sig>,
    /* NoThrow = */ Cfg::isView || Cfg::assertNoThrow
  >(std::move(fn));
}

/// @brief make_fn[7]: Make a function from lambda or unique-operator() functor.
/// @note Auto deduce signature and buffer size.
/// @return `fn<Signature, BufferSize, Alignment>` or
///         `unique_fn<Signature, BufferSize, Alignment>`
EMBED_TEMPLATE(
  typename Lambda, // [Auto] The lambda or functor that overloads operator() only once.
  // [Auto] The basic type of the functor.
  typename Class = detail::remove_cvref_t<Lambda>,
  // [Auto] The buffer size of functor.
  std::size_t BufferSize = sizeof(Class),
  // [Auto] The alignment size of functor.
  std::size_t Alignment = detail::enough_alignment<alignof(Class)>::value,
  // [Auto] The signature of functor.
  typename Signature = detail::get_unique_signature_t<Class>,
  // [Auto] The function type. (fn or unique_fn)
  typename Fn = detail::conditional_t<
    std::is_copy_constructible<Class>::value,
    fn<Signature, BufferSize, Alignment>, unique_fn<Signature, BufferSize, Alignment>
  >,
  // [Auto] Get the nothrow guarantee in construction of functor.
  bool NoThrow = std::is_nothrow_constructible<detail::decay_t<Lambda>, Lambda>::value
)
  EMBED_REQUIRES(
    // [Require] The functor must be unique callable.
    detail::is_unique_callable<Class>::value
    // [Require] The signature must be valid.
    && detail::unwrap_signature<Signature>::isSignature
    // [Require] The Lambda cannot be ebd::detail::function.
    && (!detail::is_ebd_fn<Class>::value)
  )
EMBED_NODISCARD inline Fn make_fn(Lambda&& fn) noexcept(NoThrow) {
  return detail::make_function_impl<Fn, NoThrow>(std::forward<Lambda>(fn));
}

#define EMBED_DETAIL_MAKE_FN_DEFINE(C, V, REF, NOEXCEPT)                          \
  template <typename Class, typename Ret, typename... Args>                       \
  EMBED_NODISCARD inline auto                                                     \
  make_fn(Ret(Class::* memfunc)(Args...) C V REF NOEXCEPT) noexcept               \
  -> fn<                                                                          \
    Ret(detail::get_qualified_with_t<int REF, C V Class>, Args...) const NOEXCEPT,\
    sizeof(memfunc)                                                               \
  > {                                                                             \
    using qualified_class_t = detail::get_qualified_with_t<int REF, C V Class>;   \
    using signature_t = Ret (qualified_class_t, Args...) const NOEXCEPT;          \
    using fn_t = fn<signature_t, sizeof(memfunc)>;                                \
    return detail::make_function_impl<fn_t, /* NoThrow = */ true>(memfunc);       \
  }

/// @brief make_fn[8]: Make function for pointer to member function.
/// (auto deduce signature and buffer size)
/// @return `fn<Ret(QualifiedClass, Args...) const NOEXCEPT, sizeof(memfunc)>`,
///         where `QualifiedClass` is `Class` with the member function's
///         cv/ref-qualifiers applied.
///         The deduced signature preserves the `noexcept` qualifier of the
///         member function when noexcept is part of the type system (C++17+).
EMBED_DETAIL_FN_EXPAND(EMBED_DETAIL_MAKE_FN_DEFINE)

#undef EMBED_DETAIL_MAKE_FN_DEFINE

/// @brief make_fn[9]: Make function for member function pointer with specified signature.
/// @return `fn<Signature, sizeof(MemFuncPtr)>`
EMBED_TEMPLATE(
  typename Signature, // [User specify] function signature.
  // [Auto] Deduce the type of member function pointer.
  typename MemFuncPtr = detail::get_member_fn_type_t<Signature>,
  // [Auto] Deduce the size of member function pointer.
  std::size_t BufferSize = sizeof(MemFuncPtr)
)
  EMBED_REQUIRES(
    // [Require] Signature must be valid.
    detail::unwrap_signature<Signature>::isSignature
    // [Require] Member function pointer must be valid.
    && std::is_member_function_pointer<MemFuncPtr>::value
  )
EMBED_NODISCARD inline fn<Signature, BufferSize>
make_fn(MemFuncPtr memfunc_ptr) noexcept {
  return detail::make_function_impl<
    fn<Signature, BufferSize>,
    /* NoThrow = */ true
  >(memfunc_ptr);
}

/// @brief make_fn[10]: Make function for pointer to member object.
/// @return `fn<Ret(Class&) const, sizeof(ptr_memobj)>`, where `Ret` is deduced
///         from invoking the member pointer with `Class&`. A `noexcept`
///         qualifier is added when the member access and the conversion to
///         `Ret` cannot throw (C++17+).
template <typename Class, typename T,
  typename Ret = typename detail::invoke_result<T Class::*, Class&>::type>
EMBED_NODISCARD inline auto make_fn(T Class::* ptr_memobj) noexcept
-> fn<Ret(Class&) const EMBED_CXX17_NOEXCEPT_(
    detail::is_nothrow_invocable_r<Ret, T Class::*, Class&>::value), sizeof(ptr_memobj)> {
  return detail::make_function_impl<
    fn<Ret(Class&) const EMBED_CXX17_NOEXCEPT_(
      detail::is_nothrow_invocable_r<Ret, T Class::*, Class&>::value), sizeof(ptr_memobj)>,
    /* NoThrow = */ true
  >(ptr_memobj);
}

#if EMBED_CXX_VERSION >= 201703L

/// @brief make_fn[11]: In-place make function.
/// @return `fn<Auto-Deduction>` or `unique_fn<Auto-Deduction>`
template <typename Functor, typename... CArgs>
EMBED_NODISCARD inline auto make_fn(std::in_place_type_t<Functor>, CArgs&&... args)
noexcept(std::is_nothrow_constructible<Functor, CArgs...>::value) {
  using deduction_wrapper = decltype(make_fn(std::declval<Functor>()));
  using signature = typename detail::is_ebd_fn<deduction_wrapper>::signature;
  static constexpr std::size_t buffer_size = sizeof(Functor);
  static constexpr std::size_t alignment = detail::enough_alignment<alignof(Functor)>::value;

  using Fn = detail::conditional_t<
    std::is_copy_constructible<Functor>::value,
    ebd::fn<signature, buffer_size, alignment>,
    ebd::unique_fn<signature, buffer_size, alignment>>;

  return detail::make_function_impl<
    Fn, std::is_nothrow_constructible<Functor, CArgs...>::value
  >(std::in_place_type<Functor>, std::forward<CArgs>(args)...);
}

/// @brief make_fn[11.5]: In-place make function. (std::initializer_list)
/// @return `fn<Auto-Deduction>` or `unique_fn<Auto-Deduction>`
template <typename Functor, typename U, typename... CArgs>
EMBED_NODISCARD inline auto
make_fn(std::in_place_type_t<Functor>, std::initializer_list<U> il, CArgs&&... args)
noexcept(std::is_nothrow_constructible<Functor, std::initializer_list<U>&, CArgs...>::value) {
  using deduction_wrapper = decltype(make_fn(std::declval<Functor>()));
  using signature = typename detail::is_ebd_fn<deduction_wrapper>::signature;
  static constexpr std::size_t buffer_size = sizeof(Functor);
  static constexpr std::size_t alignment = detail::enough_alignment<alignof(Functor)>::value;

  using Fn = detail::conditional_t<
    std::is_copy_constructible<Functor>::value,
    ebd::fn<signature, buffer_size, alignment>,
    ebd::unique_fn<signature, buffer_size, alignment>>;

  return detail::make_function_impl<
    Fn, std::is_nothrow_constructible<Functor, std::initializer_list<U>&, CArgs...>::value
  >(std::in_place_type<Functor>, il, std::forward<CArgs>(args)...);
}

#endif // C++ >= 17

#if defined(__cpp_lib_constant_wrapper) && __cpp_lib_constant_wrapper >= 202603L

/// @brief make_fn[12]: Make function from `std::cw<fn>`.
/// @return `fn<Auto-Deduction>`
template <auto Val, typename Fn>
EMBED_NODISCARD auto make_fn(std::constant_wrapper<Val, Fn>) noexcept {
  using signature = typename detail::is_ebd_fn<decltype(make_fn(std::declval<Fn>()))>::signature;
  using Cw = std::constant_wrapper<Val, Fn>;
  static constexpr std::size_t buffer_size = sizeof(Cw);
  static constexpr std::size_t alignment = detail::enough_alignment<alignof(Cw)>::value;

  return detail::make_function_impl<
    /* Fn = */ fn<signature, buffer_size, alignment>, /* NoThrow = */ true
  >(Cw{});
}

/// @brief make_fn[13]: Make function from `std::cw<callable>` and `obj`/`&obj`, binding the first parameter.
/// @return `fn<Auto-Deduction>` or `unique_fn<Auto-Deduction>`
template <auto Val, typename Fn, typename Tp,
  typename DecTp = detail::decay_t<Tp>,
  typename Deduction = decltype(make_fn(std::declval<Fn>())),
  typename RawSignature = typename detail::is_ebd_fn<Deduction>::signature,
  typename Signature = detail::skip_first_param_sig_t<RawSignature, detail::remove_cvref_t<Fn>>,
  typename Result = detail::conditional_t<
    std::is_copy_constructible<DecTp>::value,
    ebd::fn<Signature, sizeof(DecTp), detail::enough_alignment<alignof(DecTp)>::value>,
    ebd::unique_fn<Signature, sizeof(DecTp), detail::enough_alignment<alignof(DecTp)>::value>>,
  bool NoThrow = std::is_nothrow_constructible_v<DecTp, Tp&&>>
EMBED_NODISCARD Result make_fn(std::constant_wrapper<Val, Fn>, Tp&& obj) noexcept(NoThrow) {
  return detail::make_function_impl<Result, NoThrow>(
    std::constant_wrapper<Val, Fn>{}, std::forward<Tp>(obj));
}

/// @brief make_fn[14]: Make function from `std::cw<callable>` and in-place constructed object.
/// @return `fn<Auto-Deduction>` or `unique_fn<Auto-Deduction>`
template <auto Val, typename Fn, typename Obj, typename... CArgs,
  bool NoThrow = std::is_nothrow_constructible_v<Obj, CArgs...>>
EMBED_NODISCARD auto make_fn(std::constant_wrapper<Val, Fn>, std::in_place_type_t<Obj>, CArgs&&... args)
noexcept(NoThrow) {
  using namespace detail;
  using sig_raw = typename is_ebd_fn<decltype(make_fn(std::declval<Fn>()))>::signature;
  using signature = skip_first_param_sig_t<sig_raw, remove_cvref_t<Fn>>;
  using Cw = std::constant_wrapper<Val, Fn>;
  using Ip = std::in_place_type_t<Obj>;
  static constexpr std::size_t buffer_size = sizeof(Obj);
  static constexpr std::size_t alignment = enough_alignment<alignof(Obj)>::value;

  using FnWrapper = conditional_t<
    std::is_copy_constructible<Obj>::value,
    ebd::fn<signature, buffer_size, alignment>,
    ebd::unique_fn<signature, buffer_size, alignment>>;

  return make_function_impl<FnWrapper, NoThrow>(Cw{}, Ip{}, std::forward<CArgs>(args)...);
}

/// @brief make_fn[15]: Make function from `std::cw<callable>` and in-place constructed object.
/// (std::initializer_list)
/// @return `fn<Auto-Deduction>` or `unique_fn<Auto-Deduction>`
template <auto Val, typename Fn, typename Obj, typename... CArgs, typename U,
  bool NoThrow = std::is_nothrow_constructible_v<Obj, std::initializer_list<U>&, CArgs...>>
EMBED_NODISCARD auto make_fn(std::constant_wrapper<Val, Fn>, std::in_place_type_t<Obj>,
  std::initializer_list<U> il, CArgs&&... args)
noexcept(NoThrow) {
  using namespace detail;
  using sig_raw = typename is_ebd_fn<decltype(make_fn(std::declval<Fn>()))>::signature;
  using signature = skip_first_param_sig_t<sig_raw, remove_cvref_t<Fn>>;
  using Cw = std::constant_wrapper<Val, Fn>;
  using Ip = std::in_place_type_t<Obj>;
  static constexpr std::size_t buffer_size = sizeof(Obj);
  static constexpr std::size_t alignment = enough_alignment<alignof(Obj)>::value;

  using FnWrapper = conditional_t<
    std::is_copy_constructible<Obj>::value,
    ebd::fn<signature, buffer_size, alignment>,
    ebd::unique_fn<signature, buffer_size, alignment>>;

  return make_function_impl<FnWrapper, NoThrow>(Cw{}, Ip{}, il, std::forward<CArgs>(args)...);
}

#endif // C++ >= 26

/// @brief make_fn[16]: Make function with specified wrapper.
/// @tparam Fn - Can be `ebd::fn`, `ebd::unique_fn`, `ebd::classic_fn`, or `ebd::fn_ref`.
/// @return `Fn<Signature, BufferSize, Alignment>`
EMBED_TEMPLATE(
  // User can specify the wrapper kind `Fn` and signature `SpecifiedSig`.
  template <class, std::size_t, std::size_t> class Fn,
  typename SpecifiedSig = void,

  typename... Args,

  // Get the deduction results from other make_fn.
  typename Deduction          = decltype(make_fn(std::declval<Args>()...)),
  typename DeductionSig       = typename detail::is_ebd_fn<Deduction>::signature,
  std::size_t DeductionBuf    = Deduction::get_buffer_size(),
  std::size_t DeductionAlign  = Deduction::get_alignment(),

  // Deduce the correct signature, alignment, and buffer size.
  typename Signature = detail::conditional_t<std::is_void<SpecifiedSig>::value,
    /* Auto deduction */ detail::get_correct_signature_t<Fn, DeductionSig>,
    /* User specified */ SpecifiedSig>,
  std::size_t Alignment = detail::is_ebd_fn<Fn<int(), 0, alignof(int*)>>::config::isView
    ? detail::default_values::non_owning::alignment
    : DeductionAlign,
  std::size_t BufferSize = detail::get_correct_buffer_size<
      Fn<Signature, DeductionBuf, Alignment>, DeductionBuf, Args...>::value,
  typename FnWrapper = Fn<Signature, BufferSize, Alignment>,
  bool NoThrow = std::is_nothrow_constructible<FnWrapper, Args...>::value
)
  EMBED_REQUIRES(
    detail::is_ebd_fn<FnWrapper>::value
    && detail::unwrap_signature<Signature>::isSignature
  )
EMBED_NODISCARD EMBED_CXX20_CONSTEXPR inline
FnWrapper make_fn(Args&&... args) noexcept(NoThrow) {
  return detail::make_function_impl<
    /* Fn = */ FnWrapper, /* NoThrow = */ NoThrow
  >(std::forward<Args>(args)...);
}

#if defined(_MSC_VER) && !defined(__clang__)
// TODO: Workaround for MSVC bug.
// See <https://github.com/Kim-J-Smith/Embedded-Function/issues/175>.
#else
// When all other make_fn() fail to match the input parameters,
// this function will be called as the fall back to avoid the
// awful template error flood.
EMBED_TEMPLATE(typename Unused = void)
  EMBED_REQUIRES((!detail::unwrap_signature<Unused>::isSignature))
void make_fn(...) { detail::make_fn_log_error<Unused>(); }

template <template <class, std::size_t, std::size_t> class Unused>
void make_fn(...) { detail::make_fn_log_error<Unused<void(), 0, 8>>(); }
#endif

} // end namespace ebd

#undef EMBED_DETAIL_FN_EXPAND
#undef EMBED_DETAIL_FN_EXPAND_IMPL
#undef EMBED_DETAIL_NOEXCEPT_QUALIFIER
#undef EMBED_DETAIL_FORCE_EBO
#undef EMBED_DETAIL_VIRTUAL_INHERITANCE
#undef EMBED_DETAIL_ALL_DEFAULT
#undef EMBED_TEMPLATE // detail macro
#undef EMBED_REQUIRES // detail macro
#undef EMBED_DETAIL_TEXT
#undef EMBED_DETAIL_TEXT_IMPL
#undef EMBED_DETAIL_ALIAS
#undef EMBED_DETAIL_FAIL_MESSAGE
#undef EMBED_DETAIL_ASSERT_MESSAGE
#undef EMBED_DETAIL_REPORT_IE
#if EMBED_HAS_FEATURE(nullability) && defined(__clang__)
# pragma clang diagnostic ignored "-Wunknown-pragmas" // suppress clangd warning
# pragma clang diagnostic pop
#endif // ^^^ Pop the pushed warning for EMBED_DETAIL_NONNULL
#undef EMBED_DETAIL_NONNULL
#undef EMBED_DETAIL_MSVC_INTRINSIC
#undef EMBED_DETAIL_LIFETIMEBOUND
#undef EMBED_DETAIL_COLD
#if defined(EMBED_FN_CONFIG_UNDEF_MACROS)
// #undef most of the EMBED_* macros if EMBED_FN_CONFIG_UNDEF_MACROS is defined.
// EMBED_CXX_VERSION and EMBED_CXX_ENABLE_EXCEPTION are reserved.
# undef EMBED_HAS_BUILTIN
# undef EMBED_HAS_ATTRIBUTE
# undef EMBED_HAS_CXX_ATTRIBUTE
# undef EMBED_HAS_FEATURE
# undef EMBED_HAS_INCLUDE
# undef EMBED_CXX14_CONSTEXPR
# undef EMBED_CXX20_CONSTEXPR
# undef EMBED_CXX17_NOEXCEPT_
# undef EMBED_INLINE
# undef EMBED_RESTRICT
# undef EMBED_NODISCARD
# undef EMBED_DEPRECATED

# undef EMBED_FN_CONFIG_DISABLE_SMART_FORWARD
# undef EMBED_FN_CONFIG_UNDEF_MACROS
# undef EMBED_FN_HOOK_DEBUG
#endif

#if defined(_MSC_VER) && !defined(__clang__)
# pragma warning(pop)
#endif

#endif // EMBED_INCLUDED_EMBED_FUNCTION_HPP_
