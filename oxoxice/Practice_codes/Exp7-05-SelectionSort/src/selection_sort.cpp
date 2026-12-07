#include<iostream>
#include<cstdlib>
using namespace std;

int main()
{
	int n;
	int a[20];
	cout << "请输入数组元素的个数（n<=20）：";
	cin >> n;

	cout << "请输入" << n << "个待排序的数：" << endl;
	for (int i = 0; i < n; i++)
		cin >> a[i];

	//选择排序，每趟挑一个最大的放到前面
	int k, t;
	for (int i = 0; i < n - 1; i++)
	{
		k = i;
		for (int j = i + 1; j < n; j++)
		{
			if (a[j] > a[k])
				k = j;
		}
		if (k != i)                 //一趟最多换一次
		{
			t = a[i];
			a[i] = a[k];
			a[k] = t;
		}
	}

	cout << "排序后的结果为：" << endl;
	for (int i = 0; i < n; i++)
		cout << a[i] << " ";
	cout << endl;

	system("pause");
	return 0;
}
