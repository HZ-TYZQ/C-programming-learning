#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    int n;
    int a[50];

    cout << "请输入AI预测样本数量(<=50)：";
    cin >> n;

    srand(time(0));
    for (int i = 0; i < n; i++)
        a[i] = rand() % 96 + 5;      //5~100

    cout << "AI样本置信度：" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(5) << a[i];
        if ((i + 1) % 5 == 0 || i == n - 1)   //每行5个
            cout << endl;
    }

    int good = 0, bad = 0, sumGood = 0, sumBad = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] >= 60)
        {
            sumGood += a[i];
            good++;
        }
        else
        {
            sumBad += a[i];
            bad++;
        }
    }

    cout << fixed << setprecision(2);

    cout << "可信样本" << good << "个，平均分";
    if (good > 0)  cout << sumGood * 1.0 / good << endl;   //防止个数为0时除零
    else           cout << "0.00" << endl;

    cout << "不可信样本" << bad << "个，平均分";
    if (bad > 0)   cout << sumBad * 1.0 / bad << endl;
    else           cout << "0.00" << endl;

    system("pause");
    return 0;
}
