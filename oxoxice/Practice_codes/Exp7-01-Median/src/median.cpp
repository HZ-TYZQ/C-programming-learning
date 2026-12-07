#include<iostream>
#include<cstdlib>
using namespace std;

int main()
{
	int n;
	double a[20];               //最多存20个
	cout << "请输入数组元素的个数n(n<=20)：";
	cin >> n;

	cout << "请升序输入" << n << "个浮点数：" << endl;
	for (int i = 0; i < n; i++)
		cin >> a[i];

	double mid;
	if (n % 2 == 1)                 //奇数个，正中间那个就是
		mid = a[n / 2];
	else                            //偶数个取中间两个求平均
		mid = (a[n / 2 - 1] + a[n / 2]) / 2.0;

	cout << "数组的中位数为：" << mid << endl;

	system("pause");
	return 0;
}
