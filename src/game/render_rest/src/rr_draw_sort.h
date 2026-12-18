#pragma once
#include "rr_native_sort.h"
#include <utility>

namespace render_sort {
template<class Less>
void orderThree(Address* a, Address* b, Address* c, Less less) {
    if (less(*b, *a)) std::swap(*a, *b);
    if (less(*c, *b)) std::swap(*b, *c);
    if (less(*b, *a)) std::swap(*a, *b);
}

template<class Less>
std::pair<Address*, Address*> partitionDraw(Address* first, Address* end, Less less) {
    auto mid = first + (end - first) / 2;
    auto last = end - 1;
    if (last - first > 40) {
        auto step = (end - first) / 8;
        orderThree(first, first + step, first + 2 * step, less);
        orderThree(mid - step, mid, mid + step, less);
        orderThree(last - 2 * step, last - step, last, less);
        orderThree(first + step, mid, last - step, less);
    } else {
        orderThree(first, mid, last, less);
    }

    auto low = mid, high = mid + 1;
    while (low != first && !less(low[-1], *low) && !less(*low, low[-1])) --low;
    while (high != end && !less(*high, *low) && !less(*low, *high)) ++high;
    auto left = low, right = high;
    for (;;) {
        for (; right != end; ++right) {
            if (less(*low, *right)) continue;
            if (less(*right, *low)) break;
            std::swap(*high++, *right);
        }
        for (; left != first; --left) {
            if (less(left[-1], *low)) continue;
            if (less(*low, left[-1])) break;
            std::swap(*--low, left[-1]);
        }
        if (left == first) {
            if (right == end) return {low, high};
            if (high != right) std::swap(*high, *low);
            std::swap(*low++, *right++);
            ++high;
        } else if (right == end) {
            --left;
            --low;
            if (left != low) std::swap(*left, *low);
            std::swap(*low, *--high);
        } else {
            std::swap(*--left, *right++);
        }
    }
}

template<class Less>
void adjustHeap(Address* first, int top, int count, Address value, Less less) {
    int hole = top;
    while (hole < count / 2) {
        int child = 2 * hole + 1;
        if (child + 1 < count && !less(first[child + 1], first[child])) ++child;
        first[hole] = first[child];
        hole = child;
    }
    while (hole > top) {
        int parent = (hole - 1) / 2;
        if (!less(first[parent], value)) break;
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

template<class Less>
void drawSort(Address* first, Address* end, int budget, Less less) {
    if (first == end) return;
    while (end - first > 32) {
        if (budget <= 0) {
            int count = static_cast<int>(end - first);
            for (int i = count / 2; i > 0; --i)
                adjustHeap(first, i - 1, count, first[i - 1], less);
            while (--count > 0) {
                Address value = first[count];
                first[count] = first[0];
                adjustHeap(first, 0, count, value, less);
            }
            return;
        }
        auto equal = partitionDraw(first, end, less);
        budget = budget / 2 + budget / 4;
        if (equal.first - first < end - equal.second) {
            drawSort(first, equal.first, budget, less);
            first = equal.second;
        } else {
            drawSort(equal.second, end, budget, less);
            end = equal.first;
        }
    }
    insertionSort(first, end, less);
}

template<bool material, class Memory>
void sortEntries(Address* first, Address* end, int budget, const Memory& memory) {
    drawSort(first, end, budget, [&](Address a, Address b) {
        const auto& left = memory.template get<Entry>(a);
        const auto& right = memory.template get<Entry>(b);
        if constexpr (material) return lessMaterial(memory, left, right);
        else return lessKey(left, right);
    });
}
}
