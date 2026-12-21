#ifndef CONTAINER_ALGORITHMS_HH
#define CONTAINER_ALGORITHMS_HH

// Adapted from STLport 4.5.3: _algobase.h and _construct.h.
// Copyright (c) 1994 Hewlett-Packard Company
// Copyright (c) 1996,1997 Silicon Graphics Computer Systems, Inc.
// Copyright (c) 1997 Moscow Center for SPARC Technology
// Copyright (c) 1999 Boris Fomitchev
// This material is provided "as is", with absolutely no warranty expressed
// or implied. Any use is at your own risk.
// Permission to use or copy this software for any purpose is hereby granted
// without fee, provided the above notices are retained on all copies.
// Permission to modify the code and to distribute modified code is granted,
// provided the above notices are retained, and a notice that the code was
// modified is included with the above copyright notice.
// Modified: retain pointer-range copy/destruction and reference-based
// maximum selection, plus the three-argument pointer find from the bundled
// stl_algo.h, without replacing the other library headers.

#include "prelude.h"
#include <type_traits.h>
#include <string.h>
#include <placement_new.h>

// STLport's pair has an explicit same-type copy constructor. Keep the
// pointer-copy result independent of the bundled SGI container library.
template<class Input, class Output>
struct PointerCopyResult {
    Input first;
    Output second;

    PointerCopyResult(Input const & input, Output const & output)
        : first(input), second(output) {}
    PointerCopyResult(PointerCopyResult const & other)
        : first(other.first), second(other.second) {}
};

template<class Input, class Output>
inline Output copy_ptrs_inl(Input first, Input last, Output result,
    __false_type const &)
{
    for (ptrdiff_t count = last - first; count > 0; --count) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

template<class Input, class Output>
inline Output copy_ptrs_inl(Input first, Input last, Output result,
    __true_type const &)
{
    if (last != first) {
        size_t bytes = reinterpret_cast<char const *>(last) - reinterpret_cast<char const *>(first);
        return static_cast<Output>(memmove(result, first, bytes)) + bytes / sizeof(*result);
    }
    return result;
}

template<class Value, class Size>
inline PointerCopyResult<Value const *, Value *> copy_n_ptrs(Value const * first, Size count, Value * result)
{
    Value const * last = first + count;
    typedef typename __type_traits<Value>::has_trivial_assignment_operator Trait;
    return PointerCopyResult<Value const *, Value *>(last, copy_ptrs_inl(first, last, result, Trait()));
}

template<class T>
inline void destroy_range_inl(T * first, T * last,
    __false_type const &)
{
    for (; first != last; ++first)
        first->~T();
}

template<class Iterator>
inline void destroy_range_inl(Iterator, Iterator, __true_type const &)
{
}

// SGI stl_construct.h passes the trait by value and projects the element
// type before dispatch. Keep this allocator-free pointer-range interface
// separate from the STLport const-reference overload above.
template<class T>
inline void destroy_ptrs_aux(T * first, T * last, __false_type)
{
    for (; first != last; ++first)
        first->~T();
}

template<class Iterator>
inline void destroy_ptrs_aux(Iterator, Iterator, __true_type) {}

template<class Value>
inline void destroy_ptrs(Value * first, Value * last)
{
    typedef typename __type_traits<Value>::has_trivial_destructor Trait;
    destroy_ptrs_aux(first, last, Trait());
}

// The native pointer-range find entry has no iterator-category argument.
// Keep the four-element search and remainder order from the bundled STL.
template<class Iterator, class Value>
Iterator find_ptrs(Iterator begin, Iterator last, Value const & value)
{
    Iterator cursor = begin;
    ptrdiff_t groups = (last - cursor) >> 2;
    for (; groups > 0; --groups) {
        if (*cursor == value) return cursor;
        ++cursor;
        if (*cursor == value) return cursor;
        ++cursor;
        if (*cursor == value) return cursor;
        ++cursor;
        if (*cursor == value) return cursor;
        ++cursor;
    }
    switch (last - cursor) {
    case 3:
        if (*cursor == value) return cursor;
        ++cursor;
    case 2:
        if (*cursor == value) return cursor;
        ++cursor;
    case 1:
        if (*cursor == value) return cursor;
        ++cursor;
    case 0:
    default:
        return last;
    }
}

template<class T>
inline T * uninitialized_copy_ptrs(T const * first, T const * last, T * result)
{
    T * current = result;
    for (; first != last; ++first, ++current)
        new (current) T(*first);
    return current;
}

template<class T, class Size, class Value>
inline T * uninitialized_fill_n_ptrs(T * first, Size count, Value const & value)
{
    T * current = first;
    for (; count > 0; --count, ++current)
        new (current) T(value);
    return current;
}

// Publish the constructed range and capacity after replacing a container's storage.
template<class Container, class T>
inline void SetArrayStorage(Container & container, T * first, T * last, T * capacity_end)
{
    container.first = first;
    container.last = last;
    container.allocation.end = capacity_end;
}

// Advance only when the collection holds the sole reference. A full pass
// without a match returns the original entry and leaves the cursor in place.
template<class Entry, u32 (*ReferenceCount)(void *, u32), class Group>
inline Entry & SelectObjCollectionEntry(Group & group)
{
    Entry * end = group.last;
    Entry * current = group.cursor;
    if (current != end) {
        Entry * first = current;
        do {
            Entry * candidate = current;
            ++current;
            if (current == end)
                current = group.first;
            if (ReferenceCount(candidate, candidate->handle) == 1) {
                group.cursor = current;
                return *candidate;
            }
        } while (current != first);
    }
    return *current;
}

#endif // CONTAINER_ALGORITHMS_HH
