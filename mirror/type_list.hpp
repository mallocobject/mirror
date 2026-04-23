#pragma once

#include <cstddef>
#include <type_traits>
namespace mirror
{

template <typename T> struct TypeConst
{
	using type = T;

	template <typename U> consteval bool operator==(TypeConst<U>) const noexcept
	{
		return std::is_same_v<T, U>;
	}
};

template <typename... Ts> struct TypeList;

template <typename... Ts> struct TypeList<TypeConst<Ts>...>
{
	using type = TypeList;

	static constexpr bool is_type_const_v = true;

	static constexpr size_t size = sizeof...(Ts);

	template <typename... Us>
	consteval bool operator==(TypeList<TypeConst<Us>...>) const noexcept
	{
		if constexpr (sizeof...(Ts) != sizeof...(Us))
		{
			return false;
		}
		else
		{
			return ((std::is_same_v<Ts, Us>) && ...);
		}
	}
};
template <typename T>
concept TL = requires {
	typename T::type;
	requires T::is_type_const_v;
};

template <typename T> inline constexpr TypeConst<T> _t{};
template <auto V> inline constexpr auto _v = std::bool_constant<V>::value;

template <typename... Ts>
inline constexpr auto type_list = TypeList<TypeConst<Ts>...>{};

namespace details
{
// pipe
template <typename Fn> struct PipeAdapter : private Fn
{
	consteval PipeAdapter(Fn)
	{
	}

	template <typename... Args>
		requires std::is_invocable_v<Fn, TypeList<>, Args...>
	consteval auto operator()(Args... args) const
	{
		return [=, this]<TL In>(In in) consteval
		{ return static_cast<const Fn&>(*this)(in, args...); };
	}

	using Fn::operator();
};

template <TL In, typename Adapter>
consteval auto operator|(In in, Adapter adapter)
{
	return adapter(in);
}

// append
inline constexpr auto append_impl =
	[]<typename... Ts, typename... Us>(
		TypeList<TypeConst<Ts>...>,
		TypeConst<Us>...) -> TypeList<TypeConst<Ts>..., TypeConst<Us>...>
{ return {}; };

// prepend
inline constexpr auto prepend_impl =
	[]<typename... Ts, typename... Us>(
		TypeList<TypeConst<Ts>...>,
		TypeConst<Us>...) -> TypeList<TypeConst<Us>..., TypeConst<Ts>...>
{ return {}; };

// filter
template <TL In, typename P, TL Out = TypeList<>> struct Filter
{
	using type = Out;
};

template <typename P, TL Out, typename U, typename... Ts>
struct Filter<TypeList<U, Ts...>, P, Out>
{
	using type = typename Filter<
		TypeList<Ts...>, P,
		std::conditional_t<P{}(U{}), decltype(append_impl(Out{}, U{})),
						   Out>>::type;
};

inline constexpr auto filter_impl =
	[]<typename P, TL In>(In, P) -> Filter<In, P>::type { return {}; };

// transform
inline constexpr auto transform_impl =
	[]<typename F, typename... Ts>(
		TypeList<Ts...>, F) -> TypeList<std::invoke_result_t<F, Ts>...>
{ return {}; };

// unique
template <TL In, TL Out = TypeList<>> struct Unique
{
	using type = Out;
};

template <typename U, typename... Ts, typename... Us>
struct Unique<TypeList<U, Ts...>, TypeList<Us...>>
{
	using type = typename std::conditional_t<
		(false || ... || std::is_same_v<typename U::type, typename Us::type>),
		Unique<TypeList<Ts...>, TypeList<Us...>>,
		Unique<TypeList<Ts...>, TypeList<Us..., U>>>::type;
};

inline constexpr auto unique_impl = []<TL In>(In) -> Unique<In>::type
{ return {}; };

// convert_to
template <typename From, template <typename...> typename To> struct ConvertTo;

template <template <typename...> typename To, typename... Ts>
struct ConvertTo<TypeList<TypeConst<Ts>...>, To>
{
	using type = To<Ts...>;
};

template <template <typename...> typename From, typename... Ts>
struct ConvertTo<From<Ts...>, TypeList>
{
	using type = TypeList<TypeConst<Ts>...>;
};

template <template <typename...> typename To>
inline constexpr auto convert_to_impl =
	[]<typename From>(From) -> ConvertTo<From, To>::type { return {}; };

// element
template <typename, size_t> struct ElementAt;

template <typename U, typename... Ts, size_t N>
struct ElementAt<TypeList<U, Ts...>, N>
{
	using type = ElementAt<TypeList<Ts...>, N - 1>::type;
};

template <typename U, typename... Ts> struct ElementAt<TypeList<U, Ts...>, 0>
{
	using type = U;
};

template <int N>
inline constexpr auto element_at_impl = []<TL In>(In)
{
	constexpr auto sz = In::size;
	constexpr int actual_index = (N >= 0) ? N : static_cast<int>(sz) + N;
	if constexpr (actual_index >= 0 && actual_index < static_cast<int>(sz))
	{
		return typename ElementAt<In, actual_index>::type{};
	}
};
} // namespace details

inline constexpr auto append = details::PipeAdapter(details::append_impl);
inline constexpr auto prepend = details::PipeAdapter(details::prepend_impl);
inline constexpr auto transform = details::PipeAdapter(details::transform_impl);
inline constexpr auto filter = details::PipeAdapter(details::filter_impl);
inline constexpr auto unique = details::PipeAdapter(details::unique_impl);
template <template <typename...> typename To>
inline constexpr auto convert_to =
	details::PipeAdapter(details::convert_to_impl<To>);
template <int N>
inline constexpr auto element_at =
	details::PipeAdapter(details::element_at_impl<N>);

} // namespace mirror