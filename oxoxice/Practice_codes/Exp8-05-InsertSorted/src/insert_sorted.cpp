#include<iostream>
#include<cstdlib>
using namespace std;

int insert(int a[], int n, int x)       //把x插进去，返回的是第几个位置
{
	int j = n - 1;
	while (j >= 0 && a[j] < x)          //比x小的都往后挪一格
	{
		a[j + 1] = a[j];
		j--;
	}
	a[j + 1] = x;
	return j + 2;                       //下标是j+1，第几个还要再加1
}

int main()
{
	int n;
	int a[25];                          //要插两个数，开大一点
	cout << "请输入原数列的数据个数(<=20):";
	cin >> n;

	cout << "请按降序输入" << n << "个数:" << endl;
	for (int i = 0; i < n; i++)
		cin >> a[i];

	for (int k = 1; k <= 2; k++)        //题目要求插两个数
	{
		cout << "****************************************" << endl;

		int x;
		cout << "请输入欲插入的第" << k << "个数:";
		cin >> x;

		int pos = insert(a, n, x);
		n++;                            //插完长度加1

		cout << x << "插入在第" << pos << "个位置" << endl;
		cout << "插入第" << k << "个数后的数据序列为:" << endl;
		for (int i = 0; i < n; i++)
			cout << a[i] << " ";
		cout << endl;
	}

	system("pause");
	return 0;
}
