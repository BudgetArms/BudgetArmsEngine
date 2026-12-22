#pragma once

#include <meta>
#include <ranges>
#include <vector>


namespace bae::Reflection
{
    template<typename T>
    concept DefaultConstructible = requires
    {
        T{};
    };

    template<typename T>
    concept ConstexprDefaultConstructible = requires
    {
        typename std::integral_constant<
            bool,
            []() consteval
            {
                T instance{};
                return true;
            }()
        >;
    };


    template<typename T>
    struct ClassDefaultValues
    {
        struct Values;

        consteval
        {
            std::vector<std::meta::info> members;

            constexpr auto ctx = std::meta::access_context::unchecked();

            constexpr auto sourceMembers = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx));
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
    };

    template<typename T>
    inline constexpr bool CanCreateDefaultsAtCompileTime = DefaultConstructible<T> && ConstexprDefaultConstructible<T>;
    
    template<typename T, bool = CanCreateDefaultsAtCompileTime<T>>
    struct ClassDefaults;

    // Compile-time Implementation
    template<typename T>
    struct ClassDefaults<T, true> :
        ClassDefaultValues<T>::Values
    {
        using Values = typename ClassDefaultValues<T>::Values; 

        static consteval Values CreateDefaults()
        {
            T source{};
            Values result{};

            constexpr auto ctx = std::meta::access_context::unchecked();

            constexpr auto sourceMembers  = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx));
            constexpr auto defaultMembers = std::define_static_array(std::meta::nonstatic_data_members_of(^^Values, ctx));

            template for (constexpr auto i : std::views::iota(std::size_t{}, sourceMembers.size()))
            {
                result.[:defaultMembers[i]:] = source.[:sourceMembers[i]:];
            }

            return result;
        }
        
 
        consteval ClassDefaults() : 
            Values(CreateDefaults())
        {
        }
    };


    // Runtime Implementation
    template<typename T>
    struct ClassDefaults<T, false> :
        ClassDefaultValues<T>::Values
    {
        using Values = typename ClassDefaultValues<T>::Values;

        static Values CreateDefaults()
        {
            T source{};
            Values result{};

            constexpr auto ctx = std::meta::access_context::unchecked();

            constexpr auto sourceMembers  = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx));
            constexpr auto defaultMembers = std::define_static_array(
                std::meta::nonstatic_data_members_of(^^Values, ctx));

            template for (constexpr auto i : std::views::iota(std::size_t{}, sourceMembers.size()))
            {
                result.[:defaultMembers[i]:] = source.[:sourceMembers[i]:];
            }

            return result;
        }
        

        ClassDefaults() : 
            Values(CreateDefaults())
        {
        }

    };

}
