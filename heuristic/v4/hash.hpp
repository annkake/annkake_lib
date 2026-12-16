// 参照URL: https://github.com/annkake/annkake_lib
#pragma once
#include <cstdint>
using Hash = uint64_t;

inline Hash splitmix64(Hash x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
inline Hash pair_hash(int32_t x, int32_t y) {
    return splitmix64((Hash(uint32_t(x)) << 32) | uint32_t(y));
}
// 集合: H ^= h(old) ^ h(new); 多重集合: H += h(new) - h(old);
// 2点を1点にマージ: H ^= h(p) ^ h(q) ^ h(r);
// 同じ値には同じhash。状態間で意味が異なるnode IDを使わない。
// XORは同一要素の偶数個を相殺。順序付きなら位置も混ぜる。
// hash衝突はあり得る。未来の遷移に必要な情報もhashに含める。
// #ifdef LOCAL
// assert(state.hash == calc_hash(state)); // 全体再計算と比較
// #endif
