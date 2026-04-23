#include "mirror/function_traits.hpp"

using namespace mirror;

int func(char);

struct Foo
{
	int method(char);
	char method2(float) const;
};

static_assert(std::is_same_v<function_traits<&func>::return_type, int>);
static_assert(std::is_same_v<function_traits<&func>::type, int (*)(char)>);
static_assert(is_plain_function_pointer_v<decltype(&func)>);
static_assert(!is_member_function_pointer_v<decltype(&func)>);
static_assert(!function_traits<&func>::is_member);
static_assert(!function_traits<&func>::is_const);
static_assert(!function_traits<&func>::is_noexcept);
static_assert(function_traits<&func>::args == type_list<char>);

static_assert(std::is_same_v<function_traits<&Foo::method>::return_type, int>);
static_assert(
	std::is_same_v<function_traits<&Foo::method>::type, int (Foo::*)(char)>);
static_assert(!is_plain_function_pointer_v<decltype(&Foo::method)>);
static_assert(is_member_function_pointer_v<decltype(&Foo::method)>);
static_assert(std::is_same_v<function_traits<&Foo::method>::class_type, Foo>);
static_assert(function_traits<&Foo::method>::is_member);
static_assert(!function_traits<&Foo::method>::is_const);
static_assert(!function_traits<&func>::is_noexcept);
static_assert(function_traits<&func>::args == type_list<char>);

static_assert(std::is_same_v<function_traits<&Foo::method>::return_type, int>);
static_assert(std::is_same_v<function_traits<&Foo::method2>::type,
							 char (Foo::*)(float) const>);
static_assert(!is_plain_function_pointer_v<decltype(&Foo::method2)>);
static_assert(is_member_function_pointer_v<decltype(&Foo::method2)>);
static_assert(std::is_same_v<function_traits<&Foo::method2>::class_type, Foo>);
static_assert(function_traits<&Foo::method2>::is_member);
static_assert(function_traits<&Foo::method2>::is_const);
static_assert(!function_traits<&Foo::method2>::is_noexcept);
static_assert(function_traits<&Foo::method2>::args == type_list<float>);