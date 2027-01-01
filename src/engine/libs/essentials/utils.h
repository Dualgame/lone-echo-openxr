#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include <stdlib.h>
#include <utility>
#include "engine/libs/numerics/uint24.h"

namespace NRadEngine {

template <class T> inline void swap(T &a, T &b) {
    T t = a;
    a = b;
    b = t;
}

template <class A, class B> struct CompareSimpleTypes {
    static __int64 Compare(const A &a, const B &b) { return (__int64)(a > b) - (__int64)(b > a); }
};

template <class T, class I> struct SwapSimpleTypes {
    static void Swap(T *data, unsigned __int64 l, unsigned __int64 r) {
        T swapval = std::move(data[l]);
        data[l] = std::move(data[r]);
        data[r] = std::move(swapval);
    }
};

template <class F, class P, class K>
unsigned __int64 BinarySearch(const P &items, unsigned __int64 count, const K &key, const F &f) {
    RAD_ASSERT(count != (unsigned __int64)-1);
    unsigned __int64 low = 0;
    unsigned __int64 high = count;
    while (low < high) {
        unsigned __int64 center = low + (high - low) / 2;
        __int64 compare = f(items[center], key);
        if (compare > 0)
            high = center;
        else if (compare < 0)
            low = center + 1;
        else
            return center;
    }
    return (unsigned __int64)-1;
}
template <class T, class K> unsigned __int64 BinarySearch(T *const &items, unsigned __int64 count, const K &key) {
    const auto comparefn = [](T &l, const K &k) { return T::Compare(l, k); };
    return BinarySearch(items, count, key, comparefn);
}
template <class T, class P, class K> unsigned __int64 BinarySearch(const P &items, unsigned __int64 count, const K &key) {
    const auto comparefn = [](decltype(items[0]) l, const K &k) { return T::Compare(l, k); };
    return BinarySearch(items, count, key, comparefn);
}
template <class F, class P, class K>
unsigned int BinarySearch(const P &items, unsigned __int64 count, const K &key, unsigned __int64 &index, const F &f) {
    RAD_ASSERT(count != (unsigned __int64)-1);
    unsigned __int64 low = 0;
    unsigned __int64 high = count;
    while (low < high) {
        unsigned __int64 center = low + (high - low) / 2;
        __int64 compare = f(items[center], key);
        if (compare > 0) high = center;
        else if (compare < 0) low = center + 1;
        else { index = center; return 1; }
    }
    RAD_ASSERT(low == high);
    index = high;
    return 0;
}
template <class T, class K> __forceinline unsigned int BinarySearch(T *const &items, unsigned __int64 count, const K &key, unsigned __int64 &index) {
    const auto comparefn = [](T &l, const K &k) { return T::Compare(l, k); };
    return BinarySearch(items, count, key, index, comparefn);
}
template <class T, class P, class K> unsigned int BinarySearch(const P &items, unsigned __int64 count, const K &key, unsigned __int64 &index) {
    const auto comparefn = [](decltype(items[0]) l, const K &k) { return T::Compare(l, k); };
    return BinarySearch(items, count, key, index, comparefn);
}

template <class F, class T, class I, class S, __int64 STACKSIZE>
void Sort(T *data, unsigned __int64 count, const F &comparefn, const S &swapfn) {
    if (count < 2)
        return;
    unsigned __int64 stack[STACKSIZE][2] = {{0, count - 1}};
    unsigned __int64 *const base = stack[0];
    unsigned __int64 *iter = base;
    while (iter >= base) {
        const unsigned __int64 left = iter[0];
        const unsigned __int64 right = iter[1];
        iter -= 2;
        unsigned __int64 pivotstart = (left + right) >> 1;
        swapfn(data, pivotstart, right);
        const T &pivotvalue = data[right];
        pivotstart = left;
        unsigned __int64 pivotend = pivotstart;
        for (unsigned __int64 i = left; i < right; ++i) {
            const __int64 cmp = comparefn(data[i], pivotvalue);
            if (cmp < 0) {
                if (i > pivotstart) {
                    if (pivotend != pivotstart)
                        swapfn(data, pivotend, pivotstart);
                    if (i != pivotend)
                        swapfn(data, i, pivotstart);
                }
                ++pivotstart;
                ++pivotend;
            } else if (cmp == 0) {
                if (i != pivotend)
                    swapfn(data, i, pivotend);
                ++pivotend;
            }
        }
        if (right != pivotend)
            swapfn(data, right, pivotend);
        if (pivotstart > left + 1) {
            iter += 2;
            iter[0] = left;
            iter[1] = pivotstart - 1;
        }
        if (pivotend + 1 < right) {
            iter += 2;
            iter[0] = pivotend + 1;
            iter[1] = right;
        }
        RAD_ASSERT(iter < base + (STACKSIZE * 2));
    }
}
template <class F, class T, class I, class S> inline void Sort(I data, unsigned __int64 count, const F &comparefn, const S &swapfn) {
    Sort<F, T, I, S, 512>(data, count, comparefn, swapfn);
}
template <class F, class T, class I> inline void Sort(I data, unsigned __int64 count, const F &comparefn) {
    auto swapfn = [](I d, unsigned __int64 l, unsigned __int64 r) { SwapSimpleTypes<T, I>::Swap(d, l, r); };
    Sort<F, T, I, decltype(swapfn)>(data, count, comparefn, swapfn);
}
template <class C, class T, class I> inline void Sort(I data, unsigned __int64 count) {
    auto comparefn = [](const T &l, const T &r) -> __int64 { return C::Compare(l, r); };
    auto swapfn = [](I d, unsigned __int64 l, unsigned __int64 r) { SwapSimpleTypes<T, I>::Swap(d, l, r); };
    Sort<decltype(comparefn), T, I, decltype(swapfn)>(data, count, comparefn, swapfn);
}

template <int A, class T> inline T align(T v) {
    return v + ((0 - v) & (A - 1));
}
template <int A, class T> inline T *align(T *x) {
    return (T *)((char *)x + ((0 - (unsigned __int64)x) & (A - 1)));
}

template <class T> inline T align(T v, T a) {
    RAD_ASSERT(!(a & (a - 1)));
    return v + ((0 - v) & (a - 1));
}
#ifdef LEQ_ANDROID
inline unsigned __int64 align(unsigned __int64 v, unsigned long a) { return align<unsigned __int64>(v, a); }  // sizeof is unsigned long on LP64
#endif

template <int A> inline unsigned __int64 DeterminePadding(unsigned __int64 size) {
    if (A == 0)
        return 0;
    else
        return align<A>(size) - size;
}

inline unsigned int BFlip_U(unsigned int v) { return _byteswap_ulong(v); }
inline unsigned short BFlip_U(unsigned short v) { return _byteswap_ushort(v); }
inline unsigned __int64 BFlip_U(unsigned __int64 v) { return _byteswap_uint64(v); }
template <class T> inline void BFlip_XU(T &v) { v = BFlip_U(v); }

}
namespace NRadEngine {
union realuint32 {
public:
    float f;
    int i;
    unsigned int u;
};
}
static_assert(sizeof(::NRadEngine::realuint32) == 4, "sizeof NRadEngine::realuint32");

