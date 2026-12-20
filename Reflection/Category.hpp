#pragma once

#include <meta>
#include <print>
#include <ranges>
#include <string_view>


namespace bae::Reflection
{
    struct Category
    {
        // Previously I just had an Name and no ctor

        // Without this std::define_static_string, this would throw an error
        // error: uncaught exception of type 'std::meta::exception'; 'what()': 'reflect_constant failed'
        // constexpr Category category = std::meta::extract<Category>(annotation);
        // |                                    ^~~~~~~~
        consteval Category(std::string_view name) :
            Name{ std::define_static_string(name) }
        {
        }

        const char* Name;
    };


    inline constexpr std::string_view Delimiter{ "|" };

    template<std::meta::info Reflection>
    consteval std::string_view ParseCategory()
    {
        static constexpr auto categoryAnnotations =
                std::define_static_array(std::meta::annotations_of_with_type(Reflection, ^^Category));

        // Has no Annotations
        if constexpr(categoryAnnotations.empty())
        {
            return "Default";
        }
        // Has more than two Categories
        else if constexpr(categoryAnnotations.size() > 1)
        {
            throw "a function/variable cannot have more than one Category";
        }
        else
        {
            constexpr std::meta::info categoryAnnotation = categoryAnnotations[0];
            constexpr Category category                  = std::meta::extract<Category>(categoryAnnotation);
            constexpr std::string_view input             = category.Name;

            return input;
            /*
            // Sub category parsing
            std::string categoryStringView{ "" };
            template for(constexpr auto part : input | std::views::split('|'))
            {
                // Append space between sub categories
                if(!categoryStringView.empty())
                {
                    categoryStringView += " ";
                }
                categoryStringView += std::string(part.data());
            }

            return std::string_view(categoryStringView);
            */
        }
    }
}
