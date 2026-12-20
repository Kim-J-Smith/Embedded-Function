#include "test_function.hpp"

#include <iostream>
#include <memory>
#include <vector>

// P2255R2: `INVOKE<R>` is ill-formed if the result would bind a temporary
// to the reference return type, so such wrappers must not be constructible.
// This mirrors `cxx::reference_converts_from_temporary` in the library.
#if defined(__cpp_lib_reference_from_temporary) && __cpp_lib_reference_from_temporary >= 202202L
# define EBD_TEST_HAS_REF_FROM_TEMP 1
#elif defined(EBD_TEST_USE_FALLBACK)
# define EBD_TEST_HAS_REF_FROM_TEMP 0
#elif defined(__has_builtin)
# if __has_builtin(__reference_converts_from_temporary)
#  define EBD_TEST_HAS_REF_FROM_TEMP 1
# else
#  define EBD_TEST_HAS_REF_FROM_TEMP 0
# endif
#else
# define EBD_TEST_HAS_REF_FROM_TEMP 0
#endif

#if EBD_TEST_HAS_REF_FROM_TEMP
static_assert(!std::is_constructible<ebd::fn<int&&()>, int(*)()>::value,
    "P2255R2: binding a temporary to `int&&` must be rejected.");
static_assert(!std::is_constructible<ebd::fn<int const&()>, int(*)()>::value,
    "P2255R2: binding a temporary to `int&` must be rejected.");
#endif

#undef EBD_TEST_HAS_REF_FROM_TEMP

#if (EMBED_CXX_VERSION >= 202302L && defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)
namespace {
    int static_call_count = 0;
    struct StaticallyCallable {
        static int operator()(int) { static_call_count++; return 42; }
    };
}
#endif // C++ >= 23

// InitFunction[0]
TEST(InitFunction, fn_freeFunction_v) {
    ebd::fn<void(int, int)> f = ebd_test_free_func_vii;
    const std::size_t buf_size = f.get_buffer_size();
    const std::size_t buf_expect = ebd::detail::default_values::owning::buffer_size;
    ASSERT_EQ(buf_size, buf_expect);
    ASSERT_EQ(f != nullptr, true);
    ASSERT_EQ(f == nullptr, false);

    f = nullptr;
    ASSERT_EQ(f != nullptr, false);
    ASSERT_EQ(f == nullptr, true);
    static_assert(noexcept(std::declval<ebd::fn<void()>&>() = nullptr), "BUG");
    static_assert(noexcept(std::declval<ebd::unique_fn<void()>&>() = nullptr), "BUG");
    static_assert(noexcept(std::declval<ebd::classic_fn<void()>&>() = nullptr), "BUG");
    static_assert(noexcept(std::declval<ebd::__safe_fn<void()>&>() = nullptr), "BUG");

    auto f2 = ebd::make_fn(ebd_test_free_func_v);
    ASSERT_EQ(f2.is_empty(), false);
}

// InitFunction[1]
TEST(InitFunction, fn_freeFunction_i) {
    ebd::fn<int(int,int)> f = ebd_test_free_func_iii_add;
    ASSERT_EQ(f.is_empty(), false);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            ASSERT_EQ(f(i, j), i + j);
        }
    }

    auto f2 = ebd::make_fn(ebd_test_free_func_iii_add);
    ASSERT_EQ(f2.is_empty(), false);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            ASSERT_EQ(f2(i, j), i + j);
        }
    }

    ebd::fn<int(int)> f3 = ebd_test_free_func_varidic_arg;
    ASSERT_EQ(f3(42), 42);

    auto f4 = ebd::make_fn<int(int)>(ebd_test_free_func_varidic_arg);
    ASSERT_EQ(f4(42), 42);
}

// InitFunction[2]
TEST(InitFunction, fn_freeFunction_f) {
    ebd::fn<float(float,float)> f = ebd_test_free_func_fff_mul;
    ASSERT_EQ(f.is_empty(), false);
    for (float i = 0; i < 100; i++) {
        for (float j = 0; j < 100; j++) {
            ASSERT_FLOAT_EQ(f(i, j), i * j);
        }
    }

    auto f2 = ebd::make_fn(ebd_test_free_func_fff_mul);
    ASSERT_EQ(f2.is_empty(), false);
    for (float i = 0; i < 100; i++) {
        for (float j = 0; j < 100; j++) {
            ASSERT_FLOAT_EQ(f2(i, j), i * j);
        }
    }
}

// InitFunction[3]
TEST(InitFunction, fn_freeFunction_template) { 
    ebd::fn<int(int, int, int)> f = ebd_test_free_func_template<int>;
    ASSERT_EQ(f.is_empty(), false);
    ASSERT_EQ(f(1, 2, 3), 6);

    auto f2 = ebd::make_fn(ebd_test_free_func_template<int>);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f2(1, 2, 3), 6);
}

// InitFunction[4]
TEST(InitFunction, fn_freeFunction_noexcept) { 
    ebd::fn<int() EBD_TEST_NOEXCEPT> f = ebd_test_free_func_noexcept;
    ASSERT_EQ(f.is_empty(), false);
    ASSERT_EQ(f(), 0);

    ebd::__safe_fn<int() EBD_TEST_NOEXCEPT> sf = ebd_test_free_func_noexcept;
    ASSERT_EQ(sf.is_empty(), false);
    ASSERT_EQ(sf(), 0);

    auto f2 = ebd::make_fn(ebd_test_free_func_noexcept);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f2(), 0);
}

// InitFunction[5]
TEST(InitFunction, fn_freeFunction_overload) { 
    auto f1 = ebd::make_fn<int()>(ebd_test_free_func_overload);
    auto f2 = ebd::make_fn<int(char)>(ebd_test_free_func_overload);
    auto f3 = ebd::make_fn<int(double)>(ebd_test_free_func_overload);
    auto f4 = ebd::make_fn<int(float)>(ebd_test_free_func_overload);
    auto f5 = ebd::make_fn<int(int)>(ebd_test_free_func_overload);
    auto f6 = ebd::make_fn<int(int, float)>(ebd_test_free_func_overload);       
    auto f7 = ebd::make_fn<int(int, int)>(ebd_test_free_func_overload);

    ASSERT_EQ(f1.is_empty(), false);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f3.is_empty(), false);
    ASSERT_EQ(f4.is_empty(), false);
    ASSERT_EQ(f5.is_empty(), false);
    ASSERT_EQ(f6.is_empty(), false);
    ASSERT_EQ(f7.is_empty(), false);

    ASSERT_EQ(f1(), OVL_VOID);
    ASSERT_EQ(f2('a'), OVL_CHAR);
    ASSERT_EQ(f3(1.0), OVL_DOUBLE);
    ASSERT_EQ(f4(1.0f), OVL_FLOAT);
    ASSERT_EQ(f5(1), OVL_INT);
    ASSERT_EQ(f6(1, 1.0f), OVL_INT_FLOAT);
    ASSERT_EQ(f7(1, 1), OVL_INT_INT);
}

// InitFunction[6]
TEST(InitFunction, fn_memberFunction_static_v) {
    ebd::fn<void()> f = ebd_test_member_fn::static_mem_fn;
    ASSERT_EQ(f.is_empty(), false);
    
    auto f2 = ebd::make_fn(ebd_test_member_fn::static_mem_fn);
    ASSERT_EQ(f2.is_empty(), false);
}

// InitFunction[7]
TEST(InitFunction, fn_memberFunction_static_i) { 
    ebd::fn<int(int, int)> f = ebd_test_member_fn::static_mem_fn_ii_add;
    ASSERT_EQ(f.is_empty(), false);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            ASSERT_EQ(f(i, j), i + j);
        }
    }

    auto f2 = ebd::make_fn(ebd_test_member_fn::static_mem_fn_ii_add);
    ASSERT_EQ(f2.is_empty(), false);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            ASSERT_EQ(f2(i, j), i + j);
        }
    }
}

// InitFunction[8]
TEST(InitFunction, fn_memberFunction_static_f) { 
    ebd::fn<float(float, float)> f = ebd_test_member_fn::static_mem_fn_fff_mul;
    ASSERT_EQ(f.is_empty(), false);
    for (float i = 0; i < 100; i++) {
        for (float j = 0; j < 100; j++) {
            ASSERT_FLOAT_EQ(f(i, j), i * j);
        }
    }

    auto f2 = ebd::make_fn(ebd_test_member_fn::static_mem_fn_fff_mul);
    ASSERT_EQ(f2.is_empty(), false);
    for (float i = 0; i < 100; i++) {
        for (float j = 0; j < 100; j++) {
            ASSERT_FLOAT_EQ(f2(i, j), i * j);
        }
    }
}

// InitFunction[9]
TEST(InitFunction, fn_memberFunction_static_template) { 
    ebd::fn<int(int, int, int)> f = ebd_test_member_fn::static_mem_fn_template<int>;
    ASSERT_EQ(f.is_empty(), false);
    ASSERT_EQ(f(1, 2, 3), 6);

    auto f2 = ebd::make_fn(ebd_test_member_fn::static_mem_fn_template<int>);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f2(1, 2, 3), 6);
}

