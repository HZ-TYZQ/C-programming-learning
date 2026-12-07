#include<iostream>
#include<iomanip>
#include<cstdlib>
using namespace std;

void sort(int a[], int n)           //冒泡，降序
{
	int t;
	for (int i = 0; i < n - 1; i++)             //共n-1趟
	{
		for (int j = 0; j < n - 1 - i; j++)     //每趟比到n-1-i
		{
			if (a[j] < a[j + 1])                //前面比后面小就换
			{
				t = a[j];
				a[j] = a[j + 1];
				a[j + 1] = t;
			}
		}
	}
}

int main()
{
	int n;
	int a[40];
	cout << "请输入数组的实际长度(<=40)：";
	cin >> n;

	cout << "请输入待排序的数：" << endl;
	for (int i = 0; i < n; i++)
		cin >> a[i];

	sort(a, n);

	cout << "排序后的结果为：" << endl;
	for (int i = 0; i < n; i++)
		cout << setw(4) << a[i];
	cout << endl;

	system("pause");
	return 0;
}
