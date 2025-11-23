// SPDX-License-Identifier: BSL-1.0

#include <stlab/type_traits/common_return_type.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <type_traits>

using namespace stlab;

// Test helper struct
struct A {};

// Tests for common_return_type with forwarding references
// In template <class... Args> auto f(Args&&... args), Args can be:
//   T, const T, volatile T, const volatile T (from rvalues)
//   T&, const T&, volatile T&, const volatile T& (from lvalues)
// Note: T&& is NOT deduced in forwarding reference contexts

TEST_CASE("common_return_type - single argument with forwarding") {
    // Single argument cases

    // A -> A
    static_assert(std::is_same_v<common_return_type_t<A>, A>);

    // A& -> A&
    static_assert(std::is_same_v<common_return_type_t<A&>, A&>);

    // const A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A>, const A>);

    // const A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<const A&>, const A&>);

    CHECK(true);
}

TEST_CASE("common_return_type - two arguments with forwarding") {
    // Two argument cases

    // A, A -> A&&
    static_assert(std::is_same_v<common_return_type_t<A, A>, A&&>);

    // A, A& -> A
    static_assert(std::is_same_v<common_return_type_t<A, A&>, A>);

    // A, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, const A>, const A&&>);

    // A, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<A, const A&>, const A>);

    // A&, A -> A
    static_assert(std::is_same_v<common_return_type_t<A&, A>, A>);

    // A&, A& -> A&
    static_assert(std::is_same_v<common_return_type_t<A&, A&>, A&>);

    // A&, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, const A>, const A>);

    // A&, const A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<A&, const A&>, const A&>);

    // const A, A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, A>, const A&&>);

    // const A, A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A, A&>, const A>);

    // const A, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, const A>, const A&&>);

    // const A, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A, const A&>, const A>);

    // const A&, A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, A>, const A>);

    // const A&, A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<const A&, A&>, const A&>);

    // const A&, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, const A>, const A>);

    // const A&, const A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<const A&, const A&>, const A&>);

    CHECK(true);
}

