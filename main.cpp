// ============================================================
// 算法实验四 —— 回溯法
// 内容包括：
//   一、8-皇后问题：输出所有92个可行解，筛选12个独立解，求第一个解
//   二、装载问题：回溯法（递归/迭代/优化）求解集装箱装载方案
// 编译环境：Visual Studio 2022, C++14/17
// ============================================================

#include <iostream>
#include <vector>
#include <iomanip>
#include <ctime>
#include <functional>
using namespace std;

#include "NQueens.h"
#include "Loading.h"

// ============================================================
// 实验一：8-皇后问题
// ============================================================

void RunNQueens_AllSolutions() {
    cout << "\n";
    cout << "========================================\n";
    cout << "  实验一：8-皇后问题 —— 全部可行解\n";
    cout << "========================================\n";
    cout << "回溯法求解8皇后问题的所有可行解：\n\n";

    NQueens nq(8);
    int count = nq.Solve(false);

    cout << "\n8皇后问题共有 " << count << " 个可行解。\n";
}

void RunNQueens_FirstSolution() {
    cout << "\n";
    cout << "========================================\n";
    cout << "  实验一扩展：8-皇后问题 —— 第一个可行解\n";
    cout << "========================================\n";
    cout << "用flag标志判断是否已求得第一个可行解，\n";
    cout << "求得后立即终止搜索：\n\n";

    NQueens nq(8);
    int count = nq.Solve(true);

    cout << "\n求得 " << count << " 个解后终止。\n";
}

void RunNQueens_IndependentSolutions() {
    cout << "\n";
    cout << "========================================\n";
    cout << "  实验一扩展：8-皇后问题 —— 12个独立解\n";
    cout << "========================================\n";
    cout << "从92个可行解中筛选出12个独立解（其余解均可由\n";
    cout << "独立解通过旋转或对称得到）：\n\n";

    const int n = 8;

    // 先收集所有92个解（静默模式）
    NQueens nq(n);
    // 用自定义回溯收集解，不输出
    // 直接使用内部递归
    // 由于NQueens类每次Solve都会打印，这里手动实现一个静默版本

    // 手动收集所有解
    vector<vector<int>> allSolutions;
    int* x = new int[n];
    for (int i = 0; i < n; i++) x[i] = -1;

    // 使用lambda递归收集解
    // 辅助函数：递归收集所有解
    auto place = [&](int k, int i) -> bool {
        for (int j = 0; j < k; j++) {
            if ((x[j] == i) || (abs(x[j] - i) == abs(j - k)))
                return false;
        }
        return true;
    };

    // 使用显式栈迭代收集所有解，避免递归限制
    // 简单实现用递归
    function<void(int)> backtrack = [&](int k) {
        for (int i = 0; i < n; i++) {
            if (place(k, i)) {
                x[k] = i;
                if (k == n - 1) {
                    vector<int> sol(x, x + n);
                    allSolutions.push_back(sol);
                }
                else {
                    backtrack(k + 1);
                }
            }
        }
    };

    backtrack(0);
    delete[] x;

    cout << "共找到 " << allSolutions.size() << " 个可行解。\n\n";

    // 筛选独立解
    vector<int> independentIdx = FindIndependentSolutions(allSolutions, n);

    cout << "其中 " << independentIdx.size() << " 个独立解如下：\n\n";

    for (int idx = 0; idx < (int)independentIdx.size(); idx++) {
        int solIdx = independentIdx[idx];
        cout << "独立解 " << setw(2) << (idx + 1) << ": [";
        for (int j = 0; j < n; j++) {
            cout << allSolutions[solIdx][j];
            if (j < n - 1) cout << ", ";
        }
        cout << "]\n";
    }

    cout << "\n说明：其余 " << (92 - independentIdx.size())
        << " 个解均可由上述独立解通过旋转或反射得到。\n";
}

// ============================================================
// 实验二：装载问题
// ============================================================

