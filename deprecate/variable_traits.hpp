#pragma once

#include <type_traits>
namespace mirror
{
namespace details
{
template <typename T> struct VariableType
{
	using type = T;
};

template <typename Class, typename T> struct VariableType<T Class::*>
{
	using type = T;
};

template <typename T> struct BasicVariableTraits
{
	using type = typename VariableType<T>::type;
	static constexpr bool is_member = std::is_member_pointer_v<T>;
};

template <typename> struct VariableTraits;

template <typename T> struct VariableTraits<T*> : BasicVariableTraits<T>
{
	using pointer_type = T*;
};

template <typename Class, typename T>
struct VariableTraits<T Class::*> : BasicVariableTraits<T Class::*>
{
	using pointer_type = T Class::*;
	using class_type = Class;
};

template <typename T>
inline constexpr auto variable_type_from_ptr(int, T*) -> T;

template <typename Class, typename T>
inline constexpr auto variable_type_from_ptr(char, T Class::*) -> T;

template <typename T> using variable_type = typename VariableType<T>::type;

template <auto V> using variable_pointer_type = decltype(V);

template <auto V>
using variable_type_from_pointer =
	variable_type<decltype(variable_type_from_ptr(0, V))>;
} // namespace details

template <auto V>
using variable_traits =
	details::VariableTraits<details::variable_pointer_type<V>>;

// type, pointer_type, is_member
} // namespace mirror