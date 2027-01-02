#pragma once

#include <algorithm>
#include <meta>
#include <ranges>
#include <string_view>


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
        }

        const T Min;
        const T Max;
    };

    template<std::meta::info Reflection>
    concept IsDataMember = std::meta::is_nonstatic_data_member(Reflection);


    template<std::meta::info Reflection>
        requires IsDataMember<Reflection>
    consteval void ParseClamp();

    consteval std::vector<std::meta::info> GetClampAnnotations(std::meta::info member);
}


template<std::meta::info Reflection>
    requires bae::Reflection::IsDataMember<Reflection>
consteval void bae::Reflection::ParseClamp()
{
    static constexpr auto clampAnnotations = std::define_static_array(GetClampAnnotations(Reflection));

    // Has no Clamp
    if constexpr(clampAnnotations.empty())
    {
        return;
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
        constexpr std::meta::info reflectionType = std::meta::type_of(Reflection);
        constexpr std::meta::info clampType      = std::meta::type_of(clampAnnotations[0]);
        constexpr std::meta::info clampValueType = std::meta::template_arguments_of(clampType)[0];

        if constexpr(reflectionType != clampValueType)
        {
            std::string errorMessage = "Variable (";
            errorMessage             += std::meta::identifier_of(std::meta::parent_of(Reflection));
            errorMessage             += "::";
            errorMessage             += std::meta::identifier_of(Reflection);
            errorMessage             += ") Clamp Type (";
            errorMessage             += std::meta::display_string_of(reflectionType);
            errorMessage             += ") and Variable Type (";
            errorMessage             += std::meta::display_string_of(clampValueType);
            errorMessage             += ") must be the same";
            throw std::logic_error(errorMessage);
        }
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
