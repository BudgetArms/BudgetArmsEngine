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
        static constexpr auto accessAnnotations = 
            std::define_static_array(std::meta::annotations_of_with_type(Reflection, ^^Access));

        // Has no Access Specifier
        if constexpr(accessAnnotations.empty())
        {
            return DefaultAccessWithoutSpecifier;
        }

        // Has more than two Access 
        else if constexpr(accessAnnotations.size() > 1)
        {
            throw "a variable cannot have more than one Access specifier";
        }
        else
        {
            constexpr std::meta::info accessAnnotation = accessAnnotations[0];
            return std::meta::extract<Access>(accessAnnotation);
        }
    }

}