// InitFunction[10]
TEST(InitFunction, fn_memberFunction_static_noexcept) { 
    // ebd::fn<int() noexcept> is valid now (IsThrowing=false)
    ebd::fn<int() EBD_TEST_NOEXCEPT> f = ebd_test_member_fn::static_mem_fn_noexcept;
    ASSERT_EQ(f.is_empty(), false);
    ASSERT_EQ(f(), 0);

    ebd::__safe_fn<int() EBD_TEST_NOEXCEPT> sf = ebd_test_member_fn::static_mem_fn_noexcept;
    ASSERT_EQ(sf.is_empty(), false);
    ASSERT_EQ(sf(), 0);

    auto f2 = ebd::make_fn(ebd_test_member_fn::static_mem_fn_noexcept);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f2(), 0);
}

// InitFunction[11]
TEST(InitFunction, fn_memberFunction_static_overload) { 
    auto f1 = ebd::make_fn<int()>(ebd_test_member_fn::static_mem_fn_overload);
    auto f2 = ebd::make_fn<int(char)>(ebd_test_member_fn::static_mem_fn_overload);
    auto f3 = ebd::make_fn<int(double)>(ebd_test_member_fn::static_mem_fn_overload);
    auto f4 = ebd::make_fn<int(float)>(ebd_test_member_fn::static_mem_fn_overload);
    auto f5 = ebd::make_fn<int(int)>(ebd_test_member_fn::static_mem_fn_overload);
    auto f6 = ebd::make_fn<int(int, float)>(ebd_test_member_fn::static_mem_fn_overload);
    auto f7 = ebd::make_fn<int(int, int)>(ebd_test_member_fn::static_mem_fn_overload);

    ASSERT_EQ(f1.is_empty(), false);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f3.is_empty(), false);
    ASSERT_EQ(f4.is_empty(), false);
    ASSERT_EQ(f5.is_empty(), false);
    ASSERT_EQ(f6.is_empty(), false);
    ASSERT_EQ(f7.is_empty(), false);

    ASSERT_EQ(f1(), OVL_VOID);
    ASSERT_EQ(f2('a'), OVL_CHAR);
    ASSERT_EQ(f3(1.0), OVL_DOUBLE);
    ASSERT_EQ(f4(1.0f), OVL_FLOAT);
    ASSERT_EQ(f5(1), OVL_INT);
    ASSERT_EQ(f6(1, 1.0f), OVL_INT_FLOAT);
    ASSERT_EQ(f7(1, 1), OVL_INT_INT);
}

// InitFunction[12]
TEST(InitFunction, fn_memberFunction_v) { 
    using C_t = ebd_test_member_fn;
    C_t c;
    ebd::fn<void(C_t&)> f = &C_t::mem_fn;
    ASSERT_EQ(f.is_empty(), false);
    f(c);

    auto f2 = ebd::make_fn(&C_t::mem_fn);
    ASSERT_EQ(f2.is_empty(), false);
    f2(c);
}

// InitFunction[13]
TEST(InitFunction, fn_memberFunction_i) { 
    using C_t = ebd_test_member_fn;
    C_t c;
    ebd::fn<int(C_t&, int, int)> f = &C_t::mem_fn_ii_add;
    ASSERT_EQ(f.is_empty(), false);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            ASSERT_EQ(f(c, i, j), i + j);
        }
    }

    auto f2 = ebd::make_fn(&C_t::mem_fn_ii_add);
    ASSERT_EQ(f2.is_empty(), false);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            ASSERT_EQ(f2(c, i, j), i + j);
        }
    }
}

// InitFunction[14]
TEST(InitFunction, fn_memberFunction_f) { 
    using C_t = ebd_test_member_fn;
    C_t c;
    ebd::fn<float(C_t&, float, float)> f = &C_t::mem_fn_fff_mul;
    ASSERT_EQ(f.is_empty(), false);
    for (float i = 0; i < 100; i++) {
        for (float j = 0; j < 100; j++) {
            ASSERT_FLOAT_EQ(f(c, i, j), i * j);
        }
    }

    auto f2 = ebd::make_fn(&C_t::mem_fn_fff_mul);
    ASSERT_EQ(f2.is_empty(), false);
    for (float i = 0; i < 100; i++) {
        for (float j = 0; j < 100; j++) {
            ASSERT_FLOAT_EQ(f2(c, i, j), i * j);
        }
    }
}

// InitFunction[15]
TEST(InitFunction, fn_memberFunction_template) { 
    using C_t = ebd_test_member_fn;
    C_t c;
    ebd::fn<int(C_t&, int, int, int)> f = &C_t::mem_fn_template<int>;
    ASSERT_EQ(f.is_empty(), false);
    ASSERT_EQ(f(c, 1, 2, 3), 6);

    auto f2 = ebd::make_fn(&C_t::mem_fn_template<int>);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f2(c, 1, 2, 3), 6);
}

// InitFunction[16]
TEST(InitFunction, fn_memberFunction_noexcept) { 
    using C_t = ebd_test_member_fn;
    C_t c;
    ebd::fn<int(C_t&) EBD_TEST_NOEXCEPT> f = &C_t::mem_fn_noexcept;
    ASSERT_EQ(f.is_empty(), false);
    ASSERT_EQ(f(c), 0);

    ebd::__safe_fn<int(C_t&) EBD_TEST_NOEXCEPT> sf = &C_t::mem_fn_noexcept;
    ASSERT_EQ(sf.is_empty(), false);
    ASSERT_EQ(sf(c), 0);

    auto f2 = ebd::make_fn(&C_t::mem_fn_noexcept);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f2(c), 0);
}

// InitFunction[17]
TEST(InitFunction, fn_memberFunction_overload) { 
    using C_t = ebd_test_member_fn;
    C_t c;
    auto f1 = ebd::make_fn<int(C_t&)>(&C_t::mem_fn_overload);
    auto f2 = ebd::make_fn<int(C_t&, char)>(&C_t::mem_fn_overload);
    auto f3 = ebd::make_fn<int(C_t&, double)>(&C_t::mem_fn_overload);
    auto f4 = ebd::make_fn<int(C_t&, float)>(&C_t::mem_fn_overload);
    auto f5 = ebd::make_fn<int(C_t&, int)>(&C_t::mem_fn_overload);
    auto f6 = ebd::make_fn<int(C_t&, int, float)>(&C_t::mem_fn_overload);
    auto f7 = ebd::make_fn<int(C_t&, int, int)>(&C_t::mem_fn_overload);

    ASSERT_EQ(f1.is_empty(), false);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f3.is_empty(), false);
    ASSERT_EQ(f4.is_empty(), false);
    ASSERT_EQ(f5.is_empty(), false);
    ASSERT_EQ(f6.is_empty(), false);
    ASSERT_EQ(f7.is_empty(), false);

    ASSERT_EQ(f1(c), OVL_VOID);
    ASSERT_EQ(f2(c, 'a'), OVL_CHAR);
    ASSERT_EQ(f3(c, 1.0), OVL_DOUBLE);
    ASSERT_EQ(f4(c, 1.0f), OVL_FLOAT);
    ASSERT_EQ(f5(c, 1), OVL_INT);
    ASSERT_EQ(f6(c, 1, 1.0f), OVL_INT_FLOAT);
    ASSERT_EQ(f7(c, 1, 1), OVL_INT_INT);
}

// InitFunction[18]
TEST(InitFunction, fn_Functor) { 
    ebd::fn<int(int) &> f = ebd_test_operator_unambiguous{};
    ASSERT_EQ(f.is_empty(), false);
    ASSERT_EQ(f(1), 1);
    ASSERT_EQ(f(2), 3);
    ASSERT_EQ(f(1), 4);

    auto f2 = ebd::make_fn(ebd_test_operator_unambiguous{});
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f2(1), 1);
    ASSERT_EQ(f2(2), 3);
    ASSERT_EQ(f2(1), 4);
}

// InitFunction[19]
TEST(InitFunction, fn_Functor_ambiguous) { 
    auto f1 = ebd::make_fn<int(int)>(ebd_test_operator_ambiguous{});
    auto f2 = ebd::make_fn<int(char)>(ebd_test_operator_ambiguous{});
    auto f3 = ebd::make_fn<int(float)>(ebd_test_operator_ambiguous{});
    auto f4 = ebd::make_fn<int(double)>(ebd_test_operator_ambiguous{});
    auto f5 = ebd::make_fn<int(int, int)>(ebd_test_operator_ambiguous{});
    auto f6 = ebd::make_fn<int(int, float)>(ebd_test_operator_ambiguous{});

    ASSERT_EQ(f1.is_empty(), false);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f3.is_empty(), false);
    ASSERT_EQ(f4.is_empty(), false);
    ASSERT_EQ(f5.is_empty(), false);
    ASSERT_EQ(f6.is_empty(), false);

    ASSERT_EQ(f1(1), OVL_INT);
    ASSERT_EQ(f2('a'), OVL_CHAR);
    ASSERT_EQ(f3(1.0f), OVL_FLOAT);
    ASSERT_EQ(f4(1.0), OVL_DOUBLE);
    ASSERT_EQ(f5(1, 1), OVL_INT_INT);
    ASSERT_EQ(f6(1, 1.0f), OVL_INT_FLOAT);
}

