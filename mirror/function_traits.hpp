#pragma once

#include "mirror/type_list.hpp"
#include <type_traits>
namespace mirror
{
namespace details
{

template <typename T>
concept PlainFunctionPointer =
	std::is_pointer_v<T> && std::is_function_v<std::remove_pointer_t<T>>;

template <typename T>
concept MemberFunctionPointer = std::is_member_function_pointer_v<T>;

template <typename T>
concept AnyFunctionPointer =
	PlainFunctionPointer<T> || MemberFunctionPointer<T>;

template <typename T>
	requires AnyFunctionPointer<T>
struct FunctionTraits;

template <typename Ret, typename... Args>
struct FunctionTraits<Ret (*)(Args...)>
{
	using return_type = Ret;
	using type = Ret (*)(Args...);
	static constexpr bool is_member = false;
	static constexpr bool is_const = false;
	static constexpr bool is_noexcept = false;
	static constexpr auto args = type_list<Args...>;
};

template <typename Ret, typename... Args>
struct FunctionTraits<Ret (*)(Args...) noexcept>
{
	using return_type = Ret;
	using type = Ret (*)(Args...) noexcept;
	static constexpr bool is_member = false;
	static constexpr bool is_const = false;
	static constexpr bool is_noexcept = true;
	static constexpr auto args = type_list<Args...>;
};

template <typename Ret, typename Class, typename... Args>
struct FunctionTraits<Ret (Class::*)(Args...)>
{
	using return_type = Ret;
	using type = Ret (Class::*)(Args...);
	using class_type = Class;
	static constexpr bool is_member = true;
	static constexpr bool is_const = false;
	static constexpr bool is_noexcept = false;
	static constexpr auto args = type_list<Args...>;
};

template <typename Ret, typename Class, typename... Args>
struct FunctionTraits<Ret (Class::*)(Args...) noexcept>
{
	using return_type = Ret;
	using type = Ret (Class::*)(Args...) noexcept;
	using class_type = Class;
	static constexpr bool is_member = true;
	static constexpr bool is_const = false;
	static constexpr bool is_noexcept = true;
	static constexpr auto args = type_list<Args...>;
};

template <typename Ret, typename Class, typename... Args>
struct FunctionTraits<Ret (Class::*)(Args...) const>
{
	using return_type = Ret;
	using type = Ret (Class::*)(Args...) const;
	using class_type = Class;
	static constexpr bool is_member = true;
	static constexpr bool is_const = true;
	static constexpr bool is_noexcept = false;
	static constexpr auto args = type_list<Args...>;
};

template <typename Ret, typename Class, typename... Args>
struct FunctionTraits<Ret (Class::*)(Args...) const noexcept>
{
	using return_type = Ret;
	using type = Ret (Class::*)(Args...) const noexcept;
	using class_type = Class;
	static constexpr bool is_member = true;
	static constexpr bool is_const = true;
	static constexpr bool is_noexcept = true;
	static constexpr auto args = type_list<Args...>;
};

// template <auto F> using pointer_type_of = decltype(F);

template <typename T>
using extract_function_type = typename FunctionTraits<T>::type;

template <auto F>
	requires AnyFunctionPointer<decltype(F)>
using function_type_from_pointer = extract_function_type<decltype(F)>;
} // namespace details

template <auto F>
	requires details::AnyFunctionPointer<decltype(F)>
using function_traits =
	details::FunctionTraits<details::function_type_from_pointer<F>>;

template <typename T>
	requires details::AnyFunctionPointer<T>
using function_traits_t = details::FunctionTraits<T>;

template <typename T>
constexpr bool is_plain_function_pointer_v = details::PlainFunctionPointer<T>;

template <typename T>
constexpr bool is_member_function_pointer_v = details::MemberFunctionPointer<T>;
} // namespace mirror