namespace NRadEngine {
template <class T, class F> inline void bitcast_(const F &from, T &to) {
    const unsigned char *src = (const unsigned char *)&from;
    unsigned char *dst = (unsigned char *)&to;
    for (unsigned __int64 i = 0; i < sizeof(T); i++)
        dst[i] = src[i];
}
template <class T, class F> inline T bitcast_(const F &from) {
    T to;
    bitcast_(from, to);
    return to;
}
}

namespace NRadEngine {
template <class C, class D, class S1, class S2>
void MergeSortedArrays(D &dst, unsigned __int64 dstoffset, const S1 &src1, unsigned __int64 offset1, unsigned __int64 count1, const S2 &src2, unsigned __int64 offset2,
                       unsigned __int64 count2, const C &cmp) {
    const unsigned __int64 dstcount = count1 + count2;
    unsigned __int64 cur1 = offset1;
    unsigned __int64 cur2 = offset2;
    for (unsigned __int64 i = 0; i < dstcount; ++i) {
        if (cur1 - offset1 == count1)
            dst[dstoffset + i] = src2[cur2++];
        else if (cur2 - offset2 == count2)
            dst[dstoffset + i] = src1[cur1++];
        else if (cmp(src1[cur1], src2[cur2]) <= 0)
            dst[dstoffset + i] = src1[cur1++];
        else
            dst[dstoffset + i] = src2[cur2++];
    }
}
template <class C, class D, class T>
void StableSort(D &data, T &temp, unsigned __int64 offset, unsigned __int64 count, const C &comparefn) {
    if (count <= 1)
        return;
    for (unsigned __int64 width = 1; width < count; width += width) {
        for (unsigned __int64 i = 0; i + width < count; i += width * 2) {
            const unsigned __int64 start = offset + i;
            const unsigned __int64 mid = start + width;
            unsigned __int64 end = mid + width;
            end = end < offset + count ? end : offset + count;
            if (comparefn(data[mid - 1], data[mid]) <= 0)
                continue;
            MergeSortedArrays(temp, start, data, start, width, data, mid, end - mid, comparefn);
            for (unsigned __int64 j = start; j < end; ++j)
                data[j] = temp[j];
        }
    }
}
template <class C, class D, class T>
inline void StableSort(D &data, T &temp, unsigned __int64 count, const C &comparefn) { StableSort(data, temp, 0, count, comparefn); }
template <class C, class T>
inline void StableSort(T *data, T *temp, unsigned __int64 count, const C &comparefn) { StableSort<C, T *, T *>(data, temp, count, comparefn); }
}

