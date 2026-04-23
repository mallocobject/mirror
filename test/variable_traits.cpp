#include "mirror/variable_traits.hpp"
#include <type_traits>

using namespace mirror;

int a = 10;

struct Foo
{
	int b = 13;
	const int c = 6;
};

static_assert(is_plain_variable_pointer_v<decltype(&a)>);
static_assert(std::is_same_v<variable_traits<&a>::type, int>);
static_assert(std::is_same_v<variable_traits_t<decltype(&a)>::type, int>);
static_assert(std::is_same_v<variable_traits<&a>::pointer_type, int*>);

static_assert(is_member_variable_pointer_v<decltype(&Foo::b)>);
static_assert(std::is_same_v<variable_traits<&Foo::b>::type, int>);
static_assert(
	std::is_same_v<variable_traits<&Foo::b>::pointer_type, int Foo::*>);
static_assert(std::is_same_v<variable_traits<&Foo::b>::class_type, Foo>);

static_assert(std::is_same_v<variable_traits<&Foo::c>::type, const int>);
static_assert(is_member_variable_pointer_v<decltype(&Foo::c)>);