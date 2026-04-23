#pragma once

#include <type_traits>
namespace mirror
{
namespace details
{
template <typename T>
concept PlainVariablePointer =
	std::is_pointer_v<T> && std::is_object_v<std::remove_pointer_t<T>>;

template <typename T>
concept MemberVariablePointer = std::is_member_object_pointer_v<T>;

template <typename T>
concept AnyVariablePointer =
	PlainVariablePointer<T> || MemberVariablePointer<T>;

template <typename T>
	requires AnyVariablePointer<T>
struct VariableTraits;

template <PlainVariablePointer T> struct VariableTraits<T>
{
	using pointer_type = T;
	using value_type = std::remove_pointer_t<T>;
	using type = value_type;
	static constexpr bool is_member = false;
};

template <typename T, typename Class> struct VariableTraits<T Class::*>
{
	using pointer_type = T Class::*;
	using value_type = T;
	using type = value_type;
	using class_type = Class;
	static constexpr bool is_member = true;
};

// template <auto V> using pointer_type_of = decltype(V);

} // namespace details

template <auto V>
	requires details::AnyVariablePointer<decltype(V)>
using variable_traits = details::VariableTraits<decltype(V)>;

template <typename T>
	requires details::AnyVariablePointer<T>
using variable_traits_t = details::VariableTraits<T>;

template <typename T>
constexpr bool is_plain_variable_pointer_v = details::PlainVariablePointer<T>;

template <typename T>
constexpr bool is_member_variable_pointer_v = details::MemberVariablePointer<T>;
} // namespace mirror