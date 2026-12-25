
// C++17 / C++20 / C++23
// Pre-published template: https://github.com/SenZ16/CP-Template

// C headers
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfenv>
#include <cfloat>
#include <cinttypes>
#include <climits>
#include <clocale>
#include <cmath>
#include <csetjmp>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>

// C++ standard headers (C++17)
#include <algorithm>
#include <array>
#include <atomic>
#include <any>
#include <bitset>
#include <charconv>
#include <chrono>
#include <codecvt>
#include <complex>
#include <condition_variable>
#include <deque>
#include <exception>
#include <execution>
#include <filesystem>
#include <forward_list>
#include <functional>
#include <future>
#include <initializer_list>
#include <iomanip>
#include <ios>
#include <iosfwd>
#include <iostream>
#include <istream>
#include <iterator>
#include <limits>
#include <list>
#include <locale>
#include <map>
#include <memory>
#include <memory_resource>
#include <mutex>
#include <new>
#include <numeric>
#include <optional>
#include <ostream>
#include <queue>
#include <random>
#include <ratio>
#include <regex>
#include <scoped_allocator>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <string_view>
#include <system_error>
#include <thread>
#include <tuple>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <valarray>
#include <variant>
#include <vector>

// C++20 headers
#if __cplusplus > 201703L && defined(__has_include)
    #if __has_include(<bit>)
        #include <bit>
    #endif
    #if __has_include(<compare>)
        #include <compare>
    #endif
    #if __has_include(<concepts>)
        #include <concepts>
    #endif
    #if __has_include(<coroutine>)
        #include <coroutine>
    #endif
    #if __has_include(<format>)
        #include <format>
    #endif
    #if __has_include(<numbers>)
        #include <numbers>
    #endif
    #if __has_include(<ranges>)
        #include <ranges>
    #endif
    #if __has_include(<span>)
        #include <span>
    #endif
    #if __has_include(<source_location>)
        #include <source_location>
    #endif
    #if __has_include(<stop_token>)
        #include <stop_token>
    #endif
    #if __has_include(<syncstream>)
        #include <syncstream>
    #endif
#endif

// C++23 headers
#if __cplusplus > 202002L && defined(__has_include)
    #if __has_include(<expected>)
        #include <expected>
    #endif
    #if __has_include(<flat_map>)
        #include <flat_map>
    #endif
    #if __has_include(<flat_set>)
        #include <flat_set>
    #endif
    #if __has_include(<generator>)
        #include <generator>
    #endif
    #if __has_include(<mdspan>)
        #include <mdspan>
    #endif
    #if __has_include(<print>)
        #include <print>
    #endif
    #if __has_include(<stacktrace>)
        #include <stacktrace>
    #endif
    #if __has_include(<spanstream>)
        #include <spanstream>
    #endif
#endif

using namespace std;

// Type aliases
using ll = long long;
using ull = unsigned long long;
using ld = long double;

using vi = vector<int>;
using vll = vector<ll>;
using vs = vector<string>;

using vvi = vector<vi>;
using vvll = vector<vll>;

using pii = pair<int, int>;
using pll = pair<ll, ll>;

// Macros
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

// Constants
constexpr int MOD = 1'000'000'007;
constexpr int INF = 1'000'000'000;
constexpr ll LINF = 4'000'000'000'000'000'000LL;

// Configuration
constexpr bool CASES = false;
constexpr bool DEBUG_MODE = true;
constexpr bool IS_INTERACTIVE = false;

// Optional C++23 print support
#if defined(__cpp_lib_print) && __cpp_lib_print >= 202207L
    #define HAS_STD_PRINT 1
#else
    #define HAS_STD_PRINT 0
#endif

// Debugging
namespace debug_tools {

template<typename T, typename = void>
struct is_iterable : false_type {};

template<typename T>
struct is_iterable<T, void_t<
    decltype(begin(declval<const T&>())),
    decltype(end(declval<const T&>()))
>> : true_type {};

template<typename T>
struct is_pair : false_type {};

template<typename A, typename B>
struct is_pair<pair<A, B>> : true_type {};

template<typename T, typename = void>
struct is_streamable : false_type {};

template<typename T>
struct is_streamable<T, void_t<
    decltype(cerr << declval<const T&>())
>> : true_type {};

template<typename T>
void print_value(const T& value) {
    using U = decay_t<T>;

    if constexpr (is_same_v<U, string> ||
                  is_same_v<U, string_view>) {
        cerr << '"' << value << '"';
    }
    else if constexpr (is_same_v<U, bool>) {
        cerr << boolalpha << value << noboolalpha;
    }
    else if constexpr (is_pair<U>::value) {
        cerr << '(';
        print_value(value.first);
        cerr << ", ";
        print_value(value.second);
        cerr << ')';
    }
    else if constexpr (is_iterable<U>::value) {
        cerr << '{';
        bool first = true;

        for (const auto& element : value) {
            if (!first) cerr << ", ";
            first = false;
            print_value(element);
        }

        cerr << '}';
    }
    else if constexpr (is_streamable<U>::value) {
        cerr << value;
    }
    else {
        cerr << "<unprintable>";
    }
}

template<typename T>
void debug_impl(const char* names, T&& value) {
    cerr << names << " = ";
    print_value(value);
    cerr << '\n';
}

template<typename T, typename... Args>
void debug_impl(const char* names, T&& value, Args&&... args) {
    const char* comma = strchr(names, ',');

    if (!comma) {
        debug_impl(names, forward<T>(value));
        return;
    }

    cerr.write(names, comma - names) << " = ";
    print_value(value);
    cerr << " | ";

    debug_impl(comma + 1, forward<Args>(args)...);
}

} // namespace debug_tools

#ifdef DEBUG_MODE
#define debug(...) \
    do { \
        if constexpr (DEBUG_MODE) \
            debug_tools::debug_impl(#__VA_ARGS__, __VA_ARGS__); \
    } while (false)
#else
#define debug(...)
#endif

// Function declarations
void solve();

// Main
int main() {
    ios::sync_with_stdio(false);
    cin.tie(IS_INTERACTIVE ? &cout : nullptr);

    int t = 1;
    if (CASES) cin >> t;

    while (t--) solve();
}

// Solution
void solve() {

}