// InitFunction[20]
TEST(InitFunction, VirtualOverloadOperator) {
    using base = ebd_test_virtual_operator_ambiguous_base;
    using derived = ebd_test_virtual_operator_ambiguous_derived;

    auto f1 = ebd::make_fn<int(char)>(base{});
    auto f2 = ebd::make_fn<int(int)>(base{});

    auto f3 = ebd::make_fn<int(char)>(derived{});
    auto f4 = ebd::make_fn<int(int)>(derived{});
    auto f5 = ebd::make_fn<int(float)>(derived{});

    ASSERT_EQ(f1.is_empty(), false);
    ASSERT_EQ(f2.is_empty(), false);
    ASSERT_EQ(f3.is_empty(), false);
    ASSERT_EQ(f4.is_empty(), false);
    ASSERT_EQ(f5.is_empty(), false);

    ASSERT_EQ(f1('a'), 0);
    ASSERT_EQ(f2(1), 0);
    ASSERT_EQ(f3('b'), OVL_CHAR);
    ASSERT_EQ(f4(2), OVL_INT);
    ASSERT_EQ(f5(3.f), OVL_FLOAT);
}

// InitFunction[21]
TEST(InitFunction, fn_Lambda) {
    int a = 100;
    ebd::fn<int() const> f1 = []{ return 1; };
    ebd::fn<int(int)> f2 = [a](int x){ return a + x; };
    auto f3 = ebd::make_fn([](float a, float b) -> float {
        return a * b;
    });
    auto f4 = ebd::make_fn([a](int z){
        return a * z;
    });

    ASSERT_EQ(f1.is_empty(), false);
    ASSERT_EQ(f2 == nullptr, false);
    ASSERT_EQ(f3 != nullptr, true);
    ASSERT_EQ(f4 != nullptr, true);

    ASSERT_EQ(f1(), 1);
    ASSERT_EQ(f2(23), 123);
    ASSERT_FLOAT_EQ(f3(1.1f, 3.14f), 1.1f * 3.14f);
    ASSERT_EQ(f4(8), 100 * 8);
}

// InitFunction[22]
TEST(InitFunction, unique_fn_MoveOnly_Functor) {
    ebd::unique_fn<int(char) &&> f1 = ebd_test_move_only_callable{};
    ASSERT_EQ(f1 != nullptr, true);
    ASSERT_EQ(std::move(f1)('A'), OVL_CHAR);

    auto f2 = ebd::make_fn(ebd_test_move_only_callable{});
    ASSERT_EQ(f2 != nullptr, true);
    ASSERT_EQ(std::move(f2)('B'), OVL_CHAR);
}

// InitFunction[23]
TEST(InitFunction, fn_ref_Lvalue_callable_Functor) {
    ebd_test_operator_qualifier obj;
    ebd::fn_ref<int(char)> f1 = obj;
    ASSERT_EQ(f1('A'), OVL_L_REF);
}

// InitFunction[24]
TEST(InitFunction, testQualifier) {
    using C_t = ebd_test_operator_qualifier;
    const C_t c;
    c(1);
    auto f1 = ebd::make_fn<int(int) const>(c);
    auto f2 = ebd::make_fn<int(int) volatile>(c);
    auto f3 = ebd::make_fn<int(char) &>(c);
    auto f4 = ebd::make_fn<int(char) &&>(c);

    ASSERT_EQ(f1(1), OVL_CONST);
    ASSERT_EQ(f2(1), OVL_VOLATILE);
    ASSERT_EQ(f3('a'), OVL_L_REF);
    ASSERT_EQ(std::move(f4)('a'), OVL_R_REF);

    auto f5 = ebd::make_fn<int(float) const &>(c);
    auto f6 = ebd::make_fn<int(float) const &&>(c);
    auto f7 = ebd::make_fn<int(float) volatile &>(c);
    auto f8 = ebd::make_fn<int(float) volatile &&>(c);

    ASSERT_EQ(f5(1.0f), OVL_CONST | OVL_L_REF);
    ASSERT_EQ(std::move(f6)(1.0f), OVL_CONST | OVL_R_REF);
    ASSERT_EQ(f7(1.0f), OVL_VOLATILE | OVL_L_REF);
    ASSERT_EQ(std::move(f8)(1.0f), OVL_VOLATILE | OVL_R_REF);

    auto f9 = ebd::make_fn<int(double) const volatile &>(c);
    auto f10 = ebd::make_fn<int(double) const volatile &&>(c);

    ASSERT_EQ(f9(3.14), OVL_CONST | OVL_VOLATILE | OVL_L_REF);
    ASSERT_EQ(std::move(f10)(3.14), OVL_CONST | OVL_VOLATILE | OVL_R_REF);
}

// InitFunction[25]
TEST(InitFunction, ReferenceWrapper) {
    typedef ebd_test_member_fn C_t;
    C_t c;
    auto c_ref = std::ref(c);
    auto c_ref_ref = std::reference_wrapper<decltype(c_ref)>(c_ref);
    auto c_ref_ref_ref = std::reference_wrapper<decltype(c_ref_ref)>(c_ref_ref);
    auto c_unique_ptr = std::unique_ptr<C_t>(new C_t);
    auto c_shared_ptr1 = std::shared_ptr<C_t>(new C_t);
    auto c_shared_ptr2 = c_shared_ptr1;

    auto f1 = ebd::make_fn(&C_t::get_var_and_increase);
    auto f2 = ebd::fn<int(decltype(c_ref), int) const>(&C_t::get_var_and_increase);
    auto f3 = ebd::fn<int(decltype(c_ref_ref), int) const>(&C_t::get_var_and_increase);
    auto f4 = ebd::fn<int(decltype(c_ref_ref_ref), int) const>(&C_t::get_var_and_increase);

    ASSERT_EQ(f1(c, 1), 0);
    ASSERT_EQ(f2(c_ref, 1), 1);
    ASSERT_EQ(f3(c_ref_ref, 1), 2);
    ASSERT_EQ(f4(c_ref_ref_ref, 1), 3);

    auto f5 = ebd::fn<int(C_t*, int) const>(&C_t::get_var_and_increase);
    auto f6 = ebd::fn<int(std::unique_ptr<C_t>, int) const>(&C_t::get_var_and_increase);
    auto f7 = ebd::fn<int(std::shared_ptr<C_t>, int) const>(&C_t::get_var_and_increase);

    ASSERT_EQ(f5(&c, 1), 4);
    ASSERT_EQ(f6(std::move(c_unique_ptr), 1), 0);
    ASSERT_EQ(f7(c_shared_ptr1, 5), 0);
    ASSERT_EQ(f7(c_shared_ptr2, 0), 5);

    auto f8 = ebd::fn<int(std::reference_wrapper<int>)>{[](std::reference_wrapper<int>){return 42;}};
    int num = 0;
    ASSERT_EQ(f8(std::ref(num)), 42);

    SUCCEED();
}

// InitFunction[26]
TEST(InitFunction, ReturnPointerToClass) {
    auto f1 = ebd::make_fn(ebd_test_return_ptr_class);

    ASSERT_EQ(f1 == nullptr, false);
    ASSERT_EQ(f1(), &ebd_test_member_fn::mem_fn_ii_add);
}

// InitFunction[27]
#if EMBED_CXX_VERSION >= 201703L

struct InitFunction_list_init_struct {
    InitFunction_list_init_struct(std::initializer_list<int>& il) : buf(il) {}
    InitFunction_list_init_struct() = default;
    std::vector<int> buf;
    int operator()() {
        int result = 0;
        for (auto& i : buf) { result += i; }
        return result;
    }
};

TEST(InitFunction, make_fn_InPlaceBuildCpp17) {
    auto f1 = ebd::make_fn(std::in_place_type<void(*)()>, nullptr);
    ASSERT_EQ(f1.is_empty(), false);

    using moc = ebd_test_move_only_callable;
    ebd::unique_fn<int(char)&&> f2(std::in_place_type<moc>);

    auto f3 = ebd::make_fn(std::in_place_type<ebd::fn<int()>>, []{return 1;});

    using lcs = InitFunction_list_init_struct;
    static_assert(
        std::is_nothrow_constructible<
            ebd::__safe_fn<int(), sizeof(lcs)>,
            std::in_place_type_t<lcs>>::value, "BUG");
    static_assert(
        !std::is_nothrow_constructible<
            ebd::__safe_fn<int(), sizeof(lcs)>,
            std::in_place_type_t<lcs>,
            std::initializer_list<int>&>::value, "BUG");
    ebd::fn<int(), sizeof(lcs)> f4(std::in_place_type<lcs>, {1, 2, 3});

    auto f5 = ebd::make_fn(std::in_place_type<lcs>, {4, 5, 6});

    ASSERT_EQ(f3(), 1);
    ASSERT_EQ(std::move(f2)('A'), OVL_CHAR);
    ASSERT_EQ(f4(), 1 + 2 + 3);
    ASSERT_EQ(f5(), 4 + 5 + 6);
}

#endif

// InitFunction[28]
TEST(InitFunction, fn_ref_static_member_function) {
    ebd::fn_ref<int(int, int) const> f1 = &ebd_test_member_fn::static_mem_fn_ii_add;
    ASSERT_EQ(f1(3, 9), 3 + 9);
}

