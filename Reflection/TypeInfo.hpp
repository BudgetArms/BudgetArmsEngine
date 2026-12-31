#pragma once

#include <meta>


// namespace bae::Reflection::Info
namespace bae::Reflection
{
    template<typename Class>
    consteval bool HasArrayMember();
}


template<typename Class>
consteval bool bae::Reflection::HasArrayMember()
{
    static constexpr auto members = std::define_static_array(
        std::meta::nonstatic_data_members_of(^^Class, std::meta::access_context::unchecked()));
    for(const auto member : members)
    {
        if(std::meta::is_array_type(std::meta::type_of(member)))
        {
            return true;
        }
    }
    return false;
}
