#pragma once
#ifndef USE_PCH
#include <bits/stdc++.h>
#endif

namespace __dbg {

template <typename T, typename = void>
struct is_iterable : std::false_type {};
template <typename T>
struct is_iterable<T, std::void_t<
    decltype(std::begin(std::declval<const T&>())),
    decltype(std::end(std::declval<const T&>()))>> : std::true_type {};

template <typename T, typename = void>
struct is_ostreamable : std::false_type {};
template <typename T>
struct is_ostreamable<T, std::void_t<
    decltype(std::declval<std::ostream&>() << std::declval<const T&>())>> : std::true_type {};

template <typename T, typename = void>
struct is_bool_proxy : std::false_type {};
template <typename T>
struct is_bool_proxy<T, std::void_t<
    decltype(std::declval<T&>().flip())>> : std::is_convertible<T, bool> {};

template <typename T> struct is_pair : std::false_type {};
template <typename A, typename B> struct is_pair<std::pair<A, B>> : std::true_type {};

template <typename T> struct is_tuple : std::false_type {};
template <typename... Args> struct is_tuple<std::tuple<Args...>> : std::true_type {};

template <typename T> struct is_bitset : std::false_type {};
template <std::size_t N> struct is_bitset<std::bitset<N>> : std::true_type {};

template <typename T> struct is_optional : std::false_type {};
template <typename A> struct is_optional<std::optional<A>> : std::true_type {};

template <typename T> struct is_variant : std::false_type {};
template <typename... Args> struct is_variant<std::variant<Args...>> : std::true_type {};

template <typename T> struct is_stack : std::false_type {};
template <typename A, typename C> struct is_stack<std::stack<A, C>> : std::true_type {};

template <typename T> struct is_queue : std::false_type {};
template <typename A, typename C> struct is_queue<std::queue<A, C>> : std::true_type {};

template <typename T> struct is_pq : std::false_type {};
template <typename A, typename C, typename Comp>
struct is_pq<std::priority_queue<A, C, Comp>> : std::true_type {};

#ifdef __SIZEOF_INT128__
inline void print_u128(__uint128_t x) {
    if (x == 0) {
        std::cerr << '0';
        return;
    }
    std::string s;
    while (x > 0) {
        s.push_back(char('0' + int(x % 10)));
        x /= 10;
    }
    std::reverse(s.begin(), s.end());
    std::cerr << s;
}

inline void print_i128(__int128_t x) {
    if (x < 0) {
        std::cerr << '-';
        print_u128(static_cast<__uint128_t>(-(x + 1)) + 1);
    } else {
        print_u128(static_cast<__uint128_t>(x));
    }
}
#endif

template <typename T>
void print(const T& x) {
    using U = std::remove_cv_t<std::remove_reference_t<T>>;

    if constexpr (std::is_same_v<U, bool> ||
                  std::is_same_v<U, std::vector<bool>::reference> ||
                  is_bool_proxy<U>::value) {
        std::cerr << (static_cast<bool>(x) ? "true" : "false");
    } else if constexpr (std::is_same_v<U, char>) {
        std::cerr << '\'' << x << '\'';
    } else if constexpr (std::is_same_v<U, signed char> || std::is_same_v<U, unsigned char>) {
        std::cerr << static_cast<int>(x);
    } else if constexpr (std::is_same_v<U, std::string> || std::is_same_v<U, std::string_view>) {
        std::cerr << '\"' << x << '\"';
    } else if constexpr (std::is_same_v<U, const char*> || std::is_same_v<U, char*>) {
        if (x == nullptr) std::cerr << "nullptr";
        else std::cerr << '\"' << x << '\"';
    } else if constexpr (std::is_array_v<U> &&
                         std::is_same_v<std::remove_cv_t<std::remove_extent_t<U>>, char>) {
        std::cerr << '\"' << x << '\"';
    } else if constexpr (std::is_same_v<U, std::nullptr_t>) {
        std::cerr << "nullptr";
#ifdef __SIZEOF_INT128__
    } else if constexpr (std::is_same_v<U, __int128_t>) {
        print_i128(x);
    } else if constexpr (std::is_same_v<U, __uint128_t>) {
        print_u128(x);
#endif
    } else if constexpr (is_bitset<U>::value) {
        std::cerr << x;
    } else if constexpr (is_pair<U>::value) {
        std::cerr << '{';
        print(x.first);
        std::cerr << ", ";
        print(x.second);
        std::cerr << '}';
    } else if constexpr (is_tuple<U>::value) {
        if constexpr (std::tuple_size_v<U> == 0) {
            std::cerr << "()";
        } else {
            std::cerr << '(';
            std::size_t idx = 0;
            std::apply([&](const auto&... elems) {
                ((std::cerr << (idx++ ? ", " : ""), print(elems)), ...);
            }, x);
            std::cerr << ')';
        }
    } else if constexpr (is_optional<U>::value) {
        if (x.has_value()) print(*x);
        else std::cerr << "nullopt";
    } else if constexpr (is_variant<U>::value) {
        std::visit([](const auto& v) { print(v); }, x);
    } else if constexpr (is_stack<U>::value) {
        auto cp = x;
        std::cerr << '{';
        bool first = true;
        while (!cp.empty()) {
            if (!first) std::cerr << ", ";
            first = false;
            print(cp.top());
            cp.pop();
        }
        std::cerr << '}';
    } else if constexpr (is_queue<U>::value) {
        auto cp = x;
        std::cerr << '{';
        bool first = true;
        while (!cp.empty()) {
            if (!first) std::cerr << ", ";
            first = false;
            print(cp.front());
            cp.pop();
        }
        std::cerr << '}';
    } else if constexpr (is_pq<U>::value) {
        auto cp = x;
        std::cerr << '{';
        bool first = true;
        while (!cp.empty()) {
            if (!first) std::cerr << ", ";
            first = false;
            print(cp.top());
            cp.pop();
        }
        std::cerr << '}';
    } else if constexpr (is_iterable<U>::value) {
        std::cerr << '{';
        bool first = true;
        for (auto&& elem : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(elem);
        }
        std::cerr << '}';
    } else if constexpr (is_ostreamable<U>::value) {
        std::cerr << x;
    } else {
        static_assert(!std::is_same_v<T, T>, "Type is not printable in debug()");
    }
}

inline void print_args() {
    std::cerr << "]\n";
}

template <typename T, typename... Args>
void print_args(const T& first, const Args&... rest) {
    print(first);
    if constexpr (sizeof...(rest) > 0) {
        std::cerr << ", ";
    }
    print_args(rest...);
}

} // namespace __dbg

#define debug(...)                                      \
    do {                                                \
        std::cerr << "[" << #__VA_ARGS__ << "] = [";    \
        __dbg::print_args(__VA_ARGS__);                 \
    } while (0)
