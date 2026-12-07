#include<iostream>
#include<iomanip>
#include<cstdlib>
#include<ctime>
using namespace std;

int main()
{
	int n;
	int a[50];
	cout << "请输入AI预测样本数量(<=50)：";
	cin >> n;

	srand(time(0));                 //随机数种子
	for (int i = 0; i < n; i++)
		a[i] = rand() % 96 + 5;     //5到100

	cout << "AI样本置信度：" << endl;
	for (int i = 0; i < n; i++)
	{
		cout << setw(5) << a[i];
		if ((i + 1) % 5 == 0 || i == n - 1)     //一行五个
			cout << endl;
	}

	int good = 0, bad = 0, sum1 = 0, sum2 = 0;
	for (int i = 0; i < n; i++)
	{
		if (a[i] >= 60)
		{
			sum1 = sum1 + a[i];
			good++;
		}
		else
		{
			sum2 = sum2 + a[i];
			bad++;
		}
	}

	cout << fixed << setprecision(2);   //保留两位小数

	cout << "可信样本" << good << "个，平均分";
	if (good > 0)
		cout << sum1 * 1.0 / good << endl;
	else
		cout << "0.00" << endl;         //一个都没有就输0，直接除会出错

	cout << "不可信样本" << bad << "个，平均分";
	if (bad > 0)
		cout << sum2 * 1.0 / bad << endl;
	else
		cout << "0.00" << endl;

	system("pause");
	return 0;
}
