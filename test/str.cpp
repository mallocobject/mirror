#include "mirror/str.hpp"
#include <cassert>
#include <iostream>

using namespace mirror;

template <typename, typename> struct Cmp;

int main()
{
	constexpr auto str = STR("hello");
	std::cout << str.data() << std::endl;
}