#pragma once

#include "mirror/function_traits.hpp"
#include "mirror/type_list.hpp"
#include "mirror/variable_traits.hpp"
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

inline consteval std::string_view strip_name(std::string_view name)
{
	if (auto idx = name.find_last_of('&'); idx != std::string_view::npos)
	{
		name = name.substr(idx + 1, name.length());
	}
	if (auto idx = name.find_last_of(':'); idx != std::string_view::npos)
	{
		name = name.substr(idx + 1, name.length());
	}
	if (auto idx = name.find_first_of(')'); idx != std::string_view::npos)
	{
		name = name.substr(0, idx);
	}

	return name;
}

template <typename T, typename... Attrs>
struct FieldTraits : BasicFieldTraits<T>
{
	using base = BasicFieldTraits<T>;

	template <typename _T, typename... _Attrs>
	consteval FieldTraits(_T&& pointer, std::string_view name,
						  _Attrs&&... attrs)
		: pointer(std::forward<_T>(pointer)), name(name),
		  attrs(std::forward<_Attrs>(attrs)...)
	{
	}

	template <typename... Args> consteval decltype(auto) invoke(Args&&... args)
	{
		if constexpr (base::is_function)
		{
			return std::invoke(pointer, std::forward<Args>(args)...);
		}
		else
		{
			return *pointer;
		}
	}

	T pointer;
	std::string_view name;
	std::tuple<Attrs...> attrs;
};

template <typename _T, typename... _Attrs>
FieldTraits(_T&&, std::string_view, _Attrs&&...)
	-> FieldTraits<std::remove_cvref_t<_T>, std::remove_cvref_t<_Attrs>...>;

struct Foo
{
	int a;
	constexpr char func(char c)
	{
		return c;
	}
};

static_assert(!FieldTraits(&Foo::a, "a").is_function);
static_assert(FieldTraits(&Foo::func, "func").is_function);

inline Foo f;

static_assert(FieldTraits(&Foo::func, "func").invoke(&f, 'x') == 'x');

} // namespace details
} // namespace mirror