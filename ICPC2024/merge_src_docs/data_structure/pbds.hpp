#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/tag_and_trait.hpp>
using namespace __gnu_pbds;

template<class T>
using ordered_set =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

template<class key_t, class value_t>
using hash_map = gp_hash_table<key_t, value_t>;

using ull = unsigned long long;
ull H[6] = {314159, 2653589, 3238462, 643383, 27950, 28841971};

struct CustomHash {
  ull operator() (const ull &x) const {
    ull y = 0;
    rep(i, 6) y ^= (x >> (10 * i)) * H[i];
    return y;
  }
};
