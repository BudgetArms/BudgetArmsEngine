#pragma once

#include <meta>

#include "ToString.hpp"
#include "Reflection/Access.hpp"
#include "Reflection/Category.hpp"
#include "Sounds/AudioClip.hpp"


namespace bae::Reflection
{
    template<std::meta::info NamespaceInfo>
    concept TemplateArgumentMustBeNamespace = std::meta::is_namespace(NamespaceInfo);


    // Get Complete Classes, incomplete classes are ignored 
    template<std::meta::info NamespaceInfo>
        requires TemplateArgumentMustBeNamespace<NamespaceInfo>
    consteval auto GetClassesFromNamespace()
    {
        std::vector<std::meta::info> classes{};

        constexpr auto context        = std::meta::access_context::unchecked();
        static constexpr auto members = std::define_static_array(std::meta::members_of(NamespaceInfo, context));

        template for(constexpr auto member : members)
        {
            if(std::meta::is_type(member) &&
                std::meta::is_class_type(member) &&
                std::meta::is_complete_type(member)
            )
            {
                classes.push_back(member);
            }
        }

        return std::define_static_array(classes);
    }


    template<std::meta::info ClassInfo>
    concept TemplateArgumentMustBeClass = std::meta::is_class_type(ClassInfo);

    // Get Class member info, incomplete classes are ignored 
    template<std::meta::info ClassInfo>
        requires TemplateArgumentMustBeClass<ClassInfo>
    consteval auto GetClassVariables()
    {
        constexpr auto context = std::meta::access_context::unchecked();
        return std::define_static_array(std::meta::nonstatic_data_members_of(ClassInfo, context));
    }


    template<std::meta::info NamespaceInfo>
        requires TemplateArgumentMustBeNamespace<NamespaceInfo>
    consteval auto ParseNamespace()
    {
        using ClassInfo    = std::meta::info;
        using VariableData = std::tuple<std::meta::info, Category, Access>;
        std::vector<std::pair<ClassInfo, std::vector<VariableData>>> classesAndVariables{};

        // std::println("Namespace {}", std::meta::identifier_of(NamespaceInfo));
        constexpr auto context = std::meta::access_context::unchecked();

        static constexpr auto classes = GetClassesFromNamespace<NamespaceInfo>();
        template for(constexpr std::meta::info currentClass : classes)
        {
            // std::println("Class: {}", std::meta::identifier_of(currentClass));

            std::vector<VariableData> currentClassData{};
            static constexpr auto classVariables = std::define_static_array(
                std::meta::nonstatic_data_members_of(currentClass, context));
            template for(constexpr std::meta::info currentVariable : classVariables)
            {
                constexpr Access variableAccess     = ParseAccess<currentVariable>();
                constexpr Category variableCategory = ParseCategory<currentVariable>();
                // std::println("\tVariable: {:<20}  |  Access {:<10}  |  Category {}",
                //              std::meta::identifier_of(currentVariable),
                //              EnumToString(variableAccess),
                //              variableCategory.Name);
                //
                currentClassData.push_back({ currentVariable, variableCategory, variableAccess });
            }

            classesAndVariables.push_back({ currentClass, currentClassData });
        }

        return std::define_static_array(classesAndVariables);
    }
}