// InitFunction[29]
TEST(InitFunction, make_fn_SpecifiedWrapper) {
    auto f1 = ebd::make_fn<ebd::fn>(&ebd_test_member_fn::static_mem_fn_ii_add);
    auto f2 = ebd::make_fn<ebd::unique_fn>(&ebd_test_member_fn::static_mem_fn_ii_add);
    auto f3 = ebd::make_fn<ebd::classic_fn>(&ebd_test_member_fn::static_mem_fn_ii_add);
    auto f4 = ebd::make_fn<ebd::fn_ref>(&ebd_test_member_fn::static_mem_fn_ii_add);
    auto f6 = ebd::make_fn<ebd::__safe_fn>(&ebd_test_member_fn::static_mem_fn_ii_add);

    auto f5 = ebd::make_fn<ebd::fn_ref>(&ebd_test_free_func_iii_add);

    ASSERT_EQ(f1 != nullptr, true);
    ASSERT_EQ(f1(3, 9), 3 + 9);
    ASSERT_EQ(f2 != nullptr, true);
    ASSERT_EQ(f2(3, 9), 3 + 9);
    ASSERT_EQ(f3 != nullptr, true);
    ASSERT_EQ(f3(3, 9), 3 + 9);
    ASSERT_EQ(f4(3, 9), 3 + 9);
    ASSERT_EQ(f6 != nullptr, true);
    ASSERT_EQ(f6(3, 9), 3 + 9);

    ASSERT_EQ(f5(23, 45), 23 + 45);
}

// InitFunction[30]
TEST(InitFunction, fn_ref_NonMoveNonCopy_Functor) {
    ebd_test_non_move_non_copyable obj;
    ebd::fn_ref<int(char)> f1 = obj;
    ASSERT_EQ(f1('A'), OVL_CHAR);
}

// InitFunction[31]
TEST(InitFunction, fn_ref_FreeFunction_Pointer) {
    ebd::fn_ref<int(int, int)> f1 = ebd_test_free_func_iii_add; // OK
    ASSERT_EQ(f1(3, 4), 3 + 4);

    ebd::fn_ref<int(int, int)> f2 = &ebd_test_free_func_iii_add; // OK
    ASSERT_EQ(f2(3, 4), 3 + 4);
}

// InitFunction[32]
TEST(InitFunction, fn_ref_constexprInit) {

#if defined(__cpp_constexpr) && __cpp_constexpr >= 202002L
    static constexpr auto la = [] {};
    constexpr ebd::fn_ref<void()> f1 = la;
    (void)f1;

    static constexpr ebd_test_non_move_non_copyable obj;
    constexpr ebd::fn_ref<int(char)> f2 = obj;
    (void)f2;
#endif

}

// InitFunction[33]
TEST(InitFunction, Functor_noexcept_make_fn) {
    auto f1 = ebd::make_fn(ebd_test_operator_unambiguous{});

    ASSERT_EQ(f1(1), 1);
    ASSERT_EQ(f1(1), 2);
}

// InitFunction[34]
TEST(InitFunction, std_op_wrapper) {
    {
        auto f1 = ebd::make_fn(std::greater<int>{});

        ASSERT_EQ(f1(1, 0), true);
        ASSERT_EQ(f1(1, 2), false);

        auto f2 = ebd::make_fn<ebd::unique_fn>(std::greater<int>{});

        ASSERT_EQ(f2(1, 0), true);
        ASSERT_EQ(f2(1, 2), false);

        auto f3 = ebd::make_fn<ebd::classic_fn>(std::greater<int>{});

        ASSERT_EQ(f3(1, 0), true);
        ASSERT_EQ(f3(1, 2), false);

        auto f4 = ebd::make_fn<ebd::fn_ref>(std::greater<int>{});

        ASSERT_EQ(f4(1, 0), true);
        ASSERT_EQ(f4(1, 2), false);
    }

#if defined(__cpp_lib_ranges) && __cpp_lib_ranges >= 202110L

    {
        auto f1 = ebd::make_fn<bool(int, int)>(std::ranges::greater{});

        ASSERT_EQ(f1(1, 0), true);
        ASSERT_EQ(f1(1, 2), false);

        f1 = ebd::make_fn<bool(int, int)>(std::ranges::equal_to{});

        ASSERT_EQ(f1(1, 0), false);
        ASSERT_EQ(f1(1, 1), true);

        f1 = ebd::make_fn<bool(int, int)>(std::ranges::less{});

        ASSERT_EQ(f1(1, 0), false);
        ASSERT_EQ(f1(1, 2), true);

        f1 = ebd::make_fn<bool(int, int)>(std::ranges::not_equal_to{});

        ASSERT_EQ(f1(1, 0), true);
        ASSERT_EQ(f1(1, 2), true);
    }

#endif
}

#if (EMBED_CXX_VERSION >= 202302L && defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)
// InitFunction[35]
TEST(InitFunction, static_operator_call) {
    auto f1 = ebd::make_fn(ebd_test_static_call_operator{});

    ASSERT_EQ(f1(1, 0), 1);
    ASSERT_EQ(f1(1, 2), 3);

    auto f2 = ebd::make_fn<ebd::unique_fn>(ebd_test_static_call_operator{});

    ASSERT_EQ(f2(1, 0), 1);
    ASSERT_EQ(f2(1, 2), 3);

    auto f3 = ebd::make_fn<ebd::classic_fn>(ebd_test_static_call_operator{});

    ASSERT_EQ(f3(1, 0), 1);
    ASSERT_EQ(f3(1, 2), 3);

    auto f4 = ebd::make_fn<ebd::fn_ref>(ebd_test_static_call_operator{});

    ASSERT_EQ(f4(1, 0), 1);
    ASSERT_EQ(f4(1, 2), 3);

    // Tests MSVC 19.44 ~ 19.51 bug. (static operator() with volatile)
    {
        ebd::fn<int(int, int) volatile> f = ebd_test_static_call_operator{};
        ASSERT_EQ(f(42, 1), 43);
        ebd::fn<int(int, int) volatile noexcept> g = ebd_test_static_call_operator{};
        ASSERT_EQ(g(42, 1), 43);
    }
    {
        ebd::unique_fn<int(int, int) volatile> f = ebd_test_static_call_operator{};
        ASSERT_EQ(f(42, 1), 43);
        ebd::unique_fn<int(int, int) volatile noexcept> g = ebd_test_static_call_operator{};
        ASSERT_EQ(g(42, 1), 43);
    }
    {
        ebd::classic_fn<int(int, int) volatile> f = ebd_test_static_call_operator{};
        ASSERT_EQ(f(42, 1), 43);
    }
    {
        ebd::__safe_fn<int(int, int) volatile> f = ebd_test_static_call_operator{};
        ASSERT_EQ(f(42, 1), 43);
        ebd::__safe_fn<int(int, int) volatile noexcept> g = ebd_test_static_call_operator{};
        ASSERT_EQ(g(42, 1), 43);
    }
    {
        ebd_test_static_call_operator obj{};
        ebd::fn_ref<int(int, int) volatile> f = obj;
        ASSERT_EQ(f(42, 1), 43);
        ebd::fn_ref<int(int, int) volatile noexcept> g = obj;
        ASSERT_EQ(g(42, 1), 43);
    }
}
#endif // #if (EMBED_CXX_VERSION >= 202302L && defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)

#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L
// InitFunction[36]
TEST(InitFunction, from_move_only_function) {
    std::move_only_function<int(int, int)> mo_f = &ebd_test_free_func_iii_add;
    auto f1 = ebd::make_fn<int(int, int)>(std::move(mo_f));
    ASSERT_EQ(f1.is_copyable(), false);
    ASSERT_EQ(f1(42, 3), 42 + 3);

    auto f2 = ebd::make_fn<int(int, int)>(std::move(mo_f));
    ASSERT_EQ(f2.is_copyable(), false);
    ASSERT_EQ(f2.is_empty(), true);
}
#endif

#if defined(__cpp_lib_copyable_function) && __cpp_lib_copyable_function >= 202306L
// InitFunction[37]
TEST(InitFunction, from_copyable_function) {
    std::copyable_function<int(int, int)> cpy_f = &ebd_test_free_func_iii_add;
    auto f1 = ebd::make_fn(cpy_f);
    ASSERT_EQ(f1.is_copyable(), true);
    ASSERT_EQ(f1(42, 3), 42 + 3);

    auto f2 = ebd::make_fn<ebd::fn_ref, int(short, short)>(cpy_f);
    ASSERT_EQ(f2(42, 42), 42 + 42);

    cpy_f = nullptr;
    auto f3 = ebd::make_fn(cpy_f);
    ASSERT_EQ(f3.is_copyable(), true);
    ASSERT_EQ(f3.is_empty(), true);
}
#endif

// InitFunction[38]
TEST(InitFunction, from_large_alignment) {
    {
        ebd::fn<int() const> f = ebd_test_large_alignment{};
        ASSERT_EQ(f(), 42);
    }
    {
        ebd::unique_fn<int() const> f = ebd_test_large_alignment{};
        ASSERT_EQ(f(), 42);
    }
    {
        ebd::classic_fn<int() const> f = ebd_test_large_alignment{};
        ASSERT_EQ(f(), 42);
    }
    {
        ebd::__safe_fn<int() const> f = ebd_test_large_alignment{};
        ASSERT_EQ(f(), 42);
    }
    {
        ebd_test_large_alignment obj{};
        ebd::fn_ref<int() const> f = obj;
        ASSERT_EQ(f(), 42);
    }
}

#if ( EMBED_CXX_VERSION >= 201703L && defined(__cpp_noexcept_function_type) && __cpp_noexcept_function_type >= 201510L )

