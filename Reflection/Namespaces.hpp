#pragma once

#include <meta>
#include <vector>

#include "Reflection/Access.hpp"
#include "Reflection/Category.hpp"


namespace bae::Reflection
{
    template<std::meta::info NamespaceInfo>
    concept TemplateArgumentMustBeNamespace = std::meta::is_namespace(NamespaceInfo);


    // Get Complete Classes, incomplete classes are ignored 
    template<std::meta::info NamespaceInfo, bool bRecursiveNamespaceSearch>
        requires TemplateArgumentMustBeNamespace<NamespaceInfo>
    consteval void GetClassesFromNamespace(std::vector<std::meta::info>& outClasses)
    {
        std::vector<std::meta::info> classes{};

        constexpr auto context = std::meta::access_context::unchecked();

        static constexpr auto members = std::define_static_array(std::meta::members_of(NamespaceInfo, context));
        template for(constexpr std::meta::info member : members)
        {
            // is class
            if constexpr(
                std::meta::is_type(member) &&
                std::meta::is_class_type(member) &&
                std::meta::is_complete_type(member)
            )
            {
                classes.push_back(member);
            }

            // is namespace (for recursive search)
            if constexpr(
                std::meta::is_namespace(member) &&
                !std::meta::is_namespace_alias(member)
            )
            {
                if(bRecursiveNamespaceSearch)
                {
                    GetClassesFromNamespace<member, true>(classes);
                }
            }
        }

        outClasses = classes;
    }

    template<std::meta::info NamespaceInfo, bool bRecursiveNamespaceSearch>
        requires TemplateArgumentMustBeNamespace<NamespaceInfo>
    consteval auto GetClassesFromNamespace()
    {
        std::vector<std::meta::info> classes{};
        GetClassesFromNamespace<NamespaceInfo, bRecursiveNamespaceSearch>(classes);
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

    struct ClassMemberData
    {
        const char* Name;
        std::meta::info Info;
        Category Category;
        Access Access;
    };

    struct ClassData
    {
        [[nodiscard]] consteval std::span<const ClassMemberData> GetMembers() const
        {
            return { members, memberCount };
        }

        const char* Name;
        std::meta::info Info;
        Access Access;

        const ClassMemberData* members{};
        std::size_t memberCount{};
    };

    template<std::meta::info NamespaceInfo, bool bRecursiveNamespaceSearch>
        requires TemplateArgumentMustBeNamespace<NamespaceInfo>
    consteval auto ParseNamespace()
    {
        std::vector<ClassData> classesData{};

        static constexpr auto classes = GetClassesFromNamespace<NamespaceInfo, bRecursiveNamespaceSearch>();
        template for(constexpr std::meta::info currentClass : classes)
        {
            std::vector<ClassMemberData> classMembers{};

            constexpr auto context               = std::meta::access_context::unchecked();
            static constexpr auto classVariables = std::define_static_array(
                std::meta::nonstatic_data_members_of(currentClass, context));
            template for(constexpr std::meta::info currentVariable : classVariables)
            {
                constexpr Category currentVariableCategory = ParseCategory<currentVariable>();
                constexpr Access currentVariableAccess     = ParseAccess<currentVariable>();

                constexpr ClassMemberData classMemberData
                {
                    .Name     = std::define_static_string(std::meta::identifier_of(currentVariable)),
                    .Info     = currentVariable,
                    .Category = currentVariableCategory,
                    .Access   = currentVariableAccess,
                };

                classMembers.push_back(classMemberData);
            }

            constexpr auto className     = std::define_static_string(std::meta::identifier_of(currentClass));
            constexpr Access classAccess = ParseAccess<currentClass>();

            auto staticClassMembers = std::define_static_array(classMembers);
            ClassData classData
            {
                .Name        = className,
                .Info        = currentClass,
                .Access      = classAccess,
                .members     = staticClassMembers.data(),
                .memberCount = staticClassMembers.size()
            };

            classesData.push_back(classData);
        }

        return std::define_static_array(classesData);
    }

    // struct Namespaces
    // {
    //     static std::span<const ClassData> m_ClassesData;
    // };
}
