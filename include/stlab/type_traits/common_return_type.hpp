// SPDX-License-Identifier: BSL-1.0

#ifndef STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP
#define STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP

#include <utility>

namespace stlab {

namespace detail {

/// common_type implementation without std::decay
template <class T, class... Ts>
struct common_return_type;

template <class T>
struct common_return_type<T> {
    using type = T;
};

template <class T, class... Ts>
struct common_return_type {
    using type = decltype(true ? std::declval<typename common_return_type<T>::type>() :
                                 std::declval<typename common_return_type<Ts...>::type>());
};

} // namespace detail

template <class T, class... Ts>
using common_return_type_t = typename detail::common_return_type<T, Ts...>::type;

} // namespace stlab

#endif // STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP
