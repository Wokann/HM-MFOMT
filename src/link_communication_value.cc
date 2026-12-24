#include "link_communication_value.hh"

void LinkCommunicationValue::Set(u8 prefix_low, u16 payload)
{
    prefix.word = prefix_low;
    value[0] = payload;
    value[1] = payload >> 8;
}

void LinkCommunicationValue::Set(u8 prefix_low, u8 prefix_high, u8 const * bytes)
{
    prefix.bytes[0] = prefix_low;
    prefix.bytes[1] = prefix_high;
    value[0] = bytes[0];
    value[1] = bytes[1];
}

u8 LinkCommunicationValue::GetPrefixLowByte() const
{
    return prefix.bytes[0];
}

u16 LinkCommunicationValue::GetValue() const
{
    return value[0] | (value[1] << 8);
}

u8 LinkCommunicationValue::GetPrefixHighByte() const
{
    return prefix.bytes[1];
}

void LinkCommunicationValue::CopyValue(u8 * destination) const
{
    destination[0] = value[0];
    destination[1] = value[1];
}

u16 LinkCommunicationValue::GetPrefix() const
{
    return prefix.bytes[0] | (prefix.bytes[1] << 8);
}

bool LinkCommunicationValue::HasValue(u8 const * bytes) const
{
    bool result = false;
    if (bytes[0] == value[0] && bytes[1] == value[1])
        result = true;
    return result;
}
