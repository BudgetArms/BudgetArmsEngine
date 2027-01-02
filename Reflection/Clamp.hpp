#pragma once

#include <algorithm>
#include <meta>
#include <ranges>
#include <string_view>

#include "TypeInfo.hpp"


namespace bae::Reflection
{
    template<typename T>
    concept Comparable = requires(T a, T b)
    {
        { a > b } -> std::convertible_to<bool>;
        { a < b } -> std::convertible_to<bool>;
    };

    template<Comparable T>
    struct Clamp
    {
        consteval Clamp(T min, T max) :
            Min{ min },
            Max{ max }
        {
            if(min > max)
            {
                const std::string errorMessage = "Clamp Min should not be bigger than Max";
                throw std::logic_error(errorMessage);
            }
        }

        const T Min;
        const T Max;
    };

    template<std::meta::info Reflection>
    using ReflectedType = [:std::meta::type_of(Reflection):];

    template<std::meta::info Reflection>
        requires IsDataMember<Reflection>
    consteval auto ParseClamp();

    consteval std::vector<std::meta::info> GetClampAnnotations(std::meta::info member);
}


template<std::meta::info Reflection>
    requires bae::Reflection::IsDataMember<Reflection>
consteval auto bae::Reflection::ParseClamp()
{
    static constexpr auto clampAnnotations = std::define_static_array(GetClampAnnotations(Reflection));

    // Has no Clamp
    if constexpr(clampAnnotations.empty())
    {
        return std::nullopt;
    }
    // Has more than two Clamps
    else if constexpr(clampAnnotations.size() > 1)
    {
        std::string errorMessage = "Variable (";
        errorMessage             += std::meta::identifier_of(std::meta::parent_of(Reflection));
        errorMessage             += "::";
        errorMessage             += std::meta::identifier_of(Reflection);
        errorMessage             += ") cannot have more than one Clamp specifier";
        throw std::logic_error(errorMessage);
    }
    else
    {
        constexpr std::meta::info reflectionTypeInfo = std::meta::type_of(Reflection);
        constexpr std::meta::info clampTypeInfo      = std::meta::type_of(clampAnnotations[0]);
        constexpr std::meta::info clampValueTypeInfo = std::meta::template_arguments_of(clampTypeInfo)[0];

        if constexpr(reflectionTypeInfo != clampValueTypeInfo)
        {
            std::string errorMessage = "Variable (";
            errorMessage             += std::meta::identifier_of(std::meta::parent_of(Reflection));
            errorMessage             += "::";
            errorMessage             += std::meta::identifier_of(Reflection);
            errorMessage             += ") Clamp Type (";
            errorMessage             += std::meta::display_string_of(reflectionTypeInfo);
            errorMessage             += ") and Variable Type (";
            errorMessage             += std::meta::display_string_of(clampValueTypeInfo);
            errorMessage             += ") must be the same";
            throw std::logic_error(errorMessage);
        }

        auto clamp = std::meta::extract<Clamp<ReflectedType<Reflection>>>(clampAnnotations[0]);
        return std::optional<bae::Reflection::Clamp<ReflectedType<Reflection>>>{ clamp };
    }
}


consteval std::vector<std::meta::info> bae::Reflection::GetClampAnnotations(const std::meta::info member)
{
    std::vector<std::meta::info> result{};

    auto annotations = std::define_static_array(std::meta::annotations_of(member));
    for(auto annotation : annotations)
    {
        const std::meta::info annotationType = std::meta::type_of(annotation);

        // if annotation has clamp annotation
        if(std::meta::has_template_arguments(annotationType) &&
            std::meta::template_of(annotationType) == ^^Clamp)
        {
            result.push_back(annotation);
        }
    }

    return result;
}
