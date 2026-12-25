#include <iostream>
using namespace std;

int ans[120][5];   // 保存全部 120 组排列
int cnt = 0;       // 计数，记录当前是第几组
bool used[6] = {false}; // 标记数字 1~5 是否被使用
int temp[5];       // 临时保存正在构造的一组排列

// pos：当前要填的位置下标（0 ~ 4）
void dfs(int pos)
{
    if (pos == 5)
    {
        // 填满 5 个数，复制到结果数组
        for (int j = 0; j < 5; j++)
        {
            ans[cnt][j] = temp[j];
        }
        cnt++;
        return;
    }
    // 依次尝试 1、2、3、4、5
    for (int num = 1; num <= 5; num++)
    {
        if (!used[num])
        {
            used[num] = true;
            temp[pos] = num;
            dfs(pos + 1);
            used[num] = false; // 回溯，取消占用标记
        }
    }
}


int main()
{
    dfs(0);

    // 测试：输出前 10 组
    for (int i = 0; i < 120; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            cout << ans[i][j] << " ";
        }
        cout << endl;
    }
    cout << "sum" << cnt << endl;
    return 0;
}