#include <intrin.h>
namespace NRadEngine {
inline unsigned __int64 HowManyBitsSet(unsigned __int64 v) { return __popcnt64(v); }
}

#include <type_traits>
namespace NRadEngine {
inline unsigned int LeastSignificantBit(unsigned int v) {
    RAD_ASSERT(v != 0);
    unsigned RAD_LONG index;
    _BitScanForward(&index, v);
    return index;
}
inline unsigned __int64 LeastSignificantBit(unsigned __int64 v) {
    RAD_ASSERT(v != 0);
    unsigned RAD_LONG index;
    _BitScanForward64(&index, v);
    return index;
}
inline unsigned int MostSignificantBit(unsigned int v) {
    RAD_ASSERT(v != 0);
    unsigned RAD_LONG index;
    _BitScanReverse(&index, v);
    return index;
}
inline unsigned __int64 MostSignificantBit(unsigned __int64 v) {
    RAD_ASSERT(v != 0);
    unsigned RAD_LONG index;
    _BitScanReverse64(&index, v);
    return index;
}
template <class T> inline typename std::make_unsigned<T>::type BitsRequired(T min, T max) {
    RAD_ASSERT(max >= min);
    return min == max ? 0 : MostSignificantBit((typename std::make_unsigned<T>::type)(max - min)) + 1;
}
template <class T> inline T BitsRequired(T v) { return v == 0 ? 0 : MostSignificantBit(v) + 1; }
}
namespace NRadEngine {
template <class T> inline unsigned int isaligned(T p, unsigned __int64 a) { RAD_ASSERT(!(a & (a - 1))); return ((unsigned __int64)p & (a - 1)) == 0; }
}
namespace NRadEngine {
inline unsigned short BFlip_(unsigned short v) { return v; }
inline unsigned int BFlip_(unsigned int v) { return v; }
inline float BFlip_(float v) { return v; }
}

namespace NRadEngine {
template <class T> inline T MaskLeastSignificantBit(T v) { return v & (~v + 1); }
}
