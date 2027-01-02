#pragma once

#include <algorithm>
#include <meta>
#include <ranges>


// namespace bae::Reflection::Info
namespace bae::Reflection
{
    template<typename Class, bool IncludeBases>
    consteval bool HasArrayMember();

    consteval std::vector<std::meta::info> GetDataMembers(std::meta::info type, bool includesBases);

    consteval bool HasDuplicateIdentifier(const std::vector<std::meta::info>& members);
    consteval std::optional<std::string_view> FindDuplicateIdentifier(const std::vector<std::meta::info>& members);

    consteval std::meta::info ToStaticType(std::meta::info type);

    template<std::meta::info MemberVariableInfo>
    concept IsDataMember = std::meta::is_nonstatic_data_member(MemberVariableInfo);
}


template<typename Class, bool IncludeBases>
consteval bool bae::Reflection::HasArrayMember()
{
    static constexpr auto members = std::define_static_array(GetDataMembers(^^Class, IncludeBases));
    for(const auto member : members)
    {
        if(std::meta::is_array_type(std::meta::type_of(member)))
        {
            return true;
        }
    }
    return false;
}


consteval std::vector<std::meta::info> bae::Reflection::GetDataMembers(const std::meta::info type,
                                                                       const bool includesBases)
{
    constexpr auto ctx = std::meta::access_context::unchecked();
    if(!includesBases)
    {
        return std::meta::nonstatic_data_members_of(type, ctx);
    }

    std::vector<std::meta::info> result{};

    for(const std::meta::info base : std::meta::bases_of(type, ctx))
    {
        for(std::meta::info member : GetDataMembers(std::meta::type_of(base), includesBases))
        {
            if(!std::ranges::contains(result, member))
            {
                result.push_back(member);
            }
        }
    }

    // attach own members
    result.append_range(std::meta::nonstatic_data_members_of(type, ctx));
    return result;
}


consteval bool bae::Reflection::HasDuplicateIdentifier(const std::vector<std::meta::info>& members)
{
    std::optional<std::string_view> duplicateIdentifierOpt = FindDuplicateIdentifier(members);
    return duplicateIdentifierOpt.has_value();
}

consteval std::optional<std::string_view> bae::Reflection::FindDuplicateIdentifier(
    const std::vector<std::meta::info>& members)
{
    auto names = members
            | std::views::transform([](const std::meta::info member)
            {
                return std::meta::identifier_of(member);
            })
            | std::ranges::to<std::vector>();

    std::ranges::sort(names);
    const auto duplicate = std::ranges::adjacent_find(names);

    if(duplicate != names.end())
    {
        return *duplicate;
    }

    return std::nullopt;
}


consteval std::meta::info bae::Reflection::ToStaticType(const std::meta::info typeInfo)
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
