#include "mirror/field_traits.hpp"
#include <cassert>
#include <cstddef>
#include <iostream>
#include <tuple>
#include <utility>

using namespace mirror;

struct Player
{
	std::string name;
	int health;
	void speak(const std::string& msg)
	{
		std::cout << name << ": " << msg << "\n";
	}
};

REFLECT_AUTO(Player, name, health, speak)

template <typename T, size_t... Is>
void constexpr for_each_impl(const details::TypeDescriptor<T>& info,
							 std::index_sequence<Is...>)
{
	((std::cout << std::get<Is>(info.fields_tuple).name << '\n'), ...);
	// (std::get<Is>(info.fields_tuple).invoke(&f), ...);
}

template <typename T>
void constexpr for_each(const details::TypeDescriptor<T>& info)
{
	for_each_impl(info, std::make_index_sequence<
							std::tuple_size_v<decltype(info.fields_tuple)>>{});
}

int main()
{
	Player p{"Hero", 100};
	constexpr auto& info = _info<Player>;

	info.access<0>(p) = "Warrior";
	info.access<1>(p) = 80;

	std::apply([](auto&... f) { ((std::cout << f.name << "\n"), ...); },
			   info.fields_tuple);

	std::cout << info.access<0>(p) << std::endl;
	std::cout << info.access<1>(p) << std::endl;
	info.invoke<2>(p, "Hello!");
}