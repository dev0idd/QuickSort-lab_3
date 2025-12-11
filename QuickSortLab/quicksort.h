#pragma once

#include <algorithm>
#include <utility>

namespace sorting {

    constexpr size_t INSERTION_SORT_THRESHOLD = 16;

    namespace detail {

        // выбор опорного элемента как медианы из трех элементов
        template<typename T, typename Compare>
        T* median_of_three(T* a, T* b, T* c, Compare comp) {
            if (comp(*a, *b)) {
                if (comp(*b, *c)) return b;
                else if (comp(*a, *c)) return c;
                else return a;
            }
            else {
                if (comp(*a, *c)) return a;
                else if (comp(*b, *c)) return c;
                else return b;
            }
        }

        template<typename T, typename Compare>
        T* partition(T* first, T* last, Compare comp) {
            T* mid = first + (last - first) / 2;
            T* pivot = median_of_three(first, mid, last - 1, comp);

            // Перемещаем опорный элемент в конец
            std::swap(*pivot, *(last - 1));
            pivot = last - 1;

            T* i = first;
            T* j = last - 2;

            while (i <= j) {
                while (i <= j && comp(*i, *pivot)) {
                    ++i;
                }
                while (i <= j && comp(*pivot, *j)) {
                    --j;
                }
                if (i <= j) {
                    std::swap(*i, *j);
                    ++i;
                    --j;
                }
            }

            std::swap(*i, *pivot);
            return i;
        }

        // сортировки вставками для коротких интервалов
        template<typename T, typename Compare>
        void insertion_sort(T* first, T* last, Compare comp) {
            if (first == last) return;

            for (T* i = first + 1; i < last; ++i) {
                T key = std::move(*i);
                T* j = i - 1;

                while (j >= first && comp(key, *j)) {
                    *(j + 1) = std::move(*j);
                    --j;
                }

                *(j + 1) = std::move(key);
            }
        }

        // исключение хвостовой рекурсии
        template<typename T, typename Compare>
        void quick_sort_impl(T* first, T* last, Compare comp) {
            while (last - first > 1) {
                if (last - first <= INSERTION_SORT_THRESHOLD) {
                    insertion_sort(first, last, comp);
                    return;
                }

                T* pivot = partition(first, last, comp);

                if (pivot - first < last - pivot - 1) {
                    quick_sort_impl(first, pivot, comp);
                    first = pivot + 1;
                }
                else {
                    quick_sort_impl(pivot + 1, last, comp);
                    last = pivot;
                }
            }
        }

    }

    template<typename T, typename Compare>
    void sort(T* first, T* last, Compare comp) {
        if (first == last || first + 1 == last) return;
        detail::quick_sort_impl(first, last, comp);
    }

}