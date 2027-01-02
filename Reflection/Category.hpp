#pragma once

#include <algorithm>
#include <expected>
#include <meta>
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
            const std::expected<void, std::string_view> isValidCategoryExp = IsValidCategory(name);
            if(!isValidCategoryExp)
            {
                const std::string_view errorMessage = isValidCategoryExp.error();
                throw std::logic_error(errorMessage.data());
            }
        }

        const char* Name;

    private:
        [[nodiscard]] static constexpr std::expected<void, std::string_view> IsValidCategory(
            std::string_view textCategory);

        static constexpr auto legalSpecialCharacters = std::array
        {
            '.',
            '|',
            '_',
            '-',
            ' ',
        };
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
            std::string errorMessage = "Variable (";
            errorMessage             += std::meta::identifier_of(std::meta::parent_of(Reflection));
            errorMessage             += "::";
            errorMessage             += std::meta::identifier_of(Reflection);
            errorMessage             += ") cannot have more than one Category specifier";
            throw std::logic_error(errorMessage);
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


constexpr std::expected<void, std::string_view> bae::Reflection::Category::IsValidCategory(
    std::string_view textCategory)
{
    if(textCategory.empty())
    {
        return std::unexpected("A Category cannot be empty");
    }

    constexpr auto IsAlphaNumeric = [](char character) constexpr
    {
        return (character >= 'a' && character <= 'z') ||
                (character >= 'A' && character <= 'Z') ||
                (character >= '0' && character <= '9');
    };

    auto ContainsInvalidCharacter = [IsAlphaNumeric](const std::string_view text) -> bool
    {
        return std::ranges::any_of(text, [IsAlphaNumeric](const char textCharacter)
        {
            // if character is alphanumeric
            if(IsAlphaNumeric(textCharacter))
            {
                return false;
            }

            // if character is a legal special character
            if(std::ranges::contains(legalSpecialCharacters, textCharacter))
            {
                return false;
            }

            return true;
        });
    };

    auto ContainsOnlyLegalSpecialCharacters = [](const std::string_view text) -> bool
    {
        return std::ranges::all_of(text, [](const char letter)
        {
            return std::ranges::contains(legalSpecialCharacters, letter);
        });
    };


    // if invalid Category
    if(ContainsInvalidCharacter(textCategory.data()))
    {
        return std::unexpected("Category cannot contain invalid characters");
    }

    // Category cannot only have legal special characters, e.g. "- _"
    if(ContainsOnlyLegalSpecialCharacters(textCategory.data()))
    {
        return std::unexpected("Category cannot contain only special characters");
    }

    if(textCategory.contains("||"))
    {
        return std::unexpected("Category cannot contain an empty subcategory ||");
    }

    return {};
}
