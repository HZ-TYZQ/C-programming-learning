#include<iostream>
#include<iomanip>
#include<cstdlib>
using namespace std;

double count(double loss[], int n)      //求平均，题目要求函数名就叫count
{
	double sum = 0;
	for (int i = 0; i < n; i++)
		sum = sum + loss[i];
	return sum / n;
}

int main()
{
	int n;
	double loss[40];
	cout << "请输入训练轮次n(n<=40)：";
	cin >> n;

	cout << "请依次输入每轮的损失值：" << endl;
	for (int i = 0; i < n; i++)
		cin >> loss[i];

	cout << fixed << setprecision(2);
	cout << "训练损失平均值为" << count(loss, n) << endl;

	system("pause");
	return 0;
}
