#ifndef FIXED_STR_HH
#define FIXED_STR_HH

#include "prelude.h"

#include "utility/algorithm.hh"

#include <string.h>

template <size_t MaxLen>
struct FixedStr
{
    enum { MAX_LENGTH = MaxLen };
    FixedStr() { m_data[0] = '\0'; }

    FixedStr(FixedStr const & other) { operator=(other); }

    // A smaller bounded source already fits; larger sources retain truncation.
    template <size_t OtherMaxLen>
    FixedStr(FixedStr<OtherMaxLen> const & other)
    {
        if (OtherMaxLen <= MaxLen)
            strcpy(m_data, static_cast<char const *>(other));
        else
            operator=(static_cast<char const *>(other));
    }


    FixedStr(char const * cstr) { operator=(cstr); }

    FixedStr & operator=(FixedStr const & other)
    {
        strcpy(m_data, other.m_data);
        return *this;
    }

    FixedStr & operator=(char const * cstr)
    {
        u32 len = Min<u32>(strlen(cstr), MaxLen);
        memcpy(m_data, cstr, len);
        (*this)[len] = '\0';
        return *this;
    }

    void Clear() { m_data[0] = '\0'; }

    bool IsEmpty() const { return m_data[0] == '\0'; }

    FixedStr & operator+=(char const * cstr)
    {
        u32 used = strlen(m_data);
        char * destination = m_data + used;
        u32 remaining = MaxLen - used;
        if (remaining != 0) {
            u32 length = Min<u32>(strlen(cstr), remaining);
            memcpy(destination, cstr, length);
            destination[length] = '\0';
        }
        return *this;
    }

    void AppendByte(char value)
    {
        if (value != '\0') {
            u32 used = strlen(m_data);
            u32 next = used + 1;
            if (next <= MaxLen) {
                m_data[used] = value;
                m_data[next] = '\0';
            }
        }
    }

    char & operator[](unsigned int idx) { return m_data[idx]; }

    operator char const *() const { return m_data; }

private:
    /* +00 */ char m_data[MaxLen + 1];
};

#endif // FIXED_STR_HH
