#include <iostream>
#include <cstdlib>

using namespace std;

int main()
{
    int n;
    double a[20];

    cout << "请输入数组元素的个数n(n<=20)：";
    cin >> n;

    cout << "请升序输入" << n << "个浮点数：" << endl;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    double mid;
    if (n % 2 == 1)
        mid = a[n / 2];                       //奇数个：正中间那个
    else
        mid = (a[n / 2 - 1] + a[n / 2]) / 2.0; //偶数个：中间两个的平均

    cout << "数组的中位数为：" << mid << endl;

    system("pause");
    return 0;
}