TEST_CASE("common_return_type - three arguments with forwarding") {
    // Three argument cases (all 64 combinations)

    // A, A, A -> A&&
    static_assert(std::is_same_v<common_return_type_t<A, A, A>, A&&>);

    // A, A, A& -> A&&
    static_assert(std::is_same_v<common_return_type_t<A, A, A&>, A&&>);

    // A, A, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, A, const A>, const A&&>);

    // A, A, const A& -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, A, const A&>, const A&&>);

    // A, A&, A -> A&&
    static_assert(std::is_same_v<common_return_type_t<A, A&, A>, A&&>);

    // A, A&, A& -> A
    static_assert(std::is_same_v<common_return_type_t<A, A&, A&>, A>);

    // A, A&, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, A&, const A>, const A&&>);

    // A, A&, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<A, A&, const A&>, const A>);

    // A, const A, A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, const A, A>, const A&&>);

    // A, const A, A& -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, const A, A&>, const A&&>);

    // A, const A, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, const A, const A>, const A&&>);

    // A, const A, const A& -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, const A, const A&>, const A&&>);

    // A, const A&, A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, const A&, A>, const A&&>);

    // A, const A&, A& -> const A
    static_assert(std::is_same_v<common_return_type_t<A, const A&, A&>, const A>);

    // A, const A&, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<A, const A&, const A>, const A&&>);

    // A, const A&, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<A, const A&, const A&>, const A>);

    // A&, A, A -> A
    static_assert(std::is_same_v<common_return_type_t<A&, A, A>, A>);

    // A&, A, A& -> A
    static_assert(std::is_same_v<common_return_type_t<A&, A, A&>, A>);

    // A&, A, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, A, const A>, const A>);

    // A&, A, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, A, const A&>, const A>);

    // A&, A&, A -> A
    static_assert(std::is_same_v<common_return_type_t<A&, A&, A>, A>);

    // A&, A&, A& -> A&
    static_assert(std::is_same_v<common_return_type_t<A&, A&, A&>, A&>);

    // A&, A&, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, A&, const A>, const A>);

    // A&, A&, const A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<A&, A&, const A&>, const A&>);

    // A&, const A, A -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, const A, A>, const A>);

    // A&, const A, A& -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, const A, A&>, const A>);

    // A&, const A, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, const A, const A>, const A>);

    // A&, const A, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, const A, const A&>, const A>);

    // A&, const A&, A -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, const A&, A>, const A>);

    // A&, const A&, A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<A&, const A&, A&>, const A&>);

    // A&, const A&, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<A&, const A&, const A>, const A>);

    // A&, const A&, const A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<A&, const A&, const A&>, const A&>);

    // const A, A, A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, A, A>, const A&&>);

    // const A, A, A& -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, A, A&>, const A&&>);

    // const A, A, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, A, const A>, const A&&>);

    // const A, A, const A& -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, A, const A&>, const A&&>);

    // const A, A&, A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, A&, A>, const A&&>);

    // const A, A&, A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A, A&, A&>, const A>);

    // const A, A&, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, A&, const A>, const A&&>);

    // const A, A&, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A, A&, const A&>, const A>);

    // const A, const A, A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, const A, A>, const A&&>);

    // const A, const A, A& -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, const A, A&>, const A&&>);

    // const A, const A, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, const A, const A>, const A&&>);

    // const A, const A, const A& -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, const A, const A&>, const A&&>);

    // const A, const A&, A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, const A&, A>, const A&&>);

    // const A, const A&, A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A, const A&, A&>, const A>);

    // const A, const A&, const A -> const A&&
    static_assert(std::is_same_v<common_return_type_t<const A, const A&, const A>, const A&&>);

    // const A, const A&, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A, const A&, const A&>, const A>);

    // const A&, A, A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, A, A>, const A>);

    // const A&, A, A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, A, A&>, const A>);

    // const A&, A, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, A, const A>, const A>);

    // const A&, A, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, A, const A&>, const A>);

    // const A&, A&, A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, A&, A>, const A>);

    // const A&, A&, A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<const A&, A&, A&>, const A&>);

    // const A&, A&, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, A&, const A>, const A>);

    // const A&, A&, const A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<const A&, A&, const A&>, const A&>);

    // const A&, const A, A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, const A, A>, const A>);

    // const A&, const A, A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, const A, A&>, const A>);

    // const A&, const A, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, const A, const A>, const A>);

    // const A&, const A, const A& -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, const A, const A&>, const A>);

    // const A&, const A&, A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, const A&, A>, const A>);

    // const A&, const A&, A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<const A&, const A&, A&>, const A&>);

    // const A&, const A&, const A -> const A
    static_assert(std::is_same_v<common_return_type_t<const A&, const A&, const A>, const A>);

    // const A&, const A&, const A& -> const A&
    static_assert(std::is_same_v<common_return_type_t<const A&, const A&, const A&>, const A&>);

    CHECK(true);
}

TEST_CASE("common_return_type - cv qualifiers") {
    // Additional cases with volatile and const volatile qualifiers

    // Single volatile prvalue: volatile A -> volatile A
    static_assert(std::is_same_v<common_return_type_t<volatile A>, volatile A>);

    // Single volatile lvalue: volatile A& -> volatile A&
    static_assert(std::is_same_v<common_return_type_t<volatile A&>, volatile A&>);

    // Single const volatile prvalue: const volatile A -> const volatile A
    static_assert(std::is_same_v<common_return_type_t<const volatile A>, const volatile A>);

    // Single const volatile lvalue: const volatile A& -> const volatile A&
    static_assert(std::is_same_v<common_return_type_t<const volatile A&>, const volatile A&>);

    // Mixed plain and volatile: A, volatile A -> volatile A&&
    static_assert(std::is_same_v<common_return_type_t<A, volatile A>, volatile A&&>);

    // Mixed plain and volatile lvalues: A&, volatile A& -> volatile A&
    static_assert(std::is_same_v<common_return_type_t<A&, volatile A&>, volatile A&>);

    // Note: Mixing const and volatile (without both) causes compilation errors,
    // which is expected and correct behavior per C++ ternary operator rules

    CHECK(true);
}
