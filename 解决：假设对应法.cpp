#include <iostream>
using namespace std;

int cnt = 0;       // 计数，记录当前是第几组
bool used[8] = {false}; // 标记数字 1~7 是否被使用
int temp[7];       // 临时保存正在构造的一组排列

struct Try
{
    int arr[7] = {0};
    bool right = true;
};

//对象：ans
Try ans[5040];


//出全排序
void dfs(int pos)
{
    if (pos == 7)       // 7 个格子都填满了
    {
        for (int j = 0; j < 7; j++)
        {
             ans[cnt].arr[j] = temp[j];
        }
        cnt++;
        return;
    }
    for (int num = 1; num <= 7; num++)  // 挨个试
    {
        if (!used[num])                 // 这个数字还没被用过
        {
            used[num] = true;           // 占用它
            temp[pos] = num;            // 放进当前格子
            dfs(pos + 1);               // 去填下一个格子
            used[num] = false;          // 回来之后放回去（回溯）
        }
    }
}

//可以连着输入七个数字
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
int judge(int right[]){
    int guess[7]={};
    int*p=guess;
    input(p);
    int correct = 0;
    for(int i=0;i<7;i++){
        if(right[i]==guess[i]){
            correct += 1;
        }
    }
    return correct;

}

//判断是否一样
bool parallel(Try all[],int gue[],int i,int n){
    int count = 0;
    for(int j=0;j<7;j++){
        if(all[i].arr[j] == gue[j])
            count++;
    }
    if (count==n) return true;
    else return false;
}

//输入数字和对几个后，删去所有不符合条件的
void The_Great_Purge(Try all[]){
    int guess[7]={};
    int*p=guess;
    input(p);       //判断对了几个
    int n;
    cout<<"please type the number of those digits"<<endl;
    cin>>n;
    cout<<"                                      "<<endl;
    for(int i=0;i<5040;i++){
        if (!all[i].right)
            continue;   // 已经排除的，不再参与比较
        if(parallel(all,guess,i,n))
            all[i].right = true;
        else all[i].right = false;
    }

}

//计算还剩下多少种可能性
int remain(Try arr[]){
    int count=0;
    for(int i=0;i<5040;i++){
        if(arr[i].right)
            count++;
    }
    return count;
}

//输出数字
void pot(Try arr[],int i){
    for(int j=0;j<7;j++)
        cout<<arr[i].arr[j];
}

//可能性小于10种后 输出所有可能
void showcase1(Try arr[]){
    int count=1;
    if(remain(arr)<=10){
        cout<<"potential answers: ";
        for(int i=0;i<5040;i++){
            if(arr[i].right){
                cout<<count<<":";
                count++;
                pot(arr,i);
                cout<<",";
            }
        }
    } 
}

void showcase2(Try arr[]){
    int count=1;
    if(remain(arr)>10){
        cout<<"potential answers: ";
        for(int i=0;i<5040;i++){
            if(count>=4) break;
            if(arr[i].right){
                cout<<count<<":";
                count++;
                pot(arr,i);
                cout<<",";
            }
        }
    } 
}



int main(){
    
    dfs(0);
    for(int i=0;i<20;i++){
        cout<<"please type your numbers"<<endl;
        cout<<"eg:1234567"<<endl;
        The_Great_Purge(ans);
        cout<<remain(ans)<<"posibilitis remain"<<endl;
        showcase1(ans);
        showcase2(ans);


        cout<<"                                     "<<endl;
        cout<<"====================================="<<endl;
        
    }

    cout<<"good job!you win"<<endl;

}