#pragma once

#include "mirror/type_list.hpp"
namespace mirror
{
namespace details
{

template <typename> struct FunctionType;

// template <typename Ret, typename... Args> struct FunctionType<Ret(Args...)>
// {
// 	using type = Ret(Args...);
// };

template <typename Ret, typename... Args> struct FunctionType<Ret (*)(Args...)>
{
	using type = Ret (*)(Args...);
};

template <typename Ret, typename Class, typename... Args>
struct FunctionType<Ret (Class::*)(Args...)>
{
	using type = Ret (Class::*)(Args...);
};

template <typename Ret, typename Class, typename... Args>
struct FunctionType<Ret (Class::*)(Args...) const>
{
	using type = Ret (Class::*)(Args...) const;
};

template <typename F> struct BasicFunctionTraits;

template <typename Ret, typename... Args>
struct BasicFunctionTraits<Ret(Args...)>
{
	using return_type = Ret;
	static constexpr auto args = type_list<Args...>;
};

template <typename> struct FunctionTraits;

template <typename Ret, typename... Args>
struct FunctionTraits<Ret (*)(Args...)> : BasicFunctionTraits<Ret(Args...)>
{
	using type = Ret (*)(Args...);
	static constexpr bool is_member = false;
	static constexpr bool is_const = false;
};

template <typename Ret, typename Class, typename... Args>
struct FunctionTraits<Ret (Class::*)(Args...)>
	: BasicFunctionTraits<Ret(Args...)>
{
	using type = Ret (Class::*)(Args...);
	static constexpr bool is_member = true;
	static constexpr bool is_const = false;
};

template <typename Ret, typename Class, typename... Args>
struct FunctionTraits<Ret (Class::*)(Args...) const>
	: BasicFunctionTraits<Ret(Args...)>
{
	using type = Ret (Class::*)(Args...) const;
	static constexpr bool is_member = true;
	static constexpr bool is_const = true;
};

template <typename Ret, typename... Args>
inline constexpr auto function_type_from_ptr(int, Ret (*)(Args...))
	-> Ret (*)(Args...);

template <typename Ret, typename Class, typename... Args>
inline constexpr auto function_type_from_ptr(char, Ret (Class::*)(Args...))
	-> Ret (Class::*)(Args...);

template <typename Ret, typename Class, typename... Args>
inline constexpr auto function_type_from_ptr(
	char, Ret (Class::*)(Args...) const) -> Ret (Class::*)(Args...) const;

template <typename T> using function_type = typename FunctionType<T>::type;

template <auto F>
using function_pointer_type = decltype(function_type_from_ptr(0, F));

template <auto F>
using function_type_from_pointer = function_type<function_pointer_type<F>>;

} // namespace details

template <auto F>
using function_traits =
	details::FunctionTraits<details::function_type_from_pointer<F>>;

// return_type, args, is_member, is_const

template <typename F>
constexpr bool is_callable_pointer_v =
	std::is_function_v<std::remove_pointer_t<F>> ||
	std::is_member_function_pointer_v<F>;
} // namespace mirror