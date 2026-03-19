// SPDX-License-Identifier: BSL-1.0

#ifndef STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP
#define STLAB_TYPE_TRAITS_COMMON_RETURN_TYPE_HPP

#include <type_traits>
#include <utility>
#include <type_traits>

namespace stlab {

namespace detail {

/// stage_2 if

/// stage_1 if all types are of type void, the result is void.

template <class T, class... Ts>
struct all_void;

template <class T>
struct all_void<T> {
    static constexpr bool value = std::is_void_v<T>;
};

template <class T, class... Ts>
struct all_void {
    static constexpr bool value = std::is_void_v<T> && all_void<Ts...>::value;
};

template <class T, class... Ts>
using stage_1 = std::conditional_t<all_void<T, Ts...>::value, void, stage_2<T, Ts...>>;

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