// InitFunction[39]
TEST(InitFunction, noexcept_qualifier_tests) {
    {
        auto f1 = ebd::make_fn(ebd_test_free_func_iii_add_noexcept);
        static_assert(
            std::is_same_v<decltype(f1),
            ebd::fn<int(int&,int&) const noexcept, sizeof(void(*)())>>,
            "");
        auto f2 = ebd::make_fn<int(int,int,int) const>(ebd_test_free_func_overload);
        static_assert(
            std::is_same_v<decltype(f2),
            ebd::fn<int(int,int,int) const, sizeof(void(*)())>>,
            "");
        auto f3 = ebd::make_fn<int(int,int,int) const noexcept>(ebd_test_free_func_overload);
        static_assert(
            std::is_same_v<decltype(f3),
            ebd::fn<int(int,int,int) const noexcept, sizeof(void(*)())>>,
            "");
    }
}

// InitFunction[40]
TEST(InitFunction, inplace_create) {
    {
        ebd_test_counter::clear();
        ebd::fn<int(int) const noexcept> f1(std::in_place_type<ebd_test_counter>);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);

        ebd_test_counter::clear();
        auto f2 = ebd::make_fn<ebd::fn>(std::in_place_type<ebd_test_counter>, 0);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);
    }
    {
        ebd_test_counter::clear();
        ebd::unique_fn<int(int) const noexcept> f1(std::in_place_type<ebd_test_counter>);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);

        ebd_test_counter::clear();
        auto f2 = ebd::make_fn<ebd::unique_fn>(std::in_place_type<ebd_test_counter>, 0);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);
    }
    {
        ebd_test_counter::clear();
        ebd::classic_fn<int(int) const> f1(std::in_place_type<ebd_test_counter>);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);

        ebd_test_counter::clear();
        auto f2 = ebd::make_fn<ebd::classic_fn>(std::in_place_type<ebd_test_counter>, 0);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);
    }
    {
        ebd_test_counter::clear();
        ebd::__safe_fn<int(int) const noexcept> f1(std::in_place_type<ebd_test_counter>);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);

        ebd_test_counter::clear();
        auto f2 = ebd::make_fn<ebd::__safe_fn>(std::in_place_type<ebd_test_counter>, 0);
        ASSERT_EQ(ebd_test_counter::m_create_times, 1);
        ASSERT_EQ(ebd_test_counter::m_delete_times, 0);
        ASSERT_EQ(ebd_test_counter::m_copy_times, 0);
        ASSERT_EQ(ebd_test_counter::m_move_times, 0);
    }
}

#endif // ( EMBED_CXX_VERSION >= 201703L && __cpp_noexcept_function_type >= 201510L )

// InitFunction[41]
TEST(InitFunction, from_implicit_func_ptr) {
    {
        ebd::fn<int(int) const> f = ebd_test_implicit_func_ptr{};
        ASSERT_EQ(f(0), 42);
    }
    {
        ebd::unique_fn<int(int) const> f = ebd_test_implicit_func_ptr{};
        ASSERT_EQ(f(0), 42);
    }
    {
        ebd::classic_fn<int(int) const> f = ebd_test_implicit_func_ptr{};
        ASSERT_EQ(f(0), 42);
    }
    {
        ebd::__safe_fn<int(int) const> f = ebd_test_implicit_func_ptr{};
        ASSERT_EQ(f(0), 42);
    }
    {
        auto obj = ebd_test_implicit_func_ptr{};
        ebd::fn_ref<int(int) const> f = obj;
        ASSERT_EQ(f(0), 42);
    }
}

struct ebd_test_InitFunction_Wuninitialized {
    ebd::fn<void()> f;
    void set(ebd::fn<void()> fn) {
        f = std::move(fn);
    }
};

// InitFunction[42]
TEST(InitFunction, Wuninitialized) {
    {
        ebd_test_InitFunction_Wuninitialized f;
        f.set([]{});
    }
    {
        ebd::fn<bool(int, int)> f = std::less<int>{};
        auto g = std::move(f);
        ASSERT_TRUE(!g.is_empty());
    }
    {
        ebd::fn<void()> f = static_cast<void(*)()>(nullptr);
        auto g = std::move(f);
        ASSERT_TRUE(g.is_empty());
    }
    {
        ebd::fn<void()> f = static_cast<void(*)()>(nullptr);
        ebd::fn<void()> g;
        std::swap(g, f);
    }
    {
        ebd::fn<void()> f = static_cast<void(*)()>(nullptr);
        ebd::fn<void(), 128> g = std::move(f);
        ASSERT_TRUE(g.is_empty());
    }
    {
        ebd::fn<void()> f = static_cast<void(*)()>(nullptr);
        ebd::fn<void(), 128> g;
        g = f;
        ASSERT_TRUE(g.is_empty());
    }
    {
        auto f = ebd::make_fn(std::function<void()>{nullptr});
        ebd::fn<void() const> g;
        f = g;
        ASSERT_TRUE(f.is_empty());
    }
}

// InitFunction[43]
TEST(InitFunction, GreatAlignment) {
    using Obj_t = ebd_test_great_alignment;
    Obj_t obj{0};
    {
        ebd::fn<int(), sizeof(Obj_t), alignof(Obj_t)> f = obj;
        ASSERT_EQ(f(), 42);

        auto f_deduce = ebd::make_fn<ebd::fn>(obj);
        ASSERT_EQ(f_deduce(), 42);

        static_assert(std::is_same<decltype(f), decltype(f_deduce)>::value, "BUG");
    }
    {
        ebd::unique_fn<int(), sizeof(Obj_t), alignof(Obj_t)> f = obj;
        ASSERT_EQ(f(), 42);

        auto f_deduce = ebd::make_fn<ebd::unique_fn>(obj);
        ASSERT_EQ(f_deduce(), 42);

        static_assert(std::is_same<decltype(f), decltype(f_deduce)>::value, "BUG");
    }
    {
        ebd::__safe_fn<int(), sizeof(Obj_t), alignof(Obj_t)> f = obj;
        ASSERT_EQ(f(), 42);

        auto f_deduce = ebd::make_fn<ebd::__safe_fn>(obj);
        ASSERT_EQ(f_deduce(), 42);

        static_assert(std::is_same<decltype(f), decltype(f_deduce)>::value, "BUG");
    }
    {
        ebd::classic_fn<int(), sizeof(Obj_t), alignof(Obj_t)> f = obj;
        ASSERT_EQ(f(), 42);

        auto f_deduce = ebd::make_fn<ebd::classic_fn>(obj);
        ASSERT_EQ(f_deduce(), 42);

        static_assert(std::is_same<decltype(f), decltype(f_deduce)>::value, "BUG");
    }
    {
        ebd::fn_ref<int(), sizeof(Obj_t), alignof(Obj_t)> f = obj;
        ASSERT_EQ(f(), 42);

        auto f_deduce = ebd::make_fn<ebd::fn_ref>(obj);
        ASSERT_EQ(f_deduce(), 42);

        static_assert(std::is_same<decltype(f), decltype(f_deduce)>::value, "BUG");
    }

    // Deduction
    {
        ebd::fn<int(), sizeof(Obj_t), alignof(Obj_t)> f = obj;
        ASSERT_EQ(f(), 42);

        auto f_deduce = ebd::make_fn(obj);
        ASSERT_EQ(f_deduce(), 42);

        static_assert(std::is_same<decltype(f), decltype(f_deduce)>::value, "BUG");
    }
}

// InitFunction[44]
TEST(InitFunction, testQualifier_Stateful) {
    // `ebd_test_stateful_operator_qualifier` has a data member, so it is stored
    // in the wrapper buffer (inplace path). Invoking a volatile / const-volatile
    // signature therefore executes `Erasure::access()`'s volatile overloads.
    const int base = 1000;
    ebd_test_stateful_operator_qualifier c(base);

    {
        auto f2 = ebd::make_fn<int(int) volatile>(c);
        ASSERT_EQ(f2(1), base + OVL_VOLATILE);

        auto f9 = ebd::make_fn<int(int) const volatile>(c);
        ASSERT_EQ(f9(1), base + OVL_CONST + OVL_VOLATILE);
    }
    {
        ebd::fn<int(int) volatile> f2 = c;
        ASSERT_EQ(f2(1), base + OVL_VOLATILE);

        ebd::fn<int(int) const volatile> f9 = c;
        ASSERT_EQ(f9(1), base + OVL_CONST + OVL_VOLATILE);
    }
    {
        ebd::unique_fn<int(int) volatile> f2 = c;
        ASSERT_EQ(std::move(f2)(1), base + OVL_VOLATILE);
    }
}

#if EMBED_CXX_ENABLE_EXCEPTION && EMBED_CXX_VERSION >= 201703L
namespace {
int count = 0;

struct ThrowInConstructor {
    enum ExceptionNumber {
        IN_COPY_CONSTRUCTOR,
        IN_MOVE_CONSTRUCTOR,
        IN_INT_CONSTRUCTOR,
    };

    ThrowInConstructor() = default;
    ~ThrowInConstructor() { count++; }
    ThrowInConstructor(const ThrowInConstructor&) noexcept(false)
    { throw static_cast<int>(IN_COPY_CONSTRUCTOR); }
    ThrowInConstructor(ThrowInConstructor&&) noexcept(false)
    { throw static_cast<int>(IN_MOVE_CONSTRUCTOR); }
    ThrowInConstructor(int) noexcept(false)
    { throw static_cast<int>(IN_INT_CONSTRUCTOR); }
    int operator()(int) const { return 0; }
};
}

