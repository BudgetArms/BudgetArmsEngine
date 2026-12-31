#pragma once

#include <meta>


// namespace bae::Reflection::Info
namespace bae::Reflection
{
    template<typename Class>
    consteval bool HasArrayMember();

    consteval std::meta::info ToStaticType(std::meta::info type);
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

consteval std::meta::info bae::Reflection::ToStaticType(std::meta::info typeInfo)
{
    std::meta::info plainInfo = std::meta::dealias(typeInfo);
    if(std::meta::has_template_arguments(plainInfo))
    {
        const auto templateInfo          = std::meta::template_of(plainInfo);
        const auto templateArgumentsInfo = std::meta::template_arguments_of(plainInfo);

        // std::vector to const std::span
        if(templateInfo == ^^std::vector)
        {
            return std::meta::substitute(^^std::span, { std::meta::add_const(templateArgumentsInfo[0]) });
        }

        // std::string to std::string_view
        if(templateInfo == ^^std::basic_string)
        {
            return std::meta::substitute(^^std::basic_string_view, { templateArgumentsInfo[0] });
        }
    }

    // already static
    return typeInfo;
}
