#pragma once

#include <meta>
#include <ranges>
#include <vector>


namespace bae::Reflection
{
    template<typename Class>
    concept DefaultConstructible = requires 
    { 
        Class{}; 
    };

    template<typename Class>
    concept ConstexprDefaultConstructible = requires
    {
        typename std::bool_constant<(Class{}, true)>;
    };


    template<typename Class>
    struct ClassDefaultValues
    {
        struct Values;

        consteval
        {
            std::vector<std::meta::info> members;

            constexpr auto ctx = std::meta::access_context::unchecked();

            constexpr auto sourceMembers = std::define_static_array(std::meta::nonstatic_data_members_of(^^Class, ctx));
            for(auto member : sourceMembers)
            {
                members.push_back(
                    std::meta::data_member_spec(
                        std::meta::type_of(member),
                        {
                            .name = std::meta::identifier_of(member)
                        }
                    )
                );
            }

            std::meta::define_aggregate(^^Values, members);
        }


        static constexpr Values CreateDefaults()
        {
            Class source{};
            Values result{};

            constexpr auto ctx = std::meta::access_context::unchecked();

            constexpr auto sourceMembers  = std::define_static_array(
                std::meta::nonstatic_data_members_of(^^Class, ctx));
            constexpr auto defaultMembers = std::define_static_array(
                std::meta::nonstatic_data_members_of(^^Values, ctx));

            template for (constexpr auto i : std::views::iota(std::size_t{}, sourceMembers.size()))
            {
                result.[:defaultMembers[i]:] = source.[:sourceMembers[i]:];
            }

            return result;
        }
    };


    template<typename Class, 
        bool = DefaultConstructible<Class>, 
        bool = ConstexprDefaultConstructible<Class>>
    struct ClassDefaults;


    // Compile-time Implementation
    template<typename Class>
    struct ClassDefaults<Class, true, true> :
            ClassDefaultValues<Class>::Values
    {
        using Values = typename ClassDefaultValues<Class>::Values;

        consteval ClassDefaults() :
            Values(ClassDefaultValues<Class>::CreateDefaults())
        {
        }
    };

    // Runtime Implementation
    template<typename Class>
    struct ClassDefaults<Class, true, false> :
            ClassDefaultValues<Class>::Values
    {
        using Values = typename ClassDefaultValues<Class>::Values;

        constexpr ClassDefaults() :
            Values(Init())
        {
        }

    private:
        static constexpr Values Init()
        {
            if consteval
            {
                std::string errorMessage = "Class ";
                errorMessage += std::meta::identifier_of(^^Class);
                errorMessage += " Constructor is not constexpr, but the ClassDefault's line is marked as constexpr";
                throw std::meta::exception(errorMessage, ^^Class);
            }
            else
            {
                return ClassDefaultValues<Class>::CreateDefaults();
            }
        }
    };

    // No Default Constructor
    template<typename Class>
    struct ClassDefaults<Class, false, false>
    {
        consteval
        {
            std::string errorMessage = "Class ";
            errorMessage             += std::meta::identifier_of(^^Class);
            errorMessage             += " Constructor doesn't have a default constructor, so cannot create a ClassDefault";
            throw std::meta::exception(errorMessage, ^^Class);
        }
    };
}