// InitFunction[45]
TEST(InitFunction, ThrowInCopyCtor) {

    ebd::fn<int(int)> f1(std::in_place_type<ThrowInConstructor>);
    count = 0;
    try {
        ebd::fn<int(int)> f2 = f1;
        (void)f2;
    } catch(int e) {
        ASSERT_EQ(e, ThrowInConstructor::IN_COPY_CONSTRUCTOR);
        ASSERT_FALSE(f1.is_empty());
        ASSERT_EQ(count, 0);
    }

    count = 0;
    try {
        ThrowInConstructor obj;
        ebd::fn<int(int)> f2 = obj; // shouldn't crash
        (void)f2;
    } catch(int e) {
        ASSERT_EQ(e, ThrowInConstructor::IN_COPY_CONSTRUCTOR);
        ASSERT_EQ(count, 1);
        count = 42;
    }

    ASSERT_EQ(count, 42);

    count = 0;
    try {
        ebd::fn<int(int)> f2(std::in_place_type<ThrowInConstructor>, 0); // shouldn't crash
        (void)f2;
    } catch(int e) {
        ASSERT_EQ(e, ThrowInConstructor::IN_INT_CONSTRUCTOR);
        ASSERT_EQ(count, 0);
        count = 42;
    }

    ASSERT_EQ(count, 42);
}

// InitFunction[46]
TEST(InitFunction, ThrowInMoveCtor) {

    ebd::fn<int(int)> f1(std::in_place_type<ThrowInConstructor>);
    count = 0;
    try {
        ebd::fn<int(int)> f2 = std::move(f1);
        (void)f2;
    } catch(int e) {
        ASSERT_EQ(e, ThrowInConstructor::IN_MOVE_CONSTRUCTOR);
        ASSERT_FALSE(f1.is_empty());
        ASSERT_EQ(count, 0);
    }

    count = 0;
    try {
        ebd::fn<int(int)> f2 = ThrowInConstructor{}; // shouldn't crash
        (void)f2;
    } catch(int e) {
        ASSERT_EQ(e, ThrowInConstructor::IN_MOVE_CONSTRUCTOR);
        ASSERT_EQ(count, 1);
        count = 42;
    }

    ASSERT_EQ(count, 42);
}

#endif // EMBED_CXX_ENABLE_EXCEPTION && EMBED_CXX_VERSION >= 201703L

namespace {
int construct_count = 0;
struct NonTrivialDefaultCtor {
    NonTrivialDefaultCtor() noexcept { construct_count++; }
    NonTrivialDefaultCtor(const NonTrivialDefaultCtor&) = default;
    int operator()() const noexcept { return 42; }
};
}

// InitFunction[47]
TEST(InitFunction, NonTrivialDefaultConstructibleFunctorIsStateful) {
    ebd::fn<int() const> f = NonTrivialDefaultCtor{};
    construct_count = 0;
    ASSERT_EQ(f(), 42);
    ASSERT_EQ(construct_count, 0);
}

// InitFunction[48]
#if (EMBED_CXX_VERSION >= 202302L && defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)
TEST(InitFunction, NonVoidStaticCallBindToVoid) {
    {
        // fn
        ebd::fn<void(int)> f = StaticallyCallable{};
        static_call_count = 0;
        f(1);
        ASSERT_EQ(static_call_count, 1);
    #if defined(__cpp_lib_reference_from_temporary) && __cpp_lib_reference_from_temporary >= 202202L
        static_assert(!std::is_constructible_v<ebd::fn<int&&(int)>, StaticallyCallable>);
        static_assert(!std::is_constructible_v<ebd::fn<int const&(int)>, StaticallyCallable>);
    #endif
        static_assert(std::is_constructible_v<ebd::fn<int(int)>, StaticallyCallable>);
    }
    {
        // unique_fn
        ebd::unique_fn<void(int)> f = StaticallyCallable{};
        static_call_count = 0;
        f(1);
        ASSERT_EQ(static_call_count, 1);
    #if defined(__cpp_lib_reference_from_temporary) && __cpp_lib_reference_from_temporary >= 202202L
        static_assert(!std::is_constructible_v<ebd::unique_fn<int&&(int)>, StaticallyCallable>);
        static_assert(!std::is_constructible_v<ebd::unique_fn<int const&(int)>, StaticallyCallable>);
    #endif
        static_assert(std::is_constructible_v<ebd::unique_fn<int(int)>, StaticallyCallable>);
    }
    {
        // classic_fn
        ebd::classic_fn<void(int)> f = StaticallyCallable{};
        static_call_count = 0;
        f(1);
        ASSERT_EQ(static_call_count, 1);
    #if defined(__cpp_lib_reference_from_temporary) && __cpp_lib_reference_from_temporary >= 202202L
        static_assert(!std::is_constructible_v<ebd::classic_fn<int&&(int)>, StaticallyCallable>);
        static_assert(!std::is_constructible_v<ebd::classic_fn<int const&(int)>, StaticallyCallable>);
    #endif
        static_assert(std::is_constructible_v<ebd::classic_fn<int(int)>, StaticallyCallable>);
    }
    {
        // __safe_fn
        ebd::__safe_fn<void(int)> f = StaticallyCallable{};
        static_call_count = 0;
        f(1);
        ASSERT_EQ(static_call_count, 1);
    #if defined(__cpp_lib_reference_from_temporary) && __cpp_lib_reference_from_temporary >= 202202L
        static_assert(!std::is_constructible_v<ebd::__safe_fn<int&&(int)>, StaticallyCallable>);
        static_assert(!std::is_constructible_v<ebd::__safe_fn<int const&(int)>, StaticallyCallable>);
    #endif
        static_assert(std::is_constructible_v<ebd::__safe_fn<int(int)>, StaticallyCallable>);
    }
    {
        // fn_ref
        StaticallyCallable obj{};
        ebd::fn_ref<void(int)> f = obj;
        static_call_count = 0;
        f(1);
        ASSERT_EQ(static_call_count, 1);
    #if defined(__cpp_lib_reference_from_temporary) && __cpp_lib_reference_from_temporary >= 202202L
        static_assert(!std::is_constructible_v<ebd::fn_ref<int&&(int)>, StaticallyCallable>);
        static_assert(!std::is_constructible_v<ebd::fn_ref<int const&(int)>, StaticallyCallable>);
    #endif
        static_assert(std::is_constructible_v<ebd::fn_ref<int(int)>, StaticallyCallable>);
    }
}
#endif

// InitFunction[49]
namespace {
struct R {
    int val;
    R(long v) : val(static_cast<int>(v)) {} // implicit path
    explicit R(int v) : val(v + 42) {} // explicit path
};
}
TEST(InitFunction, ImplicitReturnConv) {
    {
        ebd::fn<R(int, int)> f = ebd_test_free_func_iii_add;
        ASSERT_EQ(f(1, 2).val, 3);
        ASSERT_EQ(f(1, 3).val, 4);
        ASSERT_EQ(f(2, 3).val, 5);
    }
    {
        ebd::unique_fn<R(int, int)> f = ebd_test_free_func_iii_add;
        ASSERT_EQ(f(1, 2).val, 3);
        ASSERT_EQ(f(1, 3).val, 4);
        ASSERT_EQ(f(2, 3).val, 5);
    }
    {
        ebd::classic_fn<R(int, int)> f = ebd_test_free_func_iii_add;
        ASSERT_EQ(f(1, 2).val, 3);
        ASSERT_EQ(f(1, 3).val, 4);
        ASSERT_EQ(f(2, 3).val, 5);
    }
    {
        ebd::__safe_fn<R(int, int)> f = ebd_test_free_func_iii_add;
        ASSERT_EQ(f(1, 2).val, 3);
        ASSERT_EQ(f(1, 3).val, 4);
        ASSERT_EQ(f(2, 3).val, 5);
    }
    {
        ebd::fn_ref<R(int, int)> f = ebd_test_free_func_iii_add;
        ASSERT_EQ(f(1, 2).val, 3);
        ASSERT_EQ(f(1, 3).val, 4);
        ASSERT_EQ(f(2, 3).val, 5);
    }

#if (EMBED_CXX_VERSION >= 202302L && defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)
    {
        ebd::fn<R(int)> f = StaticallyCallable{};
        ASSERT_EQ(f(0).val, 42);
        ASSERT_EQ(f(1).val, 42);
    }
    {
        ebd::unique_fn<R(int)> f = StaticallyCallable{};
        ASSERT_EQ(f(0).val, 42);
        ASSERT_EQ(f(1).val, 42);
    }
    {
        ebd::classic_fn<R(int)> f = StaticallyCallable{};
        ASSERT_EQ(f(0).val, 42);
        ASSERT_EQ(f(1).val, 42);
    }
    {
        ebd::__safe_fn<R(int)> f = StaticallyCallable{};
        ASSERT_EQ(f(0).val, 42);
        ASSERT_EQ(f(1).val, 42);
    }
    {
        StaticallyCallable obj{};
        ebd::fn_ref<R(int)> f = obj;
        ASSERT_EQ(f(0).val, 42);
        ASSERT_EQ(f(1).val, 42);
    }
#endif // C++ >= 23
}

