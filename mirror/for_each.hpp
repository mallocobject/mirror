#pragma once

#define __VA_NARGS_IMPL(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12,     \
						_13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, \
						_24, _25, _26, _27, _28, _29, _30, _31, _32, N, ...)   \
	N
#define __VA_NARGS(...)                                                        \
	__VA_NARGS_IMPL(__VA_ARGS__, 32, 31, 30, 29, 28, 27, 26, 25, 24, 23, 22,   \
					21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7,   \
					6, 5, 4, 3, 2, 1)

#define __FOR_EACH_1(macro, Class, x) macro(Class, x)
#define __FOR_EACH_2(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_1(macro, Class, __VA_ARGS__)
#define __FOR_EACH_3(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_2(macro, Class, __VA_ARGS__)
#define __FOR_EACH_4(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_3(macro, Class, __VA_ARGS__)
#define __FOR_EACH_5(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_4(macro, Class, __VA_ARGS__)
#define __FOR_EACH_6(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_5(macro, Class, __VA_ARGS__)
#define __FOR_EACH_7(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_6(macro, Class, __VA_ARGS__)
#define __FOR_EACH_8(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_7(macro, Class, __VA_ARGS__)
#define __FOR_EACH_9(macro, Class, x, ...)                                     \
	macro(Class, x), __FOR_EACH_8(macro, Class, __VA_ARGS__)
#define __FOR_EACH_10(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_9(macro, Class, __VA_ARGS__)
#define __FOR_EACH_11(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_10(macro, Class, __VA_ARGS__)
#define __FOR_EACH_12(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_11(macro, Class, __VA_ARGS__)
#define __FOR_EACH_13(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_12(macro, Class, __VA_ARGS__)
#define __FOR_EACH_14(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_13(macro, Class, __VA_ARGS__)
#define __FOR_EACH_15(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_14(macro, Class, __VA_ARGS__)
#define __FOR_EACH_16(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_15(macro, Class, __VA_ARGS__)
#define __FOR_EACH_17(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_16(macro, Class, __VA_ARGS__)
#define __FOR_EACH_18(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_17(macro, Class, __VA_ARGS__)
#define __FOR_EACH_19(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_18(macro, Class, __VA_ARGS__)
#define __FOR_EACH_20(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_19(macro, Class, __VA_ARGS__)
#define __FOR_EACH_21(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_20(macro, Class, __VA_ARGS__)
#define __FOR_EACH_22(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_21(macro, Class, __VA_ARGS__)
#define __FOR_EACH_23(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_22(macro, Class, __VA_ARGS__)
#define __FOR_EACH_24(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_23(macro, Class, __VA_ARGS__)
#define __FOR_EACH_25(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_24(macro, Class, __VA_ARGS__)
#define __FOR_EACH_26(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_25(macro, Class, __VA_ARGS__)
#define __FOR_EACH_27(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_26(macro, Class, __VA_ARGS__)
#define __FOR_EACH_28(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_27(macro, Class, __VA_ARGS__)
#define __FOR_EACH_29(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_28(macro, Class, __VA_ARGS__)
#define __FOR_EACH_30(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_29(macro, Class, __VA_ARGS__)
#define __FOR_EACH_31(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_30(macro, Class, __VA_ARGS__)
#define __FOR_EACH_32(macro, Class, x, ...)                                    \
	macro(Class, x), __FOR_EACH_31(macro, Class, __VA_ARGS__)

#define __FOR_EACH_N(N, macro, Class, ...)                                     \
	__FOR_EACH_##N(macro, Class, __VA_ARGS__)
#define __FOR_EACH_EXPAND(N, macro, Class, ...)                                \
	__FOR_EACH_N(N, macro, Class, __VA_ARGS__)
#define __FOR_EACH(macro, Class, ...)                                          \
	__FOR_EACH_EXPAND(__VA_NARGS(__VA_ARGS__), macro, Class, __VA_ARGS__)
