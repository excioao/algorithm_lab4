#ifndef LOADING_H
#define LOADING_H

#include <iostream>
#include <algorithm>
using namespace std;

// ============================================================
// 装载问题 —— 回溯法求解
// 问题：有n个集装箱要装上2艘载重分别为c1和c2的轮船，
//       问是否有一个合理的装载方案。
// 策略：
//   1. 首先将第一艘轮船尽可能装满（等价于子集和问题）
//   2. 将剩余集装箱装到第二艘轮船上
// 解空间：子集树
//   - 左儿子：x[i]=1（装入第一艘船）
//   - 右儿子：x[i]=0（不装入第一艘船）
// 约束函数：cw + w[i] <= c1（剪去不含可行解的分枝）
// 限界函数：cw + r > bestw（剪去不含最优解的分枝）
// ============================================================

template<class T>
class Loading {
private:
    int  n;            // 集装箱数量
    int* x;            // 当前解（从根到当前结点的路径）
    int* bestx;        // 当前第一艘船的最优解
    T    c1;           // 第一艘轮船的核定载重量
    T    c2;           // 第二艘轮船的核定载重量
    T*   w;            // 集装箱重量数组
    T    total;        // 所有集装箱重量之和
    T    cw;           // 当前第一艘船的载重量
    T    bestw;        // 当前第一艘船的最优载重量
    T    r;            // 剩余集装箱总重量

public:
    // 构造函数：初始化装载问题实例
    // _w: 重量数组, _n: 集装箱数量, _c1: 第一艘船载重, _c2: 第二艘船载重
    Loading(T _w[], int _n, T _c1, T _c2)
        : n(_n), c1(_c1), c2(_c2) {
        x = new int[n + 1];
        bestx = new int[n + 1];
        w = new T[n + 1];

        total = 0;
        for (int i = 1; i <= n; i++) {
            w[i] = _w[i - 1];   // 将0-based输入转为1-based内部存储
            total += w[i];
        }

        cw = 0;
        bestw = 0;
        r = total;              // 初始时剩余重量 = 全部重量

        for (int i = 1; i <= n; i++) {
            x[i] = 0;
            bestx[i] = 0;
        }
    }

    // 析构函数：释放动态分配的内存
    ~Loading() {
        delete[] x;
        delete[] bestx;
        delete[] w;
    }

    // ======================================================
    // 递归回溯法 —— 搜索第i层结点
    // 时间复杂度：O(2^n)
    // 由于bestx可能被更新O(2^n)次，实际为O(n·2^n)
    // ======================================================
    void Backtrack(int i) {
        if (i > n) {                      // 到达叶节点
            if (cw > bestw) {             // 找到更优解
                for (int j = 1; j <= n; j++)
                    bestx[j] = x[j];      // 更新最优解
                bestw = cw;               // 更新最优值
            }
            return;
        }

        // 搜索子树
        r -= w[i];                        // 当前结点不计入剩余重量

        // 搜索左子树：x[i]=1（将集装箱i装入第一艘船）
        // 约束函数：仅当不超载时才进入
        if (cw + w[i] <= c1) {
            x[i] = 1;
            cw += w[i];
            Backtrack(i + 1);             // 递归搜索下一层
            cw -= w[i];                   // 回溯：恢复现场
        }

        // 搜索右子树：x[i]=0（不将集装箱i装入第一艘船）
        // 限界函数：仅当可能产生更优解时才进入
        if (cw + r > bestw) {
            x[i] = 0;
            Backtrack(i + 1);             // 递归搜索下一层
        }

        r += w[i];                        // 回溯：恢复剩余重量
    }

    // ======================================================
    // 改进版递归回溯 —— O(2^n) 时间复杂度
    // 策略：先计算最优值bestw，再固定bestw运行一次得到最优解
    // ======================================================
    void BacktrackOptimized(int i) {
        if (i > n) {
            // 到达叶节点时，cw一定等于预先算出的最优值bestw
            for (int j = 1; j <= n; j++)
                bestx[j] = x[j];
            return;
        }

        r -= w[i];

        if (cw + w[i] <= c1) {
            x[i] = 1;
            cw += w[i];
            BacktrackOptimized(i + 1);
            cw -= w[i];
        }

        if (cw + r > bestw) {
            x[i] = 0;
            BacktrackOptimized(i + 1);
        }

        r += w[i];
    }

