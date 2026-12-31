#pragma once


#include <meta>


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
}


template<typename Class, typename... Params>
consteval bool bae::Reflection::DefaultAccess::CanBuild()
{
    return requires
    {
        Class(Arg<Params>{}.get()...);
    };
}

template<typename Class, typename... Params>
constexpr Class bae::Reflection::DefaultAccess::Construct()
{
    return Class(Arg<Params>{}.get()...);
}


template<typename Class>
consteval std::meta::info bae::Reflection::FindBuilder()
{
    // default constructor
    if constexpr(bae::Reflection::Buildable<Class>)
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

            std::vector args{ ^^Class };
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
