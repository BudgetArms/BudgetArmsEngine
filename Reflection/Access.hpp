#pragma once

#include <meta>


namespace bae::Reflection
{
    enum class Access
    {
        Editable,
        Constant,
        Hidden
    };

    static constexpr Access DefaultAccessWithoutSpecifier{ Access::Hidden };

    template<std::meta::info Reflection>
    consteval Access ParseAccess()
    {
        static constexpr auto accessAnnotations = std::define_static_array(
            std::meta::annotations_of_with_type(Reflection, ^^Access));

        // Has no Access Specifier
        if constexpr(accessAnnotations.empty())
        {
            return DefaultAccessWithoutSpecifier;
        }

        // Has more than two Access 
        else if constexpr(accessAnnotations.size() > 1)
        {
            std::string errorMessage = "Variable (";
            errorMessage             += std::meta::identifier_of(std::meta::parent_of(Reflection));
            errorMessage             += "::";
            errorMessage             += std::meta::identifier_of(Reflection);
            errorMessage             += ") cannot have more than one Access specifier";
            throw std::logic_error(errorMessage);
        }
        else
        {
            constexpr std::meta::info accessAnnotation = accessAnnotations[0];
            return std::meta::extract<Access>(accessAnnotation);
        }
    }
}
