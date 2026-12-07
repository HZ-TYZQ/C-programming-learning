
/*7【编程】绘制一个空心菱形，行数从键盘输入。
【特别提示】
  （1）使用已定义的变量。
  （2）输入输出格式严格按照样张所示。
*/
#include <iostream>
using namespace std;
int main() 
{
   int n;   //存放菱形的行数
   int i;   //用作外层循环的控制变量
   int j;    //用作内层循环的控制变量
   cout<<"请输入菱形的行数n："<< endl;
   cin>>n;

/**********Program**********/
      for(i=1; i<=n; i++)
   {
      for(j=1; j<=n-i; j++)
         cout<<" ";
      cout<<"*";
      if(i>1)
      {
         for(j=1; j<=2*i-3; j++)
            cout<<" ";
         cout<<"*";
      }
      cout<<endl;
   }

   for(i=n-1; i>=1; i--)
   {
      for(j=1; j<=n-i; j++)
         cout<<" ";
      cout<<"*";
      if(i>1)
      {
         for(j=1; j<=2*i-3; j++)
            cout<<" ";
         cout<<"*";
      }
      cout<<endl;
   }


/**********  End  **********/
   return 0;
}
