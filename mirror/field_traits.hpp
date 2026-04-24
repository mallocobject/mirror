#pragma once

#include "mirror/for_each.hpp"
#include "mirror/function_traits.hpp"
#include "mirror/type_list.hpp"
#include "mirror/variable_traits.hpp"
#include <cstddef>
#include <functional>
#include <string_view>
#include <tuple>
#include <utility>
namespace mirror
{
namespace details
{
template <typename T> struct BasicFieldTraits;

template <AnyFunctionPointer T>
struct BasicFieldTraits<T> : function_traits_t<T>
{
	static constexpr bool is_function = true;
	// Implementation for function pointers
};

template <AnyVariablePointer T>
struct BasicFieldTraits<T> : variable_traits_t<T>
{
	static constexpr bool is_function = false;
	// Implementation for variable pointers
};

template <typename T> struct FieldTraits : BasicFieldTraits<T>
{
	using base = BasicFieldTraits<T>;
	template <typename> static constexpr bool dependent_false = false;

	template <typename _T>
	consteval FieldTraits(_T&& pointer, std::string_view name)
		: pointer(std::forward<_T>(pointer)), name(name)
	{
	}

	constexpr decltype(auto) access() const
	{
		if constexpr (!base::is_function)
		{
			return pointer;
		}
		else
		{
			static_assert(dependent_false<T>,
						  "FieldTraits::access() called on a function member. "
						  "Use invoke() instead.");
		}
	}

	template <typename... Args>
	constexpr decltype(auto) invoke(Args&&... args) const
	{
		if constexpr (base::is_function)
		{
			return std::invoke(pointer, std::forward<Args>(args)...);
		}
		else
		{
			static_assert(dependent_false<T>,
						  "FieldTraits::invoke() called on a non-function "
						  "member. Use access() instead.");
		}
	}

	T pointer;
	std::string_view name;
};

template <typename _T, typename... _Attrs>
FieldTraits(_T&&, std::string_view) -> FieldTraits<std::remove_cvref_t<_T>>;

template <typename> struct TypeDescriptor;

} // namespace details

#define __FIELD(Class, name) ::mirror::details::FieldTraits(&Class::name, #name)

#define __EXPAND_FIELDS(Class, ...) __FOR_EACH(__FIELD, Class, __VA_ARGS__)

#define REFLECT_AUTO(Class, ...)                                               \
	template <> struct mirror::details::TypeDescriptor<Class>                  \
	{                                                                          \
		static constexpr auto fields_tuple =                                   \
			std::make_tuple(__EXPAND_FIELDS(Class, __VA_ARGS__));              \
		static constexpr auto fields_type_list =                               \
			mirror::convert_to<TypeList>(fields_tuple);                        \
		template <size_t Idx, typename Object>                                 \
		static constexpr decltype(auto) access(Object&& obj)                   \
		{                                                                      \
			return std::forward<Object>(obj).*                                 \
				   std::get<Idx>(fields_tuple).access();                       \
		}                                                                      \
		template <size_t Idx, typename Object, typename... Args>               \
		static constexpr decltype(auto) invoke(Object&& obj, Args&&... args)   \
		{                                                                      \
			return std::get<Idx>(fields_tuple)                                 \
				.invoke(std::forward<Object>(obj),                             \
						std::forward<Args>(args)...);                          \
		}                                                                      \
	};

template <typename T> inline constexpr details::TypeDescriptor<T> _info;

} // namespace mirror