#include<iostream>
#include<iomanip>
#include<cstdlib>
#include<ctime>
using namespace std;

int main()
{
	int n;
	int a[50];
	cout << "请输入一维数组元素的个数n(n<=50)：";
	cin >> n;

	srand(time(0));
	for (int i = 0; i < n; i++)
		a[i] = rand() % 80 + 20;        //20到99

	cout << "删除偶数之前的一维数组：" << endl;
	for (int i = 0; i < n; i++)
	{
		cout << setw(4) << a[i];
		if ((i + 1) % 8 == 0 || i == n - 1)     //一行八个
			cout << endl;
	}

	//奇数往前搬，j最后就是新长度
	int j = 0;
	for (int i = 0; i < n; i++)
	{
		if (a[i] % 2 != 0)
			a[j++] = a[i];
	}

	cout << "删除偶数之后的一维数组：" << endl;
	for (int i = 0; i < j; i++)
	{
		cout << setw(4) << a[i];
		if ((i + 1) % 8 == 0 || i == j - 1)
			cout << endl;
	}

	system("pause");
	return 0;
}
