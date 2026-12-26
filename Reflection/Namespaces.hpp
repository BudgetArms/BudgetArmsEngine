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

    struct ClassMemberData
    {
        const char* Name;
        std::meta::info info;
        Category category;
        Access access;
    };

    struct ClassData
    {
        const char* Name;
        std::meta::info info;
        Access access;

        const ClassMemberData* members{};
        std::size_t memberCount{};


        [[nodiscard]] consteval std::span<const ClassMemberData> GetMembers() const
        {
            return { members, memberCount };
        }

        consteval void SetMembers(std::vector<ClassMemberData> classMembers)
        {
            auto staticClassMembers = std::define_static_array(classMembers);
            members                 = staticClassMembers.data();
            memberCount             = staticClassMembers.size();
        }
    };

    template<std::meta::info NamespaceInfo>
        requires TemplateArgumentMustBeNamespace<NamespaceInfo>
    consteval auto ParseNamespace()
    {
        std::vector<ClassData> classesData{};

        constexpr auto context = std::meta::access_context::unchecked();

        static constexpr auto classes = GetClassesFromNamespace<NamespaceInfo>();
        template for(constexpr std::meta::info currentClass : classes)
        {
            std::vector<ClassMemberData> classMembers{};

            static constexpr auto classVariables = std::define_static_array(
                std::meta::nonstatic_data_members_of(currentClass, context));
            template for(constexpr std::meta::info currentVariable : classVariables)
            {
                constexpr Category category = ParseCategory<currentVariable>();
                constexpr Access access     = ParseAccess<currentVariable>();

                constexpr ClassMemberData classMemberData
                {
                    .Name     = std::define_static_string(std::meta::identifier_of(currentVariable)),
                    .info     = currentVariable,
                    .category = category,
                    .access   = access,
                };

                classMembers.push_back(classMemberData);
            }

            constexpr Access classAccess = ParseAccess<currentClass>();

            auto staticClassMembers = std::define_static_array(classMembers);
            ClassData classData
            {
                .Name        = std::define_static_string(std::meta::identifier_of(currentClass)),
                .info        = currentClass,
                .access      = classAccess,
                .members     = staticClassMembers.data(),
                .memberCount = staticClassMembers.size()
            };

            // classData.SetMembers(classMembers);

            classesData.push_back(classData);
        }

        return std::define_static_array(classesData);
    }

    // struct Namespaces
    // {
    //     static std::span<const ClassData> m_ClassesData;
    // };
}
