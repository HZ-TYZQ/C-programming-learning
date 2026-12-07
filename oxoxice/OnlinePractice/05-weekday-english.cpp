
/*6【编程】
从键盘输入一个1～7之间的整数，数字与星期的对应规则：1代表星期天，2代表星期一，3代表星期二，4代表星期三，5代表星期四，6代表星期五，7代表星期六。
若输入数字不在1～7范围内，输出错误提示：Error。
输出星期对应的英文名称，格式要求：英文单词首字母大写，末尾换行，例如：Monday\n。  
要求：
  （1）多路分支结构使用switch语句实现；
  （2）仅可使用题目已定义变量，不允许额外定义新变量；
  （3）输入输出格式严格参照样张。

*/
#include <iostream>
#include<iomanip>
using namespace std;
int main()
{
   int num;
   cout<<"Please input a single numeral(1-7): ";
   cin>>num;
   switch (num)

/**********Program**********/
   {
	case 1:
		cout<<"Sunday"<<endl;
		break;
   case 2:
		cout<<"Monday"<<endl;
		break;
   case 3:
		cout<<"Tuesday"<<endl;
		break;
   case 4:
		cout<<"Wednesday"<<endl;
		break;
   case 5:
		cout<<"Thursday"<<endl;
		break;
   case 6:
		cout<<"Friday"<<endl;
		break;
	case 7:
		cout<<"Saturday"<<endl;
		break;
	default:
		cout<<"Error"<<endl;
		break;
   }
/**********  End  **********/
   return 0;
}

