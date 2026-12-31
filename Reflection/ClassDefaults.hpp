#pragma once

#include <meta>
#include <ranges>
#include <vector>

#include "Reflection/DefaultConstruction.hpp"
#include "Reflection/TypeInfo.hpp"


namespace bae::Reflection
{
    // todo: put into seperate file, due to being a conversion
    template<typename To, typename From>
    constexpr void MoveInto(To& to, From&& from);

    template<typename Class, bool IsStatic>
    struct ClassDefaultValues
    {
        struct Values;

        consteval
        {
            // clang-format off
            std::vector<std::meta::info> members{};

            constexpr std::meta::access_context ctx = std::meta::access_context::unchecked();
            static constexpr auto sourceMembers     = std::define_static_array(
                std::meta::nonstatic_data_members_of(^^Class, ctx));
            for(auto member : sourceMembers)
            {
                // Adds members variables
                std::meta::info dataMember = std::meta::type_of(member);
                if(IsStatic)
                {
                    dataMember = ToStaticType(std::meta::type_of(member));
                }

                std::meta::info dataMemberSpec = std::meta::data_member_spec(dataMember, 
                    { .name = std::meta::identifier_of(member) });

                members.push_back(dataMemberSpec);
            }

            std::meta::define_aggregate(^^Values, members);
        // clang-format on
        }

        static constexpr Values CreateDefaults();
    };


    template<typename Class,
             bool = HasDefaultSource<Class>,
             bool = HasConstexprDefaultSource<Class>>
    struct ClassDefaults;


    // Compile-time Implementation
    template<typename Class>
    struct ClassDefaults<Class, true, true> :
            ClassDefaultValues<Class, true>::Values
    {
        using Values = ClassDefaultValues<Class, true>::Values;

        consteval ClassDefaults() :
            Values(ClassDefaultValues<Class, true>::CreateDefaults())
        {
        }
    };

    // Runtime Implementation
    template<typename Class>
    struct ClassDefaults<Class, true, false> :
            ClassDefaultValues<Class, false>::Values
    {
        using Values = ClassDefaultValues<Class, false>::Values;

        constexpr ClassDefaults() :
            Values(Init())
        {
        }

    private:
        static constexpr Values Init();
    };

    // Failed
    template<typename Class>
    struct ClassDefaults<Class, false, false>
    {
        consteval
        {
            // clang-format off
            std::string errorMessage = "Class ";
            errorMessage             += std::meta::identifier_of(^^Class);
            errorMessage             += " Constructor doesn't have a default constructor, ";
            errorMessage             += "so cannot create a ClassDefault";
            throw std::meta::exception(errorMessage, ^^Class);
        // clang-format on
        }
    };
}


template<typename To, typename From>
constexpr void bae::Reflection::MoveInto(To& to, From&& from)
{
    if constexpr(std::is_array_v<To>)
    {
        constexpr std::size_t arraySize = std::extent_v<To>;
        for(std::size_t i{}; i < arraySize; ++i)
        {
            MoveInto(to[i], std::move(from[i]));
        }
    }
    else if constexpr(std::is_same_v<To, std::remove_cvref_t<From>>)
    {
        to = std::forward<From>(from);
    }
    else if constexpr(requires { from.c_str(); }) // std::string to std::string_view
    {
        to = To{ std::define_static_string(from), from.size() };
    }
    else // std::vector to std::span
    {
        to = std::define_static_array(from);
    }
}


template<typename Class, bool IsStatic>
constexpr bae::Reflection::ClassDefaultValues<Class, IsStatic>::Values
    bae::Reflection::ClassDefaultValues<Class, IsStatic>::CreateDefaults()
{
    constexpr auto ctx            = std::meta::access_context::unchecked();
    static constexpr auto members = std::define_static_array(
        std::meta::nonstatic_data_members_of(^^Class, ctx));

    Class source = DefaultSource<Class>::Make();

    // Loop over all Class Members, and return as 'Values'
    return [&]<std::size_t... I>(std::index_sequence<I...>)
    {
        // if member is array
        if constexpr((IsStatic || HasArrayMember<Class>()) && sizeof...(I) > 0)
        {
            static constexpr auto valueMembers = std::define_static_array(
                std::meta::nonstatic_data_members_of(^^Values, std::meta::access_context::unchecked()));

            Values result{};

            // Move members of source into members of result
            (MoveInto(result.[:valueMembers[I]:], std::move(source).[:members[I]:]), ...);
            return result;
        }
        else
        {
            return Values{ std::move(source).[:members[I]:]... };
        }
    }(std::make_index_sequence<members.size()>{});
}


template<typename Class>
constexpr bae::Reflection::ClassDefaults<Class, true, false>::Values
    bae::Reflection::ClassDefaults<Class, true, false>::Init()
{
    if consteval
    {
        std::string errorMessage = "Class ";
        errorMessage             += std::meta::identifier_of(^^Class);
        errorMessage             += " Constructor is not constexpr, but the ClassDefault's line is marked as constexpr";
        throw std::meta::exception(errorMessage, ^^Class);
    }
    else
    {
        return ClassDefaultValues<Class, false>::CreateDefaults();
    }
}
