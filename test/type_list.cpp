#include "mirror/type_list.hpp"
#include <tuple>
#include <type_traits>
#include <variant>

using namespace mirror;
using namespace mirror::details;

template <typename T> struct Debug;

static_assert(std::is_same_v<decltype(_t<char>)::type, char>);
static_assert(_t<int> == _t<int>);
static_assert(_t<int> != _t<char>);

static_assert(TL<TypeList<TypeConst<int>, TypeConst<char>>>);

static_assert(append_impl(type_list<int, char, long, double>, _t<float>) ==
			  type_list<int, char, long, double, float>);

static_assert(prepend_impl(type_list<int, char, long, double>, _t<float>) ==
			  type_list<float, int, char, long, double>);

static_assert(filter_impl(type_list<int, char, double, float>,
						  []<typename T>(TypeConst<T>) -> bool
						  { return sizeof(T) < 4; }) == type_list<char>);

static_assert(filter_impl(type_list<int, char, double, float>,
						  []<typename T>(TypeConst<T>) -> bool
						  { return sizeof(T) > 16; }) == type_list<>);

static_assert(transform_impl(type_list<int, char, double, float>,
							 []<typename T>(TypeConst<T>) {
								 return _t<std::add_pointer_t<T>>;
							 }) == type_list<int*, char*, double*, float*>);

static_assert(unique_impl(type_list<int, char, double, float, char>) ==
			  type_list<int, char, double, float>);

static_assert(
	convert_to_impl<std::tuple>(type_list<int, char, double, float, char>) ==
	std::tuple<int, char, double, float, char>{});

inline constexpr auto list =
	type_list<int, char, long, char, short, float, double>;

static_assert((list |
			   filter([]<typename T>(TypeConst<T>) { return sizeof(T) < 4; }) |
			   transform([]<typename T>(TypeConst<T>)
						 { return _t<std::add_pointer_t<T>>; }) |
			   unique() | convert_to<std::tuple>()) ==
			  std::tuple<char*, short*>{});

static_assert((list | element_at<-2>()) == _t<float>);

static_assert(convert_to<std::tuple>(
				  type_list<int, char, long, char, short, float, double>) ==
			  std::tuple<int, char, long, char, short, float, double>{});

static_assert(convert_to<std::variant>(
				  type_list<int, char, long, char, short, float, double>) ==
			  std::variant<int, char, long, char, short, float, double>{});

static_assert(convert_to<TypeList>(
				  std::tuple<int, char, long, char, short, float, double>{}) ==
			  type_list<int, char, long, char, short, float, double>);