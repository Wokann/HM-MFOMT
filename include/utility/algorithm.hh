#ifndef UTILITY_ALGORITHM_HH
#define UTILITY_ALGORITHM_HH

template <class T>
inline T Min(T left, T right)
{
    return right < left ? right : left;
}

template <class T>
inline T const & Max(T const & left, T const & right)
{
    return left < right ? right : left;
}

template <class Iterator, class T>
inline void FillRange(Iterator first, Iterator last, T const & value)
{
    for (; first != last; ++first)
        *first = value;
}

template <class Iterator, class Size, class T>
inline Iterator FillN(Iterator first, Size count, T const & value)
{
    for (; count > 0; --count, ++first)
        *first = value;
    return first;
}

#endif // UTILITY_ALGORITHM_HH
