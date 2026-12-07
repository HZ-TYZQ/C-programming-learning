#include<iostream>
#include<cstdlib>
using namespace std;

int main()
{
	int n;
	int a[20];
	cout << "请输入数组元素的个数（n<=20）：";
	cin >> n;

	cout << "请输入" << n << "个数组元素：" << endl;
	for (int i = 0; i < n; i++)
		cin >> a[i];

	int maxv = a[0];                //打擂台找最大的
	for (int i = 1; i < n; i++)
	{
		if (a[i] > maxv)
			maxv = a[i];
	}

	int pos = -1;
	for (int i = n - 1; i >= 0; i--)        //从后往前找，第一个就是最后那个
	{
		if (a[i] == maxv)
		{
			pos = i;
			break;
		}
	}

	for (int i = pos; i < n - 1; i++)       //后面的往前挪一格
		a[i] = a[i + 1];
	n--;

	cout << "删除最大元素之后的数组为：" << endl;
	for (int i = 0; i < n; i++)
		cout << a[i] << " ";
	cout << endl;

	system("pause");
	return 0;
}
