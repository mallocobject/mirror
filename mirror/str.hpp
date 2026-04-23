#pragma once

#include <cstddef>
#include <string_view>
namespace mirror
{
namespace details
{
template <char... Chars> struct Str
{
	std::string_view data() const noexcept
	{
		return std::string_view(value, size);
	}

	static constexpr size_t size = sizeof...(Chars);

	static constexpr char value[]{Chars..., 0};
};

template <typename T, size_t... Is>
	requires requires { T::value(); }
consteval decltype(auto) prepare_impl(T t, std::index_sequence<Is...>)
{
	return Str<t.value()[Is]...>{};
}

template <typename T> consteval auto prepare(T t)
{
	return prepare_impl(t, std::make_index_sequence<sizeof(t.value()) - 1>{});
}
} // namespace details

#define STR(s)                                                                 \
	(::mirror::details::prepare(                                               \
		[]                                                                     \
		{                                                                      \
			struct tmp                                                         \
			{                                                                  \
				static consteval decltype(auto) value() noexcept               \
				{                                                              \
					return s;                                                  \
				}                                                              \
			};                                                                 \
			return tmp{};                                                      \
		}()))

} // namespace mirror