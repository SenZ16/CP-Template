// Pre-published template: https://github.com/SenZ16/CP-Template

#include <bits/stdc++.h>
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
constexpr int MOD = 1e9 + 7;
constexpr int INF = 1e9;
constexpr ll LINF = 4e18;

// Configuration
constexpr bool CASES = false;
constexpr bool DEBUG = true;

// Debugging
#ifdef __GNUC__
#define debug(...) \
    do { \
        if constexpr (DEBUG) \
            debug_impl(#__VA_ARGS__, __VA_ARGS__); \
    } while (false)

template<typename T>
void debug_impl(const char* names, T&& value) {
    cerr << names << " = " << value << '\n';
}

template<typename T, typename... Args>
void debug_impl(const char* names, T&& value, Args&&... args) {
    const char* comma = strchr(names, ',');
    cerr.write(names, comma - names)
        << " = " << value << " | ";

    debug_impl(comma + 1, forward<Args>(args)...);
}
#else
#define debug(...)
#endif

// Function declarations
void solve();

// Main
int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    if (CASES) cin >> t;

    while (t--) solve();
}

// Solution
void solve() {

}
