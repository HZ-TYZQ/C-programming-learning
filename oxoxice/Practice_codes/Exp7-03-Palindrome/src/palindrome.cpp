#include<iostream>
#include<cstdlib>
using namespace std;

int main()
{
	int n;
	int a[10];
	cout << "请输入一个正整数(不超过10位)：" << endl;
	cin >> n;

	int len = 0;
	for (int t = n; t > 0; t = t / 10)      //从低位一位一位取出来
	{
		a[len] = t % 10;
		len++;
	}

	bool ok = true;
	for (int j = 0; j < len / 2; j++)       //首尾对着比
	{
		if (a[j] != a[len - 1 - j])
		{
			ok = false;                     //有一对不一样就不是回文
			break;
		}
	}

	if (ok)
		cout << "输入的正整数是回文数！" << endl;
	else
		cout << "输入的正整数不是回文数！" << endl;

	system("pause");
	return 0;
}
