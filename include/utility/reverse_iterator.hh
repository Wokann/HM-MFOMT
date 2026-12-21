/*
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Copyright (c) 1996-1998
 * Silicon Graphics Computer Systems, Inc.
 *
 * Copyright (c) 1997
 * Moscow Center for SPARC Technology
 *
 * Copyright (c) 1999
 * Boris Fomitchev
 *
 * This material is provided "as is", with absolutely no warranty expressed
 * or implied. Any use is at your own risk.
 *
 * Permission to use or copy this software for any purpose is hereby granted
 * without fee, provided the above notices are retained on all copies.
 * Permission to modify the code and to distribute modified code is granted,
 * provided the above notices are retained, and a notice that the code was
 * modified is included with the above copyright notice.
 *
 */

// Adapted from STLport _iterator.h: retain its standard iterator base.
// Kept separate from the bundled SGI adaptor, which has a different ABI.
#ifndef UTILITY_REVERSE_ITERATOR_HH
#define UTILITY_REVERSE_ITERATOR_HH

#include <iterator>

template<class Iterator>
class ReverseIterator : public std::iterator<
    typename std::iterator_traits<Iterator>::iterator_category,
    typename std::iterator_traits<Iterator>::value_type,
    typename std::iterator_traits<Iterator>::difference_type,
    typename std::iterator_traits<Iterator>::pointer,
    typename std::iterator_traits<Iterator>::reference> {
public:
    typedef typename std::iterator_traits<Iterator>::iterator_category iterator_category;
    typedef typename std::iterator_traits<Iterator>::value_type value_type;
    typedef typename std::iterator_traits<Iterator>::difference_type difference_type;
    typedef typename std::iterator_traits<Iterator>::pointer pointer;
    typedef typename std::iterator_traits<Iterator>::reference reference;
    typedef Iterator iterator_type;

    ReverseIterator() {}
    explicit ReverseIterator(Iterator value) : current(value) {}
    ReverseIterator(ReverseIterator const & other) : current(other.current) {}
    ReverseIterator & operator=(ReverseIterator const & other)
    { current = other.base(); return *this; }
    Iterator base() const { return current; }
    reference operator*() const { Iterator value = current; return *--value; }
    pointer operator->() const { return &operator*(); }
    ReverseIterator & operator++() { --current; return *this; }
    ReverseIterator operator++(int)
    { ReverseIterator value = *this; --current; return value; }
    ReverseIterator & operator--() { ++current; return *this; }
    ReverseIterator operator--(int)
    { ReverseIterator value = *this; ++current; return value; }
    ReverseIterator operator+(difference_type amount) const
    { return ReverseIterator(current - amount); }
    ReverseIterator & operator+=(difference_type amount)
    { current -= amount; return *this; }
    ReverseIterator operator-(difference_type amount) const
    { return ReverseIterator(current + amount); }
    ReverseIterator & operator-=(difference_type amount)
    { current += amount; return *this; }
    reference operator[](difference_type amount) const { return *(*this + amount); }
protected:
    Iterator current;
};

template<class Iterator>
inline bool operator==(ReverseIterator<Iterator> const & first, ReverseIterator<Iterator> const & last)
{ return first.base() == last.base(); }

template<class Iterator>
inline bool operator!=(ReverseIterator<Iterator> const & first, ReverseIterator<Iterator> const & last)
{ return !(first == last); }

template<class Iterator>
inline bool operator<(ReverseIterator<Iterator> const & first, ReverseIterator<Iterator> const & last)
{ return last.base() < first.base(); }

template<class Iterator>
inline bool operator>(ReverseIterator<Iterator> const & first, ReverseIterator<Iterator> const & last)
{ return last < first; }

template<class Iterator>
inline bool operator<=(ReverseIterator<Iterator> const & first, ReverseIterator<Iterator> const & last)
{ return !(last < first); }

template<class Iterator>
inline bool operator>=(ReverseIterator<Iterator> const & first, ReverseIterator<Iterator> const & last)
{ return !(first < last); }

template<class Iterator>
inline typename ReverseIterator<Iterator>::difference_type
operator-(ReverseIterator<Iterator> const & first, ReverseIterator<Iterator> const & last)
{ return last.base() - first.base(); }

template<class Iterator>
inline ReverseIterator<Iterator> operator+(typename ReverseIterator<Iterator>::difference_type amount,
    ReverseIterator<Iterator> const & iterator)
{ return iterator + amount; }

#endif // UTILITY_REVERSE_ITERATOR_HH