void RunLoading_TestCase(const char* description,
    int w[], int n, int c1, int c2) {
    cout << "\n----------------------------------------\n";
    cout << "测试案例: " << description << "\n";
    cout << "集装箱重量: [";
    for (int i = 0; i < n; i++) {
        cout << w[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "]\n";
    cout << "c1 = " << c1 << ", c2 = " << c2 << "\n";

    // 递归回溯法求解
    Loading<int> ld(w, n, c1, c2);
    ld.Backtrack(1);
    ld.Show();
}

void RunLoading_Iterative(int w[], int n, int c1, int c2) {
    cout << "\n";
    cout << "========================================\n";
    cout << "  实验二扩展：非递归迭代回溯法\n";
    cout << "========================================\n";

    Loading<int> ld(w, n, c1, c2);
    ld.BacktrackIterative();
    ld.Show();
}

void RunLoading_Optimized(int w[], int n, int c1, int c2) {
    cout << "\n";
    cout << "========================================\n";
    cout << "  实验二扩展：O(2^n)优化算法\n";
    cout << "========================================\n";
    cout << "先计算最优值bestw，再固定bestw求最优解：\n";

    Loading<int> ld(w, n, c1, c2);
    ld.SolveOptimized();
    ld.Show();
}

void RunLoading_AllTests() {
    cout << "\n";
    cout << "========================================\n";
    cout << "  实验二：装载问题 —— 回溯法求解\n";
    cout << "========================================\n";

    // 测试案例1：有解
    // 集装箱重量: 22, 35, 24, 19, 4
    // c1=60, c2=40, total=104 <= 100 ✓
    {
        int w[] = { 22, 35, 24, 19, 4 };
        int n = 5, c1 = 60, c2 = 40;
        cout << "\n========== 案例1：递归回溯法 ==========\n";
        Loading<int> ld(w, n, c1, c2);
        ld.Backtrack(1);
        ld.Show();
    }

    // 测试案例2：有解
    // 集装箱重量: 22, 35, 24, 15, 4
    {
        int w[] = { 22, 35, 24, 15, 4 };
        int n = 5, c1 = 60, c2 = 40;
        cout << "\n========== 案例2：递归回溯法 ==========\n";
        Loading<int> ld(w, n, c1, c2);
        ld.Backtrack(1);
        ld.Show();
    }

    // 测试案例3：有解
    // 集装箱重量: 22, 35, 24, 15, 3
    {
        int w[] = { 22, 35, 24, 15, 3 };
        int n = 5, c1 = 60, c2 = 40;
        cout << "\n========== 案例3：递归回溯法 ==========\n";
        Loading<int> ld(w, n, c1, c2);
        ld.Backtrack(1);
        ld.Show();
    }

    // 测试案例4：无解
    {
        int w[] = { 20, 40, 40 };
        int n = 3, c1 = 50, c2 = 50;
        cout << "\n========== 案例4（无解）：递归回溯法 ==========\n";
        Loading<int> ld(w, n, c1, c2);
        ld.Backtrack(1);
        ld.Show();
    }
}

// ============================================================
// 主函数
// ============================================================

int main() {
    // 设置控制台输出编码为UTF-8（VS2022环境）
    system("chcp 65001 > nul");

    cout << "╔═══════════════════════════════════════╗\n";
    cout << "║     算法实验四 —— 回溯法              ║\n";
    cout << "║     8-皇后问题 & 装载问题             ║\n";
    cout << "╚═══════════════════════════════════════╝\n";

    // ---------- 实验一：8-皇后问题 ----------
    cout << "\n┌─────────────────────────────────────┐\n";
    cout << "│  第一部分：8-皇后问题               │\n";
    cout << "└─────────────────────────────────────┘\n";

    RunNQueens_AllSolutions();
    RunNQueens_FirstSolution();
    RunNQueens_IndependentSolutions();

    // ---------- 实验二：装载问题 ----------
    cout << "\n┌─────────────────────────────────────┐\n";
    cout << "│  第二部分：装载问题                 │\n";
    cout << "└─────────────────────────────────────┘\n";

    RunLoading_AllTests();

    // 迭代回溯法演示（用案例1的数据）
    {
        int w[] = { 22, 35, 24, 19, 4 };
        int n = 5, c1 = 60, c2 = 40;
        RunLoading_Iterative(w, n, c1, c2);
        RunLoading_Optimized(w, n, c1, c2);
    }

    // ---------- 算法复杂度分析 ----------
    cout << "\n┌─────────────────────────────────────┐\n";
    cout << "│  算法复杂度分析                     │\n";
    cout << "└─────────────────────────────────────┘\n";
    cout << "\n1. 8-皇后问题:\n";
    cout << "   解空间大小: 8^8 ≈ 1.67×10^7\n";
    cout << "   实际搜索结点数: ~2057个（通过约束函数大幅剪枝）\n";
    cout << "   时间复杂度: O(n!)，但实际远小于此\n\n";
    cout << "2. 装载问题（递归回溯）:\n";
    cout << "   解空间: 子集树，共2^n个结点\n";
    cout << "   基础算法: O(n·2^n)，因bestx可能被更新O(2^n)次\n";
    cout << "   改进后: O(2^n)，通过预先计算最优值或动态更新bestx\n\n";
    cout << "3. 装载问题（迭代回溯）:\n";
    cout << "   与递归版本相同的时间复杂度O(n·2^n)\n";
    cout << "   避免了递归调用的栈开销，适合大规模问题\n";

    cout << "\n程序运行完毕。\n";
    system("pause");
    return 0;
}
