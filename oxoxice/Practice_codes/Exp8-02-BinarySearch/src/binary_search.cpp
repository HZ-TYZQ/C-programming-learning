#include<iostream>
#include<cstdlib>
using namespace std;

int main()
{
	int n;
	int a[50];
	cout << "==== 简易AI知识库检索系统（折半查找） ====" << endl;
	cout << "请输入整数个数(<=50)：";
	cin >> n;

	cout << "请按降序输入" << n << "个整数存入AI知识库：" << endl;
	for (int i = 0; i < n; i++)
		cin >> a[i];

	int key;
	cout << "请输入待检索的特征值：";
	cin >> key;

	int bot = 0, top = n - 1, mid = 0, cnt = 0;
	bool found = false;
	while (bot <= top)
	{
		cnt++;                      //循环一次就是比了一次
		mid = (bot + top) / 2;
		if (a[mid] == key)
		{
			found = true;
			break;
		}
		else if (a[mid] < key)      //降序，中间比目标小说明目标在左边
			top = mid - 1;
		else
			bot = mid + 1;
	}

	if (found)
		cout << "检索成功！该特征值位于知识库中第" << mid + 1 << "个" << endl;
	else
		cout << "检索失败！知识库中无该特征值" << endl;

	cout << "本次检索一共比较" << cnt << "次" << endl;

	system("pause");
	return 0;
}
