#pragma once

#include <meta>
#include <ranges>
#include <vector>


namespace bae::Reflection
{
    // remove_cvref removes references, and constness, from default type
    template<typename T>
        requires requires { std::remove_cvref_t<T>{}; }
    struct Arg
    {
        std::remove_cvref_t<T> value{};
        constexpr T&& get() { return static_cast<T&&>(value); }
    };

    struct DefaultAccess
    {
        template<typename Class, typename... Params>
        static consteval bool CanBuild();

        template<typename Class, typename... Params>
        static constexpr Class Construct();
    };

    template<typename Class, typename... Args>
    concept Buildable = DefaultAccess::CanBuild<Class, Args...>();


    // Returns reflection info for constructor, and null info if impossible
    template<typename Class>
    consteval std::meta::info FindBuilder();

    template<typename Class>
    struct DefaultSource
    {
        static constexpr auto builder = FindBuilder<Class>();

        static constexpr Class Make()
            requires (builder != std::meta::info{})
        {
            return [:builder:]();
        }
    };


    template<typename Class>
    concept HasDefaultSource = requires
    {
        DefaultSource<Class>::Make();
    };

    template<typename Class>
    concept HasConstexprDefaultSource = HasDefaultSource<Class> && requires
    {
        typename std::bool_constant<(void(DefaultSource<Class>::Make()), true)>;
    };


    template<typename To, typename From>
    constexpr void MoveInto(To& to, From&& from);


    template<typename Class>
    consteval bool HasArrayMember();

    template<typename Class>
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
                std::meta::info dataMemberSpec = std::meta::data_member_spec(
                    std::meta::type_of(member), { .name = std::meta::identifier_of(member) });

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
            ClassDefaultValues<Class>::Values
    {
        using Values = ClassDefaultValues<Class>::Values;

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
        using Values = ClassDefaultValues<Class>::Values;

        constexpr ClassDefaults() :
            Values(Init())
        {
        }

    private:
        static constexpr Values Init();
    };

    // No Default Constructor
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

    // DefaultAccess
    template<typename Class, typename... Params>
    consteval bool DefaultAccess::CanBuild()
    {
        return requires
        {
            Class(Arg<Params>{}.get()...);
        };
    }

    template<typename Class, typename... Params>
    constexpr Class DefaultAccess::Construct()
    {
        return Class(Arg<Params>{}.get()...);
    }


    //Yes
    template<typename Class>
    consteval std::meta::info FindBuilder()
    {
        // default constructor
        if constexpr(Buildable<Class>)
        {
            return ^^DefaultAccess::Construct<Class>;
        }
        else
        {
            constexpr auto ctx            = std::meta::access_context::unchecked();
            static constexpr auto members = std::define_static_array(std::meta::members_of(^^Class, ctx));
            for(auto member : members)
            {
                // if not constructor
                if(!std::meta::is_constructor(member) || std::meta::is_deleted(member)
                    || std::meta::is_copy_constructor(member)
                    || std::meta::is_move_constructor(member)
                )
                {
                    continue;
                }

                std::vector<std::meta::info> args{ ^^Class };
                for(std::meta::info param : std::meta::parameters_of(member))
                {
                    args.push_back(std::meta::type_of(param));
                }

                // if it works
                if(std::meta::extract<bool>(std::meta::substitute(^^Buildable, args)))
                {
                    return std::meta::substitute(^^DefaultAccess::Construct, args);
                }
            }

            // this shouldn't happen
            return std::meta::info{};
        }
    }


    //
    template<typename To, typename From>
    constexpr void MoveInto(To& to, From&& from)
    {
        if constexpr(std::is_array_v<To>)
        {
            for(std::size_t i = 0; i < std::extent_v<To>; ++i)
                MoveInto(to[i], std::move(from[i]));
        }
        else
        {
            to = std::forward<From>(from);
        }
    }


    //
    template<typename Class>
    consteval bool HasArrayMember()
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

    // CLass DefaultValues
    template<typename Class>
    constexpr ClassDefaultValues<Class>::Values ClassDefaultValues<Class>::CreateDefaults()
    {
        constexpr auto ctx            = std::meta::access_context::unchecked();
        static constexpr auto members = std::define_static_array(
            std::meta::nonstatic_data_members_of(^^Class, ctx));

        Class source = DefaultSource<Class>::Make();

        return [&]<std::size_t... I>(std::index_sequence<I...>)
        {
            // if array
            if constexpr((HasArrayMember<Class>() && ... && (I >= 0)))
            {
                static constexpr auto valueMembers = std::define_static_array(
                    std::meta::nonstatic_data_members_of(^^Values, std::meta::access_context::unchecked()));

                Values result{};

                // Move result from Values to members
                (MoveInto(result.[:valueMembers[I]:], std::move(source).[:members[I]:]), ...);
                return result;
            }
            else
            {
                return Values{ std::move(source).[:members[I]:]... };
            }
        }(std::make_index_sequence<members.size()>{});
    }


    // ClassDefaults, if not constexpr
    template<typename Class>
    constexpr ClassDefaults<Class, true, false>::Values ClassDefaults<Class, true, false>::Init()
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
}
