
/*8【编程】已知有5元、10元、20元面值的货币，统计构成m（键盘输入大于20）元有多少种组合方式，并用表格方式输出每种组合方式，按样张格式保持数字对齐。
【特别提示】
  （1）使用已定义的变量；
  （2）输入输出格式严格按照样张所示。
*/
#include <iostream>
#include <iomanip> 
using namespace std;
int main()
{
        int m;         //用于存放总钱数
        int count = 0;   //用于存放组合方式的数量
        int i,j,k;       //用于分别存放5元、10元、20元的数量
        cout << "请输入一个大于20的整数m：";
        cin >> m;
        cout << left<<setw(5) <<"编号" << setw(5) << "20元"<< setw(5) << "10元"<< setw(5) << "5元"<<endl; 

/**********Program**********/
		 for(i=0; i<=m/20; i++)
            for(j=0; j<=(m-20*i)/10; j++)
                for(k=0; k<=(m-20*i-10*j)/5; k++)
                {
                    if(20*i + 10*j + 5*k == m)
                    {
                        count++;
                        cout << left << setw(5) << count
                             << setw(5) << i
                             << setw(5) << j
                             << setw(5) << k << endl;
                    }
                }


/**********  End  **********/
        cout << "用5元、10元和20元组成" << m << "元共有 " << count << " 种方法" << endl;
        return 0;
}