// InitFunction[50]
TEST(InitFunction, fn_MemberVariable) {
    using C_t = ebd_test_member_fn;
    {
        // ebd::fn
        C_t obj;
        obj.member_var = 42;
        ebd::fn<int&(C_t&)> f1 = &C_t::member_var;
        ASSERT_EQ(f1(obj), 42);
        ebd::fn<int&(C_t&) const> f2 = &C_t::member_var;
        ASSERT_EQ(f2(obj), 42);
        ebd::fn<int const&(C_t&) const> f3 = &C_t::member_var;
        ASSERT_EQ(f3(obj), 42);
        auto f4 = ebd::make_fn<ebd::fn>(&C_t::member_var);
        ASSERT_EQ(f4(obj), 42);
    }
    {
        // ebd::unique_fn
        C_t obj;
        obj.member_var = 42;
        ebd::unique_fn<int&(C_t&)> f1 = &C_t::member_var;
        ASSERT_EQ(f1(obj), 42);
        ebd::unique_fn<int&(C_t&) const> f2 = &C_t::member_var;
        ASSERT_EQ(f2(obj), 42);
        ebd::unique_fn<int const&(C_t&) const> f3 = &C_t::member_var;
        ASSERT_EQ(f3(obj), 42);
        auto f4 = ebd::make_fn<ebd::unique_fn>(&C_t::member_var);
        ASSERT_EQ(f4(obj), 42);
    }
    {
        // ebd::classic_fn
        C_t obj;
        obj.member_var = 42;
        ebd::classic_fn<int&(C_t&)> f1 = &C_t::member_var;
        ASSERT_EQ(f1(obj), 42);
        ebd::classic_fn<int&(C_t&) const> f2 = &C_t::member_var;
        ASSERT_EQ(f2(obj), 42);
        ebd::classic_fn<int const&(C_t&) const> f3 = &C_t::member_var;
        ASSERT_EQ(f3(obj), 42);
        auto f4 = ebd::make_fn<ebd::classic_fn>(&C_t::member_var);
        ASSERT_EQ(f4(obj), 42);
    }
    {
        // ebd::__safe_fn
        C_t obj;
        obj.member_var = 42;
        ebd::__safe_fn<int&(C_t&)> f1 = &C_t::member_var;
        ASSERT_EQ(f1(obj), 42);
        ebd::__safe_fn<int&(C_t&) const> f2 = &C_t::member_var;
        ASSERT_EQ(f2(obj), 42);
        ebd::__safe_fn<int const&(C_t&) const> f3 = &C_t::member_var;
        ASSERT_EQ(f3(obj), 42);
        auto f4 = ebd::make_fn<ebd::__safe_fn>(&C_t::member_var);
        ASSERT_EQ(f4(obj), 42);
    }
}

// InitFunction[51]
namespace {
    struct NonTrivial {
        int n;
        NonTrivial(int num = 0) noexcept : n(num) {}
        NonTrivial(const NonTrivial& o) noexcept { n = o.n; }
    };
}
TEST(InitFunction, SimilarSignaturePlus) {
    {
        ebd::fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial) const> f1 =
            [](NonTrivial a, NonTrivial b, NonTrivial c) noexcept -> NonTrivial { return a.n + b.n + c.n; };
        ebd::fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial)> f2 = f1; // same buf
        ebd::fn<NonTrivial(NonTrivial&&, NonTrivial, NonTrivial)> f3 = f2; // same buf
        ebd::fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial)> f4 = f3; // same buf
        ebd::fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial&&)> f5 = f4; // same buf
        ASSERT_EQ(f5(1, 2, 3).n, 6);
        ASSERT_EQ(f5(1, 2, 4).n, 7);
        ASSERT_EQ(f5(2, 2, 4).n, 8);

        ebd::fn<int(int) const> f6 = [](int n) noexcept { return n; };
        ebd::fn<int(int)> f7 = f6;
        auto f8 = ebd::make_fn<ebd::fn, int(int&&)>(f7);
        ASSERT_EQ(f8(42), 42);
#if defined(EBD_TEST_USE_FALLBACK) || defined(EMBED_FN_CONFIG_DISABLE_SMART_FORWARD)
        static_assert(sizeof(f8) == sizeof(f7), "BUG"); // same buf
#else
        static_assert(sizeof(f8) != sizeof(f7), "BUG"); // not same buf
#endif

        const ebd::fn<void(NonTrivial)> f9;
        ebd::fn<void(NonTrivial&&)> f10 = std::move(f9);
        ebd::unique_fn<void(NonTrivial&&)> f11 = std::move(f9);
        ASSERT_TRUE(f10.is_empty());
        ASSERT_TRUE(f11.is_empty());
    }
    {
        ebd::unique_fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial) const> f1 =
            [](NonTrivial a, NonTrivial b, NonTrivial c) noexcept -> NonTrivial { return a.n + b.n + c.n; };
        ebd::unique_fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial)> f2 = std::move(f1); // same buf
        ebd::unique_fn<NonTrivial(NonTrivial&&, NonTrivial, NonTrivial)> f3 = std::move(f2); // same buf
        ebd::unique_fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial)> f4 = std::move(f3); // same buf
        ebd::unique_fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial&&)> f5 = std::move(f4); // same buf
        ASSERT_EQ(f5(1, 2, 3).n, 6);
        ASSERT_EQ(f5(1, 2, 4).n, 7);
        ASSERT_EQ(f5(2, 2, 4).n, 8);

        ebd::unique_fn<int(int) const> f6 = [](int n) noexcept { return n; };
        ebd::unique_fn<int(int)> f7 = std::move(f6);
        auto f8 = ebd::make_fn<ebd::unique_fn, int(int&&)>(std::move(f7));
        ASSERT_EQ(f8(42), 42);
#if defined(EBD_TEST_USE_FALLBACK) || defined(EMBED_FN_CONFIG_DISABLE_SMART_FORWARD)
        static_assert(sizeof(f8) == sizeof(f7), "BUG"); // same buf
#else
        static_assert(sizeof(f8) != sizeof(f7), "BUG"); // not same buf
#endif
    }
    {
        ebd::classic_fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial) const> f1 =
            [](NonTrivial a, NonTrivial b, NonTrivial c) noexcept -> NonTrivial { return a.n + b.n + c.n; };
        ebd::classic_fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial)> f2 = f1; // same buf
        ebd::classic_fn<NonTrivial(NonTrivial&&, NonTrivial, NonTrivial)> f3 = f2; // same buf
        ebd::classic_fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial)> f4 = f3; // same buf
        ebd::classic_fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial&&)> f5 = f4; // same buf
        ASSERT_EQ(f5(1, 2, 3).n, 6);
        ASSERT_EQ(f5(1, 2, 4).n, 7);
        ASSERT_EQ(f5(2, 2, 4).n, 8);

        ebd::classic_fn<int(int) const> f6 = [](int n) noexcept { return n; };
        ebd::classic_fn<int(int)> f7 = f6;
        auto f8 = ebd::make_fn<ebd::classic_fn, int(int&&)>(f7);
        ASSERT_EQ(f8(42), 42);
#if defined(EBD_TEST_USE_FALLBACK) || defined(EMBED_FN_CONFIG_DISABLE_SMART_FORWARD)
        static_assert(sizeof(f8) == sizeof(f7), "BUG"); // same buf
#else
        static_assert(sizeof(f8) != sizeof(f7), "BUG"); // not same buf
#endif

        const ebd::classic_fn<void(NonTrivial)> f9;
        ebd::classic_fn<void(NonTrivial&&)> f10 = std::move(f9);
        ASSERT_TRUE(f10.is_empty());
    }
    {
        ebd::__safe_fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial) const> f1 =
            [](NonTrivial a, NonTrivial b, NonTrivial c) noexcept -> NonTrivial { return a.n + b.n + c.n; };
        ebd::__safe_fn<NonTrivial(NonTrivial, NonTrivial, NonTrivial)> f2 = f1; // same buf
        ebd::__safe_fn<NonTrivial(NonTrivial&&, NonTrivial, NonTrivial)> f3 = f2; // same buf
        ebd::__safe_fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial)> f4 = f3; // same buf
        ebd::__safe_fn<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial&&)> f5 = f4; // same buf
        ASSERT_EQ(f5(1, 2, 3).n, 6);
        ASSERT_EQ(f5(1, 2, 4).n, 7);
        ASSERT_EQ(f5(2, 2, 4).n, 8);

        ebd::__safe_fn<int(int) const> f6 = [](int n) noexcept { return n; };
        ebd::__safe_fn<int(int)> f7 = f6;
        auto f8 = ebd::make_fn<ebd::__safe_fn, int(int&&)>(f7);
        ASSERT_EQ(f8(42), 42);
#if defined(EBD_TEST_USE_FALLBACK) || defined(EMBED_FN_CONFIG_DISABLE_SMART_FORWARD)
        static_assert(sizeof(f8) == sizeof(f7), "BUG"); // same buf
#else
        static_assert(sizeof(f8) != sizeof(f7), "BUG"); // not same buf
