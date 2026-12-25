#include <iostream>
#include <cmath>
#include <random>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <cstdio>    // getchar
//计算对了几个
using namespace std;
//实现随机int
int randInt(int a, int b) {
    return a + rand() % (b - a + 1);
}

//输入数字（可以连着输入）
void input(int *g){
    int count = 0;
    while(count < 7){
        int c = getchar();
        if(c == EOF) return;
        if (c >= '1' && c <= '7') {        // 只收 1~7 的数字字符
            *(g+count) = c - '0';
            count++;
        }
    }
}

//判断对了几个+第几次
void judge(int right[],int n){
    int guess[7]={};
    int*p=guess;
    input(p);
    int correct = 0;
    for(int i=0;i<7;i++){
        if(right[i]==guess[i]){
            correct += 1;
        }
    }

    if(correct == 7){ cout<<"nb very good";}
    else{
        cout<<"try "<<n<<" times and have "<<correct<<" numbers"<<endl;
    cout<<"                                              "<<endl;
    cout<<"=============================================="<<endl;

    cout << "please input 7 numbers" << endl;
    }
}

int main(){
    srand(time(0));
    int correct[7];
    bool used[8] = {false};   // used[1]~used[7] 记录号码有没有被用过

    for(int i=0;i<7;i++){
        int x = randInt(1,7);
        while(used[x]){          // 抽到重复的号码就重抽
            x = randInt(1,7);
        }
        used[x] = true;          // 标记号码 x 已经用过
        correct[i] = x;          // 把号码 x 放到第 i 个位置
    }
    int n=1;
    cout << "please input 7 numbers" << endl;
    for(int j=0;j<20;j++){
        
        judge(correct,n);
        n++;
    }
}