    // 先计算最优值，再求最优解（O(2^n) + O(2^n) = O(2^n)）
    void SolveOptimized() {
        // 第一阶段：只计算最优载重量bestw
        cw = 0;  bestw = 0;  r = total;
        for (int j = 1; j <= n; j++) { x[j] = 0;  bestx[j] = 0; }
        Backtrack(1);           // 此时bestw为最优值

        // 保存最优值
        T opt = bestw;

        // 第二阶段：固定bestw，在首次到达叶节点时终止
        cw = 0;  r = total;
        for (int j = 1; j <= n; j++) { x[j] = 0;  bestx[j] = 0; }
        bestw = opt;
        BacktrackOptimized(1);  // 到达叶节点即返回，bestx为最优解
    }

    // ======================================================
    // 非递归迭代回溯法
    // 用变量i记录迭代层深度，模拟递归过程
    // ======================================================
    void BacktrackIterative() {
        cw = 0;  bestw = 0;  r = total;
        for (int j = 1; j <= n; j++) { x[j] = 0;  bestx[j] = 0; }

        int i = 1;  // 当前层深度，从第1层开始

        while (true) {
            // 尝试在当前层搜索
            while (i <= n) {
                r -= w[i];  // 处理当前结点

                // 先尝试左子树（x[i]=1）
                if (cw + w[i] <= c1) {
                    x[i] = 1;
                    cw += w[i];
                    i++;  // 进入下一层
                    continue;
                }

                // 左子树不可行，尝试右子树（x[i]=0）
                if (cw + r > bestw) {
                    x[i] = 0;
                    i++;  // 进入下一层
                    continue;
                }

                // 左右子树均被剪枝，回溯
                r += w[i];
                break;
            }

            // 到达叶节点
            if (i > n) {
                if (cw > bestw) {
                    for (int j = 1; j <= n; j++)
                        bestx[j] = x[j];
                    bestw = cw;
                }
                i--;  // 回溯到上一层
            }

            // 回溯过程：寻找可以切换为右子树的最近祖先
            while (i >= 1) {
                r += w[i];  // 恢复剩余重量

                // 如果当前结点是左孩子(x[i]=1)，尝试切换为右孩子(x[i]=0)
                if (x[i] == 1) {
                    // 恢复左子树的影响
                    cw -= w[i];
                    r -= w[i];

                    // 检查右子树限界条件
                    if (cw + r > bestw) {
                        x[i] = 0;
                        r += w[i];
                        i++;  // 进入下一层
                        break;  // 跳出回溯循环，继续向前搜索
                    }
                    r += w[i];  // 右子树也被剪枝
                }

                // 继续向上回溯
                i--;
            }

            // 回溯到第0层，搜索结束
            if (i < 1) break;
        }
    }

    // ======================================================
    // 输出装载方案
    // ======================================================
    void Show() {
        cout << "\n========================================\n";
        cout << "  装载方案求解结果\n";
        cout << "========================================\n";
        cout << "第一艘船载重 c1 = " << c1 << "\n";
        cout << "第二艘船载重 c2 = " << c2 << "\n";
        cout << "集装箱数量 n  = " << n << "\n";
        cout << "集装箱重量: [";
        for (int i = 1; i <= n; i++) {
            cout << w[i];
            if (i < n) cout << ", ";
        }
        cout << "]\n";
        cout << "所有集装箱总重 = " << total << "\n\n";

        // 检查是否有解：剩余重量不超过第二艘船的载重
        T ship1Weight = bestw;
        T ship2Weight = total - bestw;

        cout << "第一艘船最优载重 = " << ship1Weight << "\n";
        cout << "第二艘船实际载重 = " << ship2Weight << "\n";

        if (ship2Weight <= c2) {
            cout << "\n[OK] 存在合理的装载方案！\n\n";

            cout << "装入第一艘船的集装箱: ";
            bool first = true;
            for (int i = 1; i <= n; i++) {
                if (bestx[i] == 1) {
                    if (!first) cout << ", ";
                    cout << "箱子" << i << "(重" << w[i] << ")";
                    first = false;
                }
            }
            if (first) cout << "无";
            cout << "\n";

            cout << "装入第二艘船的集装箱: ";
            first = true;
            for (int i = 1; i <= n; i++) {
                if (bestx[i] == 0) {
                    if (!first) cout << ", ";
                    cout << "箱子" << i << "(重" << w[i] << ")";
                    first = false;
                }
            }
            if (first) cout << "无";
            cout << "\n";
        }
        else {
            cout << "\n[FAIL] 不存在合理的装载方案！\n";
            cout << "（第二艘船需要载重 " << ship2Weight
                << "，但容量仅为 " << c2 << "）\n";
        }
        cout << "========================================\n";
    }
};

#endif // LOADING_H
