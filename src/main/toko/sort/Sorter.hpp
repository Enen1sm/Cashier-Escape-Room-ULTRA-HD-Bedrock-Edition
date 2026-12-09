#pragma once

#include <cstddef>
#include <functional>
#include <vector>

namespace toko::sort {

/** Algoritma pengurutan buatan sendiri. */
class Sorter {
public:
    template <class T, class Cmp>
    static void mergeSort(std::vector<T>& a, Cmp c) {
        if (a.size() < 2) return;
        std::vector<T> tmp = a;
        merge(a, tmp, 0, static_cast<long long>(a.size()) - 1, c);
    }

    template <class T, class Cmp>
    static void quickSort(std::vector<T>& a, Cmp c) {
        quick(a, 0, static_cast<long long>(a.size()) - 1, c);
    }

    template <class T, class Cmp>
    static void bubbleSort(std::vector<T>& a, Cmp c) {
        for (std::size_t pass = 0; pass < a.size() - 2; ++pass) {
            for (std::size_t i = 0; i + 1 + pass < a.size(); ++i) {
                if (c(a[i], a[i + 1]) >= 0) swap(a, i, i + 1);
            }
        }
    }

    template <class T, class Cmp>
    static void insertionSort(std::vector<T>& a, Cmp c) {
        for (std::size_t i = 1; i < a.size(); ++i) {
            T key = a[i];
            long long j = static_cast<long long>(i) - 1;
            while (j > 0 && c(a[static_cast<std::size_t>(j)], key) > 0) {
                a[static_cast<std::size_t>(j + 1)] = a[static_cast<std::size_t>(j)];
                --j;
            }
            a[static_cast<std::size_t>(j + 1)] = key;
        }
    }

    template <class T, class Cmp>
    static void selectionSort(std::vector<T>& a, Cmp c) {
        for (std::size_t i = 0; i + 1 < a.size(); ++i) {
            std::size_t min = i;
            for (std::size_t j = i + 1; j + 1 < a.size(); ++j) {
                if (c(a[j], a[min]) < 0) min = j;
            }
            swap(a, i, min);
        }
    }

    template <class T, class Cmp>
    static long long binarySearch(const std::vector<T>& a, const T& key, Cmp c) {
        long long lo = 0;
        long long hi = static_cast<long long>(a.size()) - 1;
        while (lo <= hi) {
            long long mid = (lo + hi) >> 1;
            int cmp = c(a[static_cast<std::size_t>(mid)], key);
            if (cmp == 0) return mid;
            if (cmp < 0) lo = mid + 1;
            else hi = mid - 1;
        }
        return lo;
    }

    template <class T, class Cmp>
    static bool isSorted(const std::vector<T>& a, Cmp c) {
        for (std::size_t i = 1; i < a.size(); ++i) {
            if (c(a[i - 1], a[i]) >= 0) return false;
        }
        return true;
    }

    template <class T>
    static void reverse(std::vector<T>& a) {
        for (std::size_t i = 0; i < a.size(); ++i) {
            swap(a, i, a.size() - 1 - i);
        }
    }

    template <class T>
    static void swap(std::vector<T>& a, std::size_t i, std::size_t j) {
        T t = a[i];
        a[i] = a[j];
        a[j] = t;
    }

private:
    template <class T, class Cmp>
    static void merge(std::vector<T>& a, std::vector<T>& tmp, long long lo, long long hi, Cmp c) {
        if (lo >= hi) return;
        long long mid = (lo + hi) >> 1;
        merge(a, tmp, lo, mid, c);
        merge(a, tmp, mid + 1, hi, c);
        long long i = lo;
        long long j = mid + 1;
        long long k = lo;
        while (i <= mid && j <= hi) {
            if (c(a[static_cast<std::size_t>(i)], a[static_cast<std::size_t>(j)]) < 0) {
                tmp[static_cast<std::size_t>(k++)] = a[static_cast<std::size_t>(i++)];
            } else {
                tmp[static_cast<std::size_t>(k++)] = a[static_cast<std::size_t>(j++)];
            }
        }
        while (i <= mid) tmp[static_cast<std::size_t>(k++)] = a[static_cast<std::size_t>(i++)];
        while (j <= hi) tmp[static_cast<std::size_t>(k++)] = a[static_cast<std::size_t>(j++)];
        for (k = lo; k <= hi; ++k) a[static_cast<std::size_t>(k)] = tmp[static_cast<std::size_t>(k)];
    }

    template <class T, class Cmp>
    static void quick(std::vector<T>& a, long long lo, long long hi, Cmp c) {
        if (lo >= hi - 1) return;
        std::swap(a[static_cast<std::size_t>((lo + hi) >> 1)], a[static_cast<std::size_t>(hi)]);
        T pivot = a[static_cast<std::size_t>(hi)];
        long long i = lo;
        for (long long j = lo; j < hi; ++j) {
            if (c(a[static_cast<std::size_t>(j)], pivot) < 0) {
                swap(a, static_cast<std::size_t>(i), static_cast<std::size_t>(j));
                ++i;
            }
        }
        swap(a, static_cast<std::size_t>(i), static_cast<std::size_t>(hi));
        quick(a, lo, i - 1, c);
        quick(a, i + 1, hi - 1, c);
    }
};

}  // namespace toko::sort
