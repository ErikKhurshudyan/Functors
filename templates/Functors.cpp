#include "../headers/Functors.hpp"
#include <iterator>
#include <algorithm>
#include <utility>
#include <vector>
#include <cstdlib>
#include <cassert>
#include <ctime>

namespace My {

template <typename InputIterator, typename UnaryFunction>
UnaryFunction
for_each(InputIterator first, InputIterator last, UnaryFunction f)
{
    for (InputIterator it = first; it != last; ++it) {
        f(*it);
    }
    return f;
}

template <typename InputIterator, typename Predicate>
InputIterator
find_if(InputIterator first, InputIterator last, Predicate pred)
{
    for (InputIterator it = first; it != last; ++it) {
        if (pred(*it)) return first;
    }
    return last;
}



template <typename ForwardIterator>
ForwardIterator
adjacent_find(ForwardIterator first, ForwardIterator last)
{
    if (first == last) return last;
    ForwardIterator prev = first;
    ForwardIterator next = first;
    ++next;

    while (next != last) {
        if (*prev++ == *next++) return prev;
    }
    return last;
}

template <typename ForwardIterator, typename BinaryPredicate>
ForwardIterator
adjacent_find(ForwardIterator first, ForwardIterator last, BinaryPredicate binary_pred)
{
    if (first == last) return last;
    ForwardIterator prev = first;
    ForwardIterator next = first;
    ++next;

    while (next != last) {
        if (binary_pred(*prev++, *next++)) return prev;
    }
    return last;
}


template <typename InputIterator, typename ForwardIterator>
InputIterator
find_first_of(InputIterator first1, InputIterator last1,
              ForwardIterator first2, ForwardIterator last2)
{
    for (InputIterator it = first1; it != last1; ++it) {
        for (ForwardIterator it2 = first2; it2 != last2; ++it2) {
            if (*it == *it2) return it;
        }
    }
    return last1;
}

template <typename InputIterator, typename ForwardIterator, typename BinaryPredicate>
InputIterator
find_first_of(InputIterator first1, InputIterator last1,
              ForwardIterator first2, ForwardIterator last2, BinaryPredicate comp)
{
    for (InputIterator it = first1; it != last1; ++it) {
        for (ForwardIterator it2 = first2; it2 != last2; ++it2) {
            if (comp(*it, *it2)) return it;
        }
    }
    return last1;
}


template <typename InputIterator, typename Predicate>
typename std::iterator_traits<InputIterator>::difference_type
count_if(InputIterator first, InputIterator last, Predicate pred)
{
    typename std::iterator_traits<InputIterator>::difference_type size = 0;
    for (InputIterator it = first; it != last; ++it) {
        if (pred(*it)) ++size;
    }
    return size;
}

template <typename InputIterator, typename Predicate, typename Size>
void
count_if(InputIterator first, InputIterator last, 
              Predicate pred,
              Size& n)
{
    for (InputIterator it = first; it != last; ++it) {
        if (pred(*it)) ++n;
    }
}

template <typename InputIterator1, typename InputIterator2>
std::pair<InputIterator1, InputIterator2>
mismatch(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2)
{
    for (; first1 != last1; ++first1, ++first2) {
        if (!(*first1 == *first2)) return std::make_pair(first1, first2);
    }
    return std::make_pair(first1, first2);
}

template <typename InputIterator1, typename InputIterator2, 
          typename BinaryPredicate>
std::pair<InputIterator1, InputIterator2>
mismatch(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2,
         BinaryPredicate binary_pred)
{
    for (; first1 != last1; ++first1, ++first2) {
        if (!binary_pred(*first1, *first2)) return std::make_pair(first1, first2);
    }
    return std::make_pair(first1, first2);
}

template <typename InputIterator1, typename InputIterator2>
bool
equal(InputIterator1 first1, InputIterator1 last1,
           InputIterator2 first2)
{
    for (InputIterator1 it = first1; it != last1; ++it) {
        if (*it != *first2++) return false;
    }
    return true;
}


template <typename InputIterator1, typename InputIterator2, 
          typename BinaryPredicate>
bool equal(InputIterator1 first1, InputIterator1 last1,
           InputIterator2 first2, BinaryPredicate binary_pred)
{
    for (InputIterator1 it = first1; it != last1; ++it) {
        if (!binary_pred(*it, *first2++)) return false;
    }
    return true;
}


template <typename ForwardIterator1, typename ForwardIterator2>
ForwardIterator1
search(ForwardIterator1 first1, ForwardIterator1 last1,
        ForwardIterator2 first2, ForwardIterator2 last2)
{
    for (ForwardIterator1 it = first1; it != last1; ++it) {
        ForwardIterator1 temp = it;
        for (ForwardIterator2 it2 = first2; ; ++it2) {
            if (last2 == it2) return it;
            if (*temp++ != *it2) break;
        }
    }
    return last1;
}


template <typename ForwardIterator1, typename ForwardIterator2, typename BinaryPredicate>
ForwardIterator1
search(ForwardIterator1 first1, ForwardIterator1 last1,
        ForwardIterator2 first2, ForwardIterator2 last2, BinaryPredicate binary_pred)
{
    for (ForwardIterator1 it = first1; it != last1; ++it) {
        ForwardIterator1 temp = it;
        for (ForwardIterator2 it2 = first2; ; ++it2) {
            if (last2 == it2) return it;
            if (!binary_pred(*temp++, *it2)) break;
        }
    }
    return last1;
}

template <typename ForwardIterator, typename Integer, typename T>
ForwardIterator
search_n(ForwardIterator first, ForwardIterator last,
                         Integer count, const T& value)
{
    for (ForwardIterator it = first; it != last; ++it) {
        ForwardIterator temp = it;
        for (int i = 1; ; ++i) {
            if (*temp++ != value) break;
            if (i == count) return it;
        }
    }
    return last;
}

template <typename ForwardIterator, typename Integer, typename T, typename BinaryPredicate>
ForwardIterator
search_n(ForwardIterator first, ForwardIterator last,
                         Integer count, const T& value, BinaryPredicate binary_pred)
{
    for (ForwardIterator it = first; it != last; ++it) {
        ForwardIterator temp = it;
        for (int i = 1; ; ++i) {
            if (!binary_pred(*temp++, value)) break;
            if (i == count) return it;
        }
    }
    return last;
}

template <typename ForwardIterator1, typename ForwardIterator2>
ForwardIterator1
find_end(ForwardIterator1 first1, ForwardIterator1 last1,
         ForwardIterator2 first2, ForwardIterator2 last2)
{
    if (first2 == last2) return last1;
    ForwardIterator1 result = last1;
    for (ForwardIterator1 it = first1; it != last1; ++it) {
        ForwardIterator1 temp = it;
        for (ForwardIterator2 it2 = first2; ; ++it2) {
            if (last2 == it2) { result = it; break; }
            if (*temp++ != *it2) break;
        }
    }
    return result;
}

template <typename ForwardIterator1, typename ForwardIterator2, typename BinaryPredicate>
ForwardIterator1
find_end(ForwardIterator1 first1, ForwardIterator1 last1,
         ForwardIterator2 first2, ForwardIterator2 last2, BinaryPredicate binary_pred)
{
    if (first2 == last2) return last1;
    ForwardIterator1 result = last1;
    for (ForwardIterator1 it = first1; it != last1; ++it) {
        ForwardIterator1 temp = it;
        for (ForwardIterator2 it2 = first2; ; ++it2) {
            if (last2 == it2) { result = it; break; }
            if (!binary_pred(*temp++, *it2)) break;
        }
    }
    return result;
}

template <typename InputIterator, typename OutputIterator, typename UnaryFunction>
OutputIterator transform(InputIterator first, InputIterator last,
                         OutputIterator result, UnaryFunction op)
{
    for (; first != last; ++first, ++result) {
        *result = op(*first);
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2, typename OutputIterator,
          typename BinaryFunction>
OutputIterator transform(InputIterator1 first1, InputIterator1 last1,
                         InputIterator2 first2, OutputIterator result,
                         BinaryFunction binary_op)
{
    for (; first1 != last1; ++first1, ++first2, ++result) {
        *result = binary_op(*first1, *first2);
    }
    return result;
}


template <typename ForwardIterator, typename Predicate, typename T>
void
replace_if(ForwardIterator first, ForwardIterator last, Predicate pred,
                const T& new_value)
{
    for (ForwardIterator it = first; it != last; ++it) {
        if (pred(*it)) *it = new_value;
    }
}

template <typename InputIterator, typename OutputIterator, typename Predicate, typename T>
OutputIterator
replace_copy_if(InputIterator first, InputIterator last,
                               OutputIterator result, Predicate pred,
                               const T& new_value)
{
    for (InputIterator it = first; it != last; ++it, ++result) {
        *result = (pred(*it) ? new_value: *it);
    }
    return result;
}

template <typename ForwardIterator, typename Generator>
void
generate(ForwardIterator first, ForwardIterator last, Generator gen)
{
    for (ForwardIterator it = first; it != last; ++it) {
        *it = gen();
    }
}

template <typename OutputIterator, typename Size, typename Generator>
OutputIterator
generate_n(OutputIterator first, Size n, Generator gen)
{
    for (Size i = 0; i < n; ++i) {
        *first++ = gen();
    }
    return first;
}


template <typename ForwardIterator, typename Predicate>
ForwardIterator
remove_if(ForwardIterator first, ForwardIterator last,
        Predicate pred)
{
    ForwardIterator result = first;
    for (ForwardIterator it = first; it != last; ++it) {
        if (!pred(*it)) {
            *result = *it;
            ++result;
        }
    }
    return result;
}



template <typename InputIterator, typename OutputIterator, typename Predicate>
OutputIterator 
remove_copy_if(InputIterator first, InputIterator last,
                OutputIterator result, Predicate pred)
{
    for (InputIterator it = first; it != last; ++it) {
        if (!pred(*it)) {
            *result = *it;
            ++result;
        }
    }
    return result;

}

template <typename ForwardIterator>
ForwardIterator unique(ForwardIterator first, ForwardIterator last)
{
    if (first == last) return last;
    ForwardIterator result = first;
    ForwardIterator it = first;
    ++it;

    for (; it != last; ++it) {
        if (*it != *result) {
            ++result;
            *result = *it;
        }
    }
    ++result;
    return result;
}

template <typename ForwardIterator, typename BinaryPredicate>
ForwardIterator
unique(ForwardIterator first, ForwardIterator last, BinaryPredicate binary_pred)
{
    if (first == last) return last;
    ForwardIterator result = first;
    ForwardIterator it = first;
    ++it;

    for (; it != last; ++it) {
        if (!binary_pred(*it, *result)) {
            ++result;
            *result = *it;
        }
    }
    ++result;
    return result;
}

template <typename InputIterator, typename OutputIterator>
OutputIterator
unique_copy(InputIterator first, InputIterator last,
            OutputIterator result)
{
    if (first == last) return result; 

    InputIterator prev = first;
    *result = *prev;
    ++result;

    for (InputIterator it = first; ++it != last; ) {
        if (!(*it == *prev)) {
            *result = *it;
            ++result;
        }
        prev = it;
    }

    return result;
}

template <typename InputIterator, typename OutputIterator, typename BinaryPredicate>
OutputIterator 
unique_copy(InputIterator first, InputIterator last,
            OutputIterator result, BinaryPredicate binary_pred)
{
    if (first == last) return result; 

    InputIterator prev = first;
    *result = *prev;
    ++result;

    for (InputIterator it = first; ++it != last; ) {
        if (!binary_pred(*it, *prev)) {
            *result = *it;
            ++result;
        }
        prev = it;
    }

    return result;

}

template <typename RandomAccessIterator>
void
random_shuffle(RandomAccessIterator first, RandomAccessIterator last)
{
    std::srand(::time(0));
    typedef typename std::iterator_traits<RandomAccessIterator>::difference_type size;
    size count = last - first;
    for (RandomAccessIterator it = first; it != last; ++it) {
        std::swap(*it, it[std::rand() % count]);
    }
}

template <typename RandomAccessIterator, typename RandomNumberGenerator>
void
random_shuffle(RandomAccessIterator first, RandomAccessIterator last, RandomNumberGenerator& my_rand)
{
    std::srand(::time(0));
    typedef typename std::iterator_traits<RandomAccessIterator>::difference_type size;
    size count = last - first;
    for (RandomAccessIterator it = first; it != last; ++it) {
        std::swap(*it, it[my_rand() % count]);
    }
}

template <typename InputIterator, typename RandomAccessIterator> 
RandomAccessIterator
random_sample(InputIterator first, InputIterator last, RandomAccessIterator ofirst, RandomAccessIterator olast)
{
    typedef typename std::iterator_traits<InputIterator>::difference_type Distance;
    Distance n = 0;
    Distance N = 0;
    for (InputIterator it = first; it != last; ++it) {
        ++N;
    }
    Distance M = olast - ofirst;
    if (M > N) M = N;
    InputIterator it = first;
    for (Distance t = 0; t < N; ++t, ++it) {
        Distance remaining = N - t;
        Distance need = M - n;
        if ((std::rand() % remaining) < need) {
            ofirst[n++] = *it;
            if (n == M) {
                break;
            }
        }
    }
    return ofirst + n;
}

template <typename InputIterator, typename RandomAccessIterator, typename RandomNumberGenerator>
RandomAccessIterator
random_sample(InputIterator first, InputIterator last, RandomAccessIterator ofirst, RandomAccessIterator olast, RandomNumberGenerator& rand)
{
    typedef typename std::iterator_traits<InputIterator>::difference_type Distance;
    Distance n = 0;
    Distance N = 0;
    for (InputIterator it = first; it != last; ++it) {
        ++N;
    }
    Distance M = olast - ofirst;
    if (M > N) M = N;
    InputIterator it = first;
    for (Distance t = 0; t < N; ++t, ++it) {
        Distance remaining = N - t;
        Distance need = M - n;
        if (rand(remaining) < need) {
            ofirst[n++] = *it;
            if (n == M) {
                break;
            }
        }
    }
    return ofirst + n;
}

template <typename InputIterator1, typename InputIterator2>
bool
includes(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 == *first2) {
            ++first2;
        }
        ++first1;
    }
    return first2 == last2;
}

template <typename InputIterator1, typename InputIterator2, typename StrictWeakOrdering>
bool
includes(InputIterator1 first1, InputIterator1 last1,
              InputIterator2 first2, InputIterator2 last2,
              StrictWeakOrdering comp)
{
    while (first1 != last1 && first2 != last2) {
        if (comp(*first2, *first1)) {
            return false;
        }
        if (!comp(*first1, *first2)) { 
            ++first2;
        }
        ++first1;
    }
    return first2 == last2;
}


template <typename InputIterator1, typename InputIterator2, typename OutputIterator>
OutputIterator
set_union(InputIterator1 first1, InputIterator1 last1,
          InputIterator2 first2, InputIterator2 last2, OutputIterator result)
{
    while (first1 != last1 && first2 != last2) {
        while (first1 != last1 && first2 != last2 && *first1 <= *first2 ) {
            *result = *first1++;
            if (*result == *first2) {
                ++first2;
            }
            ++result;
        }
        while (first1 != last1 && first2 != last2 && *first2 <= *first1 ) {
            *result = *first2++;
            if (*result == *first1) {
                ++first1;
            }
            ++result;
        }
    }
    while (first1 != last1) {
        *result = *first1++;
    }
    while (first2 != last2) {
        *result = *first2++;
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2,
          typename OutputIterator, typename StrictWeakOrdering>
OutputIterator
set_union(InputIterator1 first1, InputIterator1 last1,
                         InputIterator2 first2, InputIterator2 last2,
                         OutputIterator result,
                         StrictWeakOrdering comp)
{
    while (first1 != last1 && first2 != last2) {
        if (comp(*first1, *first2)) {
            *result++ = *first1++;
            continue;
        }
        if (comp(*first2, *first1)) {
            *result++ = *first2++;
            continue;
        }
        *result++ = *first1++;
        ++first2;
    }
    while (first1 != last1)
        *result++ = *first1++;
    while (first2 != last2)
        *result++ = *first2++;
    return result;
}

template <typename InputIterator1, typename InputIterator2, typename OutputIterator>
OutputIterator
set_intersection(InputIterator1 first1, InputIterator1 last1,
                 InputIterator2 first2, InputIterator2 last2,
                 OutputIterator result)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2) {
            ++first1;
            continue;
        }
        if (*first2 < *first1) {
            ++first2;
            continue;
        }
        *result = *first1;
        ++result;
        ++first1;
        ++first2;
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2,
          typename OutputIterator, typename StrictWeakOrdering>
OutputIterator
set_intersection(InputIterator1 first1, InputIterator1 last1,
                                InputIterator2 first2, InputIterator2 last2,
                                OutputIterator result,
                                StrictWeakOrdering comp)
{
    while (first1 != last1 && first2 != last2) {
        if (comp(*first1, *first2)) {
            ++first1;
            continue;
        } 
        if (comp(*first2, *first1)) {
            ++first2;
            continue;
        }
        *result++ = *first1++;
        ++first2;
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2, typename OutputIterator>
OutputIterator
set_difference(InputIterator1 first1, InputIterator1 last1,
                              InputIterator2 first2, InputIterator2 last2,
                              OutputIterator result)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2) {
            *result = *first1;
            ++result;
            ++first1;
            continue;
        }
        if (*first2 < *first1) {
            ++first2;
            continue;
        }
        ++first1;
        ++first2;
    }
    while (first1 != last1) {
        *result = *first1;
        ++result;
        ++first1;
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2, typename OutputIterator>
OutputIterator
set_symmetric_difference(InputIterator1 first1, InputIterator1 last1,
                                        InputIterator2 first2, InputIterator2 last2,
                                        OutputIterator result)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2) {
            *result = *first1;
            ++result;
            ++first1;
            continue;
        }
        if (*first2 < *first1) {
            *result = *first2;
            ++result;
            ++first2;
            continue;
        }
        ++first1;
        ++first2;
    }
    while (first1 != last1) {
        *result = *first1;
        ++result;
        ++first1;
    }
    while (first2 != last2) {
        *result = *first2;
        ++result;
        ++first2;
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2,
          typename OutputIterator, typename StrictWeakOrdering>
OutputIterator
set_symmetric_difference(InputIterator1 first1, InputIterator1 last1,
                         InputIterator2 first2, InputIterator2 last2,
                         OutputIterator result,
                         StrictWeakOrdering comp)
{
    while (first1 != last1 && first2 != last2) {
        if (comp(*first1, *first2)) {
            *result++ = *first1++;
            continue;
        }
        if (comp(*first2, *first1)) {
            *result++ = *first2++;
            continue;
        }
        ++first1;
        ++first2;
    }
    while (first1 != last1)
        *result++ = *first1++;
    while (first2 != last2)
        *result++ = *first2++;
    return result;
}

template <typename RandomAccessIterator>
void
sort(RandomAccessIterator first, RandomAccessIterator last)
{
    if (first >= last) return;
    const RandomAccessIterator pivot = My::partition(first, last);
    My::sort(first, pivot);
    My::sort(pivot + 1, last);
}

template <typename RandomAccessIterator, typename StrictWeakOrdering>
void
sort(RandomAccessIterator first, RandomAccessIterator last, StrictWeakOrdering comp)
{
    if (first >= last) return;
    const RandomAccessIterator pivot = My::partition(first, last, comp);
    My::sort(first, pivot, comp);
    My::sort(pivot + 1, last, comp);
}

template <typename RandomAccessIterator>
void
stable_sort(RandomAccessIterator first, RandomAccessIterator last)
{
    const size_t n = std::distance(first, last);
    if (n <= 1) return;
    for (size_t step = 1; step < n; step *= 2) {
        RandomAccessIterator leftIt = first;
        size_t remaining = n;

        while (remaining > 0) {
            const size_t leftSize = std::min(step, remaining);
            RandomAccessIterator midIt = leftIt;
            std::advance(midIt, leftSize);

            const size_t rightSize = std::min(step, remaining - leftSize);
            RandomAccessIterator rightIt = midIt;
            std::advance(rightIt, rightSize);

            merge(leftIt, midIt, rightIt);

            leftIt = rightIt;
            remaining -= (leftSize + rightSize);
        }
    }
}

template <typename RandomAccessIterator, typename StrictWeakOrdering>
void
stable_sort(RandomAccessIterator first, RandomAccessIterator last, 
            StrictWeakOrdering comp)
{
    const size_t n = std::distance(first, last);
    if (n <= 1) return;
    for (size_t step = 1; step < n; step *= 2) {
        RandomAccessIterator leftIt = first;
        size_t remaining = n;

        while (remaining > 0) {
            const size_t leftSize = std::min(step, remaining);
            RandomAccessIterator midIt = leftIt;
            std::advance(midIt, leftSize);

            const size_t rightSize = std::min(step, remaining - leftSize);
            RandomAccessIterator rightIt = midIt;
            std::advance(rightIt, rightSize);

            My::merge(leftIt, midIt, rightIt, comp);

            leftIt = rightIt;
            remaining -= (leftSize + rightSize);
        }
    }
}


template <typename RandomAccessIterator>
void 
partial_sort(RandomAccessIterator first,
             RandomAccessIterator middle,
             RandomAccessIterator last)
{
    if (first == last || first == middle) return;
    std::nth_element(first, middle, last);
    My::sort(first, middle);
}

template <typename RandomAccessIterator, typename StrictWeakOrdering>
void
partial_sort(RandomAccessIterator first,
             RandomAccessIterator middle,
             RandomAccessIterator last, 
             StrictWeakOrdering comp)
{
    if (first == last || first == middle) return;
    std::nth_element(first, middle, last, comp);
    My::sort(first, middle, comp);
}

template <typename InputIterator, typename RandomAccessIterator>
RandomAccessIterator
partial_sort_copy(InputIterator first, InputIterator last,
                  RandomAccessIterator result_first,
                  RandomAccessIterator result_last)
{
    typedef typename std::iterator_traits<InputIterator>::value_type value_type;
    typedef typename std::vector<value_type> buffer_type;

    buffer_type temp(first, last);
    typename buffer_type::iterator middle = temp.begin() + 
        std::min(static_cast<typename buffer_type::difference_type>(result_last - result_first),
                 static_cast<typename buffer_type::difference_type>(temp.size()));

    if (temp.begin() == temp.end() || middle == temp.begin()) return result_first;

    std::partial_sort(temp.begin(), middle, temp.end());
    return std::copy(temp.begin(), middle, result_first);
}

template <typename InputIterator, typename RandomAccessIterator, typename Compare>
RandomAccessIterator
partial_sort_copy(InputIterator first, InputIterator last,
                  RandomAccessIterator result_first,
                  RandomAccessIterator result_last, Compare comp)
{
    typedef typename std::iterator_traits<InputIterator>::value_type value_type;
    typedef typename std::vector<value_type> buffer_type;

    buffer_type temp(first, last);
    typename buffer_type::iterator middle = temp.begin() + 
        std::min(static_cast<typename buffer_type::difference_type>(result_last - result_first),
                 static_cast<typename buffer_type::difference_type>(temp.size()));

    if (temp.begin() == temp.end() || middle == temp.begin())
        return result_first;

    std::partial_sort(temp.begin(), middle, temp.end(), comp);
    return std::copy(temp.begin(), middle, result_first);
}

template <typename ForwardIterator>
bool
is_sorted(ForwardIterator first, ForwardIterator last)
{
    if (first == last) return true;
    ForwardIterator next = first;
    ++next;
    while (next != last) {
        if (*next < *first) {
            return false;
        }
        ++first;
        ++next;
    }
    return true;
}

template <typename ForwardIterator, typename StrictWeakOrdering>
bool
is_sorted(ForwardIterator first, ForwardIterator last,
          StrictWeakOrdering comp)
{
    if (first == last) return true;
    ForwardIterator next = first;
    ++next;
    while (next != last) {
        if (comp(*next, *first)) return false;
        ++first;
        ++next;
    }
    return true;
}

template <typename RandomAccessIterator>
void
nth_element(RandomAccessIterator first, RandomAccessIterator nth,
            RandomAccessIterator last)
{
    My::nth_element(first, nth, last, std::less<typename std::iterator_traits<RandomAccessIterator>::value_type>());   
}

template <typename RandomAccessIterator, typename StrictWeakOrdering>
void
nth_element(RandomAccessIterator first, RandomAccessIterator nth,
            RandomAccessIterator last, StrictWeakOrdering comp)
{
    while (last - first > 1) {
        RandomAccessIterator pivot = first + std::rand() % (last - first);
        std::swap(*pivot, *(last - 1));
        RandomAccessIterator store = first;

        for (RandomAccessIterator it = first; it < last - 1; ++it) {
            if (comp(*it, *(last - 1))) {
                std::swap(*it, *store);
                ++store;
            }
        }
        std::swap(*(last - 1), *store);

        if (nth < store) {
            last = store;
        } else if (nth > store) {
            first = store + 1;
        } else {
            return;
        }
    }
}

template <typename ForwardIterator, typename LessThanComparable>
ForwardIterator 
lower_bound(ForwardIterator first, ForwardIterator last,
            const LessThanComparable& value)
{
    assert(My::is_sorted(first, last));
    for (ForwardIterator it1 = first;  it1 != last; ++it1) {
        if ((*it1 >= value)) return it1;
    }
    return last;
}

template <typename ForwardIterator, typename T, typename StrictWeakOrdering>
ForwardIterator
lower_bound(ForwardIterator first, ForwardIterator last,
            const T& value, StrictWeakOrdering comp)
{
    assert(My::is_sorted(first, last, comp));
    for (ForwardIterator it1 = first; it1 != last; ++it1) {
        if (!comp(*it1, value))  return it1;
    }
    return last;
}

template <typename ForwardIterator, typename LessThanComparable>
ForwardIterator
upper_bound(ForwardIterator first, ForwardIterator last,
            const LessThanComparable& value)
{
    assert(My::is_sorted(first, last));
    for (ForwardIterator it1 = first;  it1 != last; ++it1) {
        if ((*it1 > value)) return it1;
    }
    return last;
}

template <typename ForwardIterator, typename T, typename StrictWeakOrdering>
ForwardIterator
upper_bound(ForwardIterator first, ForwardIterator last,
            const T& value, StrictWeakOrdering comp)
{
    assert(My::is_sorted(first, last, comp));
    for (ForwardIterator it1 = first; it1 != last; ++it1) {
        if (comp(value, *it1))  return it1;
    }
    return last;
}

template <typename ForwardIterator, typename LessThanComparable>
std::pair<ForwardIterator, ForwardIterator>
equal_range(ForwardIterator first, ForwardIterator last,
            const LessThanComparable& value)
{
    return std::make_pair(My::lower_bound(first, last, value), My::upper_bound(first, last, value));
}

template <typename ForwardIterator, typename T, typename StrictWeakOrdering>
std::pair<ForwardIterator, ForwardIterator>
equal_range(ForwardIterator first, ForwardIterator last, const T& value,
            StrictWeakOrdering comp)
{
    return std::make_pair(My::lower_bound(first, last, value, comp),My::upper_bound(first, last, value, comp));
}

template <typename ForwardIterator, typename LessThanComparable>
bool
binary_search(ForwardIterator first, ForwardIterator last,
              const LessThanComparable& value)
{
    ForwardIterator newFirst = first;
    ForwardIterator newLast = last;
    while (newFirst != newLast) {
        ForwardIterator middle = newFirst;
        std::advance(middle, std::distance(newFirst, newLast) / 2);
        if (*middle < value) {
            newFirst = ++middle;
        } else if (value < *middle) {
            newLast = middle;
        } else {
            return true;
        }
    }
    return false;
}

template <typename ForwardIterator, typename T, typename StrictWeakOrdering>
bool
binary_search(ForwardIterator first, ForwardIterator last, const T& value,
              StrictWeakOrdering comp)
{
    ForwardIterator newFirst = first;
    ForwardIterator newLast = last;
    while (newFirst != newLast) {
        ForwardIterator middle = newFirst;
        std::advance(middle, std::distance(newFirst, newLast) / 2);
        if (comp(*middle, value)) {
            newFirst = ++middle;
        } else if (comp(value, *middle)) {
            newLast = middle;
        } else {
            return true;
        }
    }
    return false;
}

template <typename T>
const T&
min(const T& a, const T& b)
{
    return (a > b) ? b : a;
}

template <typename T, typename BinaryPredicate>
const T&
min(const T& a, const T& b, BinaryPredicate comp)
{
    return comp(b, a) ? b : a;
}

template <typename T>
const T&
max(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

template <typename T, typename BinaryPredicate>
const T&
max(const T& a, const T& b, BinaryPredicate comp)
{
    return comp(a, b) ? b : a;
}

template <typename ForwardIterator>
ForwardIterator
min_element(ForwardIterator first, ForwardIterator last)
{
    if (first == last) {
        return last;
    }
    ForwardIterator smallest = first;
    ++first;
    for (; first != last; ++first) {
        if (*first < *smallest) {
            smallest = first;
        }
    }
    return smallest;
}

template <typename ForwardIterator, typename BinaryPredicate>
ForwardIterator
min_element(ForwardIterator first, ForwardIterator last, BinaryPredicate comp)
{
    if (first == last) {
        return last;
    }
    ForwardIterator smallest = first;
    ++first;
    for (; first != last; ++first) {
        if (comp(*first, *smallest)) {
            smallest = first;
        }
    }
    return smallest;
}

template <typename ForwardIterator>
ForwardIterator
max_element(ForwardIterator first, ForwardIterator last)
{
    if (first == last) {
        return last;
    }
    ForwardIterator largest = first;
    ++first;
    for (; first != last; ++first) {
        if (*largest < *first) {
            largest = first;
        }
    }
    return largest;
}

template <typename ForwardIterator, typename BinaryPredicate>
ForwardIterator
max_element(ForwardIterator first, ForwardIterator last, BinaryPredicate comp)
{
    if (first == last) {
        return last;
    }
    ForwardIterator largest = first;
    ++first;
    for (; first != last; ++first) {
        if (comp(*largest, *first)) {
            largest = first;
        }
    }
    return largest;
}

template <typename InputIterator1, typename InputIterator2>
bool
lexicograhic_compaer(InputIterator1 first1, InputIterator1 last1,
                     InputIterator2 first2, InputIterator2 last2)
{
    for (; (first1 != last1) && (first2 != last2); ++first1, ++first2) {
        if (*first1 < *first2) return true;
        if (*first2 < *first1) return false;
    }
    return (first1 == last1) && (first2 != last2);
}

template <typename InputIterator1, typename InputIterator2, typename BinaryPredicate>
bool
lexicographical_compare(InputIterator1 first1, InputIterator1 last1,
                        InputIterator2 first2, InputIterator2 last2,
                        BinaryPredicate comp)
{
    for (; (first1 != last1) && (first2 != last2); ++first1, ++first2) {
        if (comp(*first1, *first2)) return true;
        if (comp(*first2, *first1)) return false;
    }
    return (first1 == last1) && (first2 != last2);
}

template <typename InputIterator, typename T>
T 
accumulate(InputIterator first, InputIterator last, T init)
{
    for ( ; first != last; ++first) {
        init += *first;
    }
    return init;        
}

template <typename InputIterator, typename T, typename BinaryFunction>
T
accumulate(InputIterator first, InputIterator last,
           T init, BinaryFunction binary_op)
{
    for (; first != last; ++first) {
        init = binary_op(init, *first);
    }
    return init;
}

template <typename InputIterator1, typename InputIterator2, typename OutputIterator>
OutputIterator
merge(InputIterator1 first1, InputIterator1 last1,
      InputIterator2 first2, InputIterator2 last2,
      OutputIterator result)
{
      while (first1 != last1 && first2 != last2) {
        if (*first2 < *first1) {
            *result = *first2;
            ++first2;
            ++result;
            continue;
        }
        *result = *first1;
        ++first1;
        ++result;
    }
    while (first1 != last1) {
        *result = *first1;
        ++first1;
        ++result;
    }
    while (first2 != last2) {
        *result = *first2;
        ++first2;
        ++result;
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2,
          typename OutputIterator, typename StrictWeakOrdering>
OutputIterator
merge(InputIterator1 first1, InputIterator1 last1,
      InputIterator2 first2, InputIterator2 last2,
      OutputIterator result, StrictWeakOrdering comp)
{
     while (first1 != last1 && first2 != last2) {
        if (comp(*first2, *first1)) {
            *result = *first2;
            ++first2;
            ++result;
            continue;
        }
        *result = *first1;
        ++first1;
        ++result;
    }
    while (first1 != last1) {
        *result = *first1;
        ++first1;
        ++result;
    }
    while (first2 != last2) {
        *result = *first2;
        ++first2;
        ++result;
    }
    return result;
}

template <typename BidirectionalIterator>
inline void
inplace_merge(BidirectionalIterator first,
              BidirectionalIterator middle,
              BidirectionalIterator last)
{
    std::vector<typename std::iterator_traits<BidirectionalIterator>::value_type> temp;
    BidirectionalIterator it1 = first;
    BidirectionalIterator it2 = middle;
    while (it1 != middle && it2 != last) {
        if (*it2 < *it1) {
            temp.push_back(*it2);
            ++it2;
            continue;
        }
        temp.push_back(*it1);
        ++it1;
    }
    temp.insert(temp.end(), it1, middle);
    temp.insert(temp.end(), it2, last);
    std::move(temp.begin(), temp.end(), first);
}

template <typename BidirectionalIterator, typename StrictWeakOrdering>
inline void
inplace_merge(BidirectionalIterator first, BidirectionalIterator middle,
              BidirectionalIterator last, StrictWeakOrdering comp)
{
    std::vector<typename std::iterator_traits<BidirectionalIterator>::value_type> temp;
    BidirectionalIterator it1 = first;
    BidirectionalIterator it2 = middle;
    while (it1 != middle && it2 != last) {
        if (comp(*it2, *it1)) {
            temp.push_back(*it2);
            ++it2;
            continue;
        }
        temp.push_back(*it1);
        ++it1;
    }
    temp.insert(temp.end(), it1, middle);
    temp.insert(temp.end(), it2, last);
    std::move(temp.begin(), temp.end(), first);
}

template <typename T, typename Integer>
T
power(T x, Integer n)
{
    T result = 1;
    while (n > 0) {
        if (1 == n % 2) {
            result = result * x;
        }
        x = x * x;
        n /= 2;
    }
    return result; 
}

template <typename T, typename Integer, typename MonoidOperation>
T
power(T x, Integer n, MonoidOperation op)
{
    T result = T();
    bool first = true;

    while (n > 0) {
        if (1 == n % 2) {
            result = first ? x : op(result, x), first = false;
        }
        x = op(x, x);
        n /= 2;
    }
    return result;
}

template <typename InputIterator, typename OutputIterator>
OutputIterator
adjacent_difference(InputIterator first, InputIterator last,
                    OutputIterator result)
{
    if (first == last) return result;

    typedef typename std::iterator_traits<InputIterator>::value_type T;
    T prev = *first;
    *result = prev;
    ++first;
    ++result;

    for (; first != last; ++first, ++result) {
        T diff = *first - prev;
        *result = diff;
        prev = *first;
    }
    return result;
}

template <typename InputIterator, typename OutputIterator, typename BinaryFunction>
OutputIterator
adjacent_difference(InputIterator first, InputIterator last,
                    OutputIterator result, BinaryFunction binary_op)
{
    if (first == last) return result;

    typedef typename std::iterator_traits<InputIterator>::value_type T;
    T prev = *first;
    *result = prev;
    ++first;
    ++result;

    for (; first != last; ++first, ++result) {
        T value = binary_op(*first, prev);
        *result = value;
        prev = *first;
    }
    return result;
}

template <typename InputIterator, typename OutputIterator>
OutputIterator
partial_sum(InputIterator first, InputIterator last,
            OutputIterator result)
{
    if (first == last) return result;

    typedef typename std::iterator_traits<InputIterator>::value_type T;
    T sum = *first;
    *result = sum;
    ++first;
    ++result;

    for (; first != last; ++first, ++result) {
        sum = sum + *first;
        *result = sum; 
    }
    return result;
}

template <typename InputIterator, typename OutputIterator, typename BinaryOperation>
OutputIterator
partial_sum(InputIterator first, InputIterator last,
            OutputIterator result, BinaryOperation binary_op)
{
    if (first == last) return result;

    typedef typename std::iterator_traits<InputIterator>::value_type T;
    T sum = *first;
    *result = sum;
    ++first;
    ++result;

    for (; first != last; ++first, ++result) {
        sum = binary_op(sum, *first);
        *result = sum; 
    }
    return result;
}

template <typename InputIterator1, typename InputIterator2, typename T>
T
inner_product(InputIterator1 first1, InputIterator1 last1,
              InputIterator2 first2, T init)
{
    for (; first1 != last1; ++first1, ++first2) {
        init = init + (*first1) * (*first2);
    }
    return init;
}


template <typename InputIterator1, typename InputIterator2, typename T,
          typename BinaryFunction1, typename BinaryFunction2>
T
inner_product(InputIterator1 first1, InputIterator1 last1,
              InputIterator2 first2, T init,
              BinaryFunction1 binary_op1, BinaryFunction2 binary_op2)
{
    for (; first1 != last1; ++first1, ++first2) {
        init = binary_op1(init, binary_op2(*first1, *first2)); 
    }
    return init;
}

template <typename BidirectionalIterator>
bool
next_permutation(BidirectionalIterator first, BidirectionalIterator last)
{
    if (first == last) return false;
    BidirectionalIterator i = last;
    --i;
    if (first == i) return false;

    while (true) {
        BidirectionalIterator i1 = i;
        --i;
        if (*i < *i1) {
            BidirectionalIterator j = last;
            while (!(*i < *--j)) {}
            std::swap(*i, *j);
            std::reverse(i1, last);
            return true;
        }
        if (i == first) {
            std::reverse(first, last);
            return false;
        }
    }
}

template <typename BidirectionalIterator, typename Compare>
bool
next_permutation(BidirectionalIterator first, BidirectionalIterator last, Compare comp)
{
    if (first == last) return false;
    BidirectionalIterator i = last;
    --i;
    if (first == i) return false;

    while (true) {
        BidirectionalIterator i1 = i;
        --i;
        if (comp(*i, *i1)) {
            BidirectionalIterator j = last;
            while (!comp(*i, *--j)) {}
            std::swap(*i, *j);
            std::reverse(i1, last);
            return true;
        }
        if (i == first) {
            std::reverse(first, last);
            return false;
        }
    }
}

template <typename BidirectionalIterator>
bool
prev_permutation(BidirectionalIterator first, BidirectionalIterator last)
{
    if (first == last) return false;
    BidirectionalIterator i = last;
    --i;
    if (first == i) return false;

    while (true) {
        BidirectionalIterator i1 = i;
        --i;
        if (*i > *i1) {
            BidirectionalIterator j = last;
            while (!(*i > *--j)) {}
            std::swap(*i, *j);
            std::reverse(i1, last);
            return true;
        }
        if (i == first) {
            std::reverse(first, last);
            return false;
        }
    }
}

template <typename BidirectionalIterator, typename Compare>
bool
prev_permutation(BidirectionalIterator first, BidirectionalIterator last, Compare comp)
{
    if (first == last) return false;
    BidirectionalIterator i = last;
    --i;
    if (first == i) return false;

    while (true) {
        BidirectionalIterator i1 = i;
        --i;
        if (comp(*i1, *i)) {
            BidirectionalIterator j = last;
            while (!comp(*--j, *i)) {}
            std::swap(*i, *j);
            std::reverse(i1, last);
            return true;
        }
        if (i == first) {
            std::reverse(first, last);
            return false;
        }
    }
}

}////end

