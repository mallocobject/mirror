print("#define __FOR_EACH_1(macro, Class, x) macro(Class, x)")
for i in range(2, 33):
    print(
        f"#define __FOR_EACH_{i}(macro, Class, x, ...) macro(Class, x) , __FOR_EACH_{i-1}(macro, Class, __VA_ARGS__)"
    )
