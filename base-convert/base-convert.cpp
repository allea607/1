// base_convert_demo.cpp
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// 数值转字符 0~15 -> 0,1...A,B...F
char toChar(int val)
{
    if (val < 10) return '0' + val;
    else return 'A' + (val - 10);
}

// 字符转数值 0~9,A~F,a~f -> 0~15
int toValue(char c)
{
    c = toupper(c);
    if (c >= '0' && c <= '9') return c - '0';
    else return c - 'A' + 10;
}

// 十进制整数转目标进制，输出转换步骤
string decToBase(long long num, int base)
{
    if (base < 2 || base > 16)
    {
        cout << "【错误】进制范围只能是 2 ~ 16\n";
        return "";
    }
    if (num == 0)
    {
        cout << "商 = 0，结束\n";
        return "0";
    }
    string res;
    cout << "\n===== 十进制 " << num << " 转 " << base << " 进制（除基取余）=====\n";
    long long n = num;
    while (n != 0)
    {
        long long q = n / base;
        int r = n % base;
        cout << n << " ÷ " << base << " = " << q << "  余数：" << toChar(r) << "\n";
        res += toChar(r);
        n = q;
    }
    reverse(res.begin(), res.end());
    cout << "反向拼接余数，结果：" << res << "\n";
    return res;
}

// 任意进制字符串转十进制，输出按权展开步骤
long long baseToDec(const string &s, int base)
{
    if (base < 2 || base > 16)
    {
        cout << "【错误】进制范围只能是 2 ~ 16\n";
        return -1;
    }
    long long ans = 0;
    int len = s.size();
    cout << "\n===== " << base << " 进制 " << s << " 转十进制（按权展开）=====\n";
    for (int i = 0; i < len; ++i)
    {
        char ch = s[i];
        int v = toValue(ch);
        int power = len - i - 1;
        ans += v * pow(base, power);
        cout << ch << " * " << base << "^" << power;
        if (i != len - 1) cout << " + ";
    }
    cout << "\n计算结果 = " << ans << "\n";
    return ans;
}

int main()
{
    int op;
    cout << "===== 进制转换步骤演示器 =====\n";
    cout << "1. 十进制整数 -> 目标进制（2~16）\n";
    cout << "2. 任意进制（2~16）-> 十进制\n";
    cout << "请选择功能：";
    cin >> op;

    if (op == 1)
    {
        long long num;
        int b;
        cout << "输入十进制整数：";
        cin >> num;
        cout << "输入目标进制(2~16)：";
        cin >> b;
        decToBase(num, b);
    }
    else if (op == 2)
    {
        string s;
        int b;
        cout << "输入进制数字串（如 1A3）：";
        cin >> s;
        cout << "输入它对应的进制(2~16)：";
        cin >> b;
        baseToDec(s, b);
    }
    else
    {
        cout << "无效选项\n";
    }
    return 0;
}
