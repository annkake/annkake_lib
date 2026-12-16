// 参照URL: https://github.com/annkake/annkake_lib
// ahc_v4のdebugを拡張。pair/tuple/vector/set/map/独自structを再帰表示。
// 独自structは auto debug_fields() const { return std::tie(a, b); } など。
#pragma once
#include <bits/stdc++.h>
#ifdef LOCAL
namespace ahc_debug_detail {
template<class T> void print(const T& x) {
    if constexpr (requires { x.debug_fields(); }) print(x.debug_fields());
    else if constexpr (requires { x.val(); }) print(x.val());
    else if constexpr (std::is_convertible_v<const T&, std::string_view>) std::cerr << x;
    else if constexpr (requires { std::tuple_size<T>::value; }) {
        std::cerr << '(';
        bool first = true;
        std::apply([&](const auto&... a) {
            ((std::cerr << (first ? "" : ", "), first = false, print(a)), ...);
        }, x);
        std::cerr << ')';
    } else if constexpr (requires { std::begin(x); std::end(x); }) {
        std::cerr << '{';
        bool first = true;
        for (const auto& a : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(a);
        }
        std::cerr << '}';
    } else if constexpr (requires { std::cerr << x; }) std::cerr << x;
    else std::cerr << "<unprintable>";
}
}
#undef debug
#define debug(x) do { std::cerr << #x << " = "; ahc_debug_detail::print((x)); std::cerr << '\n'; } while (false)
#endif
// stdoutは変更しない。debug_fieldsのtieは表示用。undoのsnapshotには値コピーを使う。