#endif

        const ebd::__safe_fn<void(NonTrivial)> f9;
        ebd::__safe_fn<void(NonTrivial&&)> f10 = std::move(f9);
        ASSERT_TRUE(f10.is_empty());
    }
    {
        // Non-ref <-> `&&` is OK.
        static_assert(std::is_assignable<ebd::fn_ref<NonTrivial(NonTrivial)>&,
                                         ebd::fn_ref<NonTrivial(NonTrivial)>>::value, "BUG");
        static_assert(std::is_assignable<ebd::fn_ref<NonTrivial(NonTrivial&&)>&,
                                         ebd::fn_ref<NonTrivial(NonTrivial)>>::value, "BUG");
        static_assert(std::is_assignable<ebd::fn_ref<NonTrivial(NonTrivial)>&,
                                         ebd::fn_ref<NonTrivial(NonTrivial&&)>>::value, "BUG");

        // Non-ref <-> `&` or `&&` <-> `&` is NOT OK.
        static_assert(!std::is_assignable<ebd::fn_ref<NonTrivial(NonTrivial&)>&,
                                          ebd::fn_ref<NonTrivial(NonTrivial)>>::value, "BUG");
        static_assert(!std::is_assignable<ebd::fn_ref<NonTrivial(NonTrivial)>&,
                                          ebd::fn_ref<NonTrivial(NonTrivial&)>>::value, "BUG");
        static_assert(!std::is_assignable<ebd::fn_ref<NonTrivial(NonTrivial&)>&,
                                          ebd::fn_ref<NonTrivial(NonTrivial&&)>>::value, "BUG");
        static_assert(!std::is_assignable<ebd::fn_ref<NonTrivial(NonTrivial&&)>&,
                                          ebd::fn_ref<NonTrivial(NonTrivial&)>>::value, "BUG");

        // Type must be the same.
        static_assert(!std::is_assignable<ebd::fn_ref<void(int)>&,
                                          ebd::fn_ref<void(long)>>::value, "BUG");
        static_assert(!std::is_assignable<ebd::fn_ref<void(float)>&,
                                          ebd::fn_ref<void(double)>>::value, "BUG");

        // Non-const to const is still rejected in non-owning wrapper.
        static_assert(!std::is_assignable<ebd::fn_ref<void(int) const>&,
                                          ebd::fn_ref<void(int)>>::value, "BUG");

        ebd::fn_ref<NonTrivial(NonTrivial, NonTrivial, NonTrivial) const EBD_TEST_NOEXCEPT> f1 =
            +[](NonTrivial a, NonTrivial b, NonTrivial c) noexcept -> NonTrivial { return a.n + b.n + c.n; };
        ebd::fn_ref<NonTrivial(NonTrivial, NonTrivial, NonTrivial)> f2 = f1;
        ebd::fn_ref<NonTrivial(NonTrivial&&, NonTrivial, NonTrivial)> f3 = f2;
        ebd::fn_ref<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial)> f4 = f3;
        ebd::fn_ref<NonTrivial(NonTrivial&&, NonTrivial&&, NonTrivial&&)> f5 = f4;
        ASSERT_EQ(f5(1, 2, 3).n, 6);
        ASSERT_EQ(f5(1, 2, 4).n, 7);
        ASSERT_EQ(f5(2, 2, 4).n, 8);

        ebd::fn_ref<int(int) const EBD_TEST_NOEXCEPT> f6 = +[](int n) noexcept { return n; };
        ebd::fn_ref<int(int)> f7 = f6;
        auto f8 = ebd::make_fn<ebd::fn_ref, int(int&&)>(f7);
        ASSERT_EQ(f8(42), 42);

        const ebd::fn_ref<int(NonTrivial)> f9 = +[](NonTrivial) { return 42; };
        ebd::fn_ref<int(NonTrivial&&)> f10 = std::move(f9);
        ASSERT_EQ(f10(NonTrivial{}), 42);
    }
}

// InitFunction[52]
namespace {
    struct Incomplete;
}
TEST(InitFunction, IncompleteRefShouldBeAccept) {
    {
        ebd::fn<void(Incomplete&)> f; (void)f;
        ebd::fn<void(Incomplete&&)> g; (void)g;
    }
    {
        ebd::unique_fn<void(Incomplete&)> f; (void)f;
        ebd::unique_fn<void(Incomplete&&)> g; (void)g;
    }
    {
        ebd::classic_fn<void(Incomplete&)> f; (void)f;
        ebd::classic_fn<void(Incomplete&&)> g; (void)g;
    }
    {
        ebd::__safe_fn<void(Incomplete&)> f; (void)f;
        ebd::__safe_fn<void(Incomplete&&)> g; (void)g;
    }
    {
        ebd::fn_ref<void(Incomplete&)> f = +[](Incomplete&) {}; (void)f;
        ebd::fn_ref<void(Incomplete&&)> g = +[](Incomplete&&) {}; (void)g;
    }
}

// InitFunction[53]
#if (EMBED_CXX_VERSION >= 202302L && \
    defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L)

namespace {
    struct FuzzStaticCall {
        static int operator()(int n = 0) { return n; }
    };
}
TEST(InitFunction, make_fn_FuzzStaticOperatorCall) {
    {
        auto f = ebd::make_fn(FuzzStaticCall{});
        ASSERT_EQ(f(42), 42);
    }
    {
        auto f = ebd::make_fn<ebd::fn>(FuzzStaticCall{});
        ASSERT_EQ(f(42), 42);
    }
    {
        auto f = ebd::make_fn<ebd::unique_fn>(FuzzStaticCall{});
        ASSERT_EQ(f(42), 42);
    }
    {
        auto f = ebd::make_fn<ebd::classic_fn>(FuzzStaticCall{});
        ASSERT_EQ(f(42), 42);
    }
    {
        auto f = ebd::make_fn<ebd::__safe_fn>(FuzzStaticCall{});
        ASSERT_EQ(f(42), 42);
    }
    {
        FuzzStaticCall obj{};
        auto f = ebd::make_fn<ebd::fn_ref>(obj);
        ASSERT_EQ(f(42), 42);
    }
}

#endif // C++ >= 23

// InitFunction[54]
namespace {
    struct DefaultCtorDelete {
        DefaultCtorDelete() = delete;
        DefaultCtorDelete(const DefaultCtorDelete&) = default;
        DefaultCtorDelete(int) noexcept {}
    };
}
TEST(InitFunction, DefaultCtorDeleteAsReturnType) {
    using R = DefaultCtorDelete;
    {
        ebd::fn<R()> f = []() { return R{1}; }; (void)f;
    }
    {
        ebd::unique_fn<R()> f = []() { return R{1}; }; (void)f;
    }
    {
        ebd::classic_fn<R()> f = []() { return R{1}; }; (void)f;
    }
    {
        ebd::__safe_fn<R()> f = []() { return R{1}; }; (void)f;
    }
    {
        ebd::fn_ref<R()> f = +[]() { return R{1}; }; (void)f;
    }
}

// InitFunction[55]
// See <https://github.com/Kim-J-Smith/Embedded-Function/issues/287>.
namespace {
    template <class T> class Issue287 {};
    template <std::size_t N> class Issue287Pad {};
}
TEST(InitFunction, IncompleteTypeForClangBuiltin) {
    {
        ebd::fn<void(Issue287<Issue287Pad<0>>)> f1; (void)f1;
        ebd::fn<void(std::vector<Issue287Pad<0>>)> f2; (void)f2;
    }
    {
        ebd::unique_fn<void(Issue287<Issue287Pad<1>>)> f1; (void)f1;
        ebd::unique_fn<void(std::vector<Issue287Pad<1>>)> f2; (void)f2;
    }
    {
        ebd::classic_fn<void(Issue287<Issue287Pad<2>>)> f1; (void)f1;
        ebd::classic_fn<void(std::vector<Issue287Pad<2>>)> f2; (void)f2;
    }
    {
        ebd::__safe_fn<void(Issue287<Issue287Pad<3>>)> f1; (void)f1;
        ebd::__safe_fn<void(std::vector<Issue287Pad<3>>)> f2; (void)f2;
    }
}

// InitFunction[56]
TEST(InitFunction, UnionCallablesWithMakeFnSignature) {
    {
        auto f = ebd::make_fn<int()>(ebd_test_union_callable{});
        ASSERT_EQ(f(), 42);
    }
    {
        ebd::fn<int()> f1 = ebd_test_union_callable{};
        ASSERT_EQ(f1(), 42);
        auto f2 = ebd::make_fn<ebd::fn>(ebd_test_union_callable{});
        ASSERT_EQ(f2(), 42);
    }
    {
        ebd::unique_fn<int()> f1 = ebd_test_union_callable{};
        ASSERT_EQ(f1(), 42);
        auto f2 = ebd::make_fn<ebd::unique_fn>(ebd_test_union_callable{});
        ASSERT_EQ(f2(), 42);
    }
    {
        ebd::classic_fn<int()> f1 = ebd_test_union_callable{};
        ASSERT_EQ(f1(), 42);
        auto f2 = ebd::make_fn<ebd::classic_fn>(ebd_test_union_callable{});
        ASSERT_EQ(f2(), 42);
    }
    {
        ebd::__safe_fn<int()> f1 = ebd_test_union_callable{};
        ASSERT_EQ(f1(), 42);
        auto f2 = ebd::make_fn<ebd::__safe_fn>(ebd_test_union_callable{});
        ASSERT_EQ(f2(), 42);
    }
    {
        ebd_test_union_callable obj{};
        ebd::fn_ref<int()> f1 = obj;
        ASSERT_EQ(f1(), 42);
        auto f2 = ebd::make_fn<ebd::fn_ref>(obj);
        ASSERT_EQ(f2(), 42);
    }
}
