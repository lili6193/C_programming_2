#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


const int MAX_STATE = 1 << 18;   // 每个钟有4种状态，9个钟共4^9=2^18种状态
const int op[9][5] =             
{
    {0, 1, 3, 4, -1},  // 1：ABDE
    {0, 1, 2, -1, -1}, // 2：ABC
    {1, 2, 4, 5, -1},  // 3：BCEF
    {0, 3, 6, -1, -1}, // 4：ADG
    {1, 3, 4, 5, 7},   // 5：BDEFH
    {2, 5, 8, -1, -1}, // 6：CFI
    {3, 4, 6, 7, -1},  // 7：DEGH
    {6, 7, 8, -1, -1}, // 8：GHI
    {4, 5, 7, 8, -1}   // 9：EFHI
};
const int opCount[9] = {4, 3, 4, 3, 5, 3, 4, 3, 4};    // 每个操作影响几个钟
int father[MAX_STATE];                                 // father[x]记录状态x从哪个状态转移而来
int usedMove[MAX_STATE];                               // usedMove[x]记录到达状态x时使用的操作
int que[MAX_STATE];                                    // 用数组模拟队列

// 对状态state执行第id种操作
int change(int state, int id)
{
    for (int i = 0; i < opCount[id]; i++)
    {
        int pos = op[id][i];

        int shift = pos * 2;                       // 每个钟占2个二进制位
        int value = (state >> shift) & 3;          // 取出该钟当前状态
        value = (value + 1) % 4;                   // 顺时针旋转90度
        state &= ~(3 << shift);                    // 清除原来的两位
        state |= value << shift;                   // 写入新状态
    }

    return state;
}

void bfs(int start)
{
    fill(father, father + MAX_STATE, -2);         //将所有元素复制为-2 

    int head = 0;
    int tail = 0;

    que[tail++] = start;

    // -1表示初始状态没有父状态
    father[start] = -1;

    while (head < tail)
    {
        int now = que[head++];

        // 0表示所有钟都在12点
        if (now == 0)
            return;

        for (int i = 0; i < 9; i++)
        {
            int next = change(now, i);

            // 这个状态没有访问过
            if (father[next] == -2)
            {
                father[next] = now;
                usedMove[next] = i + 1;

                que[tail++] = next;
            }
        }
    }
}

void printPath(int start)
{
    vector<int> ans;

    // 从目标状态0反向寻找初始状态
    int current = 0;

    while (current != start)
    {
        ans.push_back(usedMove[current]);
        current = father[current];
    }

    // 目前记录的是目标到起点，需要反转
    reverse(ans.begin(), ans.end());

    // 题目要求移动编号从小到大输出
    sort(ans.begin(), ans.end());

    for (int i = 0; i < (int)ans.size(); i++)
    {
        if (i != 0)
            cout << " ";

        cout << ans[i];
    }

    cout << endl;
}

int main()
{
    int start = 0;

    // 输入9个钟的状态
    for (int i = 0; i < 9; i++)
    {
        int x;
        cin >> x;

        // 将第i个钟放入整数的第2*i位开始的位置
        start |= x << (2 * i);
    }

    bfs(start);
    printPath(start);

    return 0;
}
