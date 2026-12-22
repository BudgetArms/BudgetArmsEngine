#pragma once

#include <meta>
#include <string_view>
#include <type_traits>


namespace bae::Reflection
{
    template <typename Enum>
        requires std::is_enum_v<Enum>
    constexpr std::string_view EnumToString(Enum enumeration)
    {
        static constexpr auto enumerators = std::define_static_array(std::meta::enumerators_of(^^Enum));
        template for (constexpr auto enumerator : enumerators) 
        {
            if (enumeration == [:enumerator:])
            {
                return std::meta::identifier_of(enumerator);
            }
        }

        return "<unknown>";
    }
}

