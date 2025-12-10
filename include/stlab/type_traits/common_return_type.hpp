// SPDX-License-Identifier: BSL-1.0

#ifndef STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP
#define STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP

#include <type_traits>
#include <utility>

namespace stlab {

namespace detail {

/// common_type implementation without std::decay
template <class T, class... Ts>
struct intermediate_return_type;

template <class T>
struct intermediate_return_type<T> {
    using type = T;
};

template <class T, class... Ts>
struct intermediate_return_type {
    using type =
        decltype(true ? std::declval<typename intermediate_return_type<T>::type>() :
                        std::declval<typename intermediate_return_type<Ts...>::type>());
};

template <class T, class... Ts>
struct common_return_type {
private:
    using intermediate_t = typename intermediate_return_type<T, Ts...>::type;
public:
    using type = std::conditional_t<std::is_reference_v<intermediate_t>,
                                    intermediate_t,
                                    std::remove_cv_t<intermediate_t>>;
};




} // namespace detail

template <class T, class... Ts>
using common_return_type_t = typename detail::common_return_type<T, Ts...>::type;

} // namespace stlab

#endif // STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP
