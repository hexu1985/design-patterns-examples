#include <iostream>
#include <vector>
#include <initializer_list>
#include <cstdlib>
#include <ctime>

using namespace std;

// Value<T> 基类
template <typename T> struct Value
{
    virtual operator T() const = 0;
};

// Const<T> 常量值代理
template <typename T> struct Const : Value<T>
{
    const T v;
    Const() : v{} {}
    Const(T v) : v{v} {}
    operator T() const override
    {
        return v;
    }
};

// OneOf<T> 随机值代理
template <typename T> struct OneOf : Value<T>
{
    vector<T> values;
    OneOf() : values{{T{}}} {} // :)
    OneOf(initializer_list<T> values) : values{values} {}
    operator T() const override
    {
        return values[rand() % values.size()];
    }
};

// 使用 Value<bool>& 参数的函数
void draw_ui(const Value<bool>& use_dark_theme)
{
    if (use_dark_theme)
        cout << "Using dark theme\n";
    else
        cout << "Using normal theme\n";
}

// 使用普通 bool 参数的函数
void draw_ui_normal(bool use_dark_theme)
{
    if (use_dark_theme)
        cout << "Using dark theme\n";
    else
        cout << "Using normal theme\n";
}

int main()
{
    srand(time(0));

    // 示例1：Const<int> 的使用
    const Const<int> life{42};
    cout << life / 2 << "\n"; // 21

    // 示例2：OneOf<int> 的使用
    OneOf<int> stuff{ 1, 3, 5 };
    cout << stuff << "\n"; // 将打印 1、3 或 5

    // 示例3：A/B 测试 - 使用 OneOf<bool>
    OneOf<bool> dark{true, false};
    draw_ui(dark);

    // 示例4：确定后替换为 Const<bool>
    Const<bool> dark_const{true};
    draw_ui(dark_const);

    // 示例5：普通函数调用方式
    OneOf<bool> dark2{true, false};
    draw_ui_normal(dark2);
    draw_ui_normal(true);

    return 0;
}
