#ifndef NQUEENS_H
#define NQUEENS_H

#include <vector>

// ============================================================
// N皇后问题 —— 回溯法求解
// 功能：
//   1. 输出所有可行解（8皇后共92个解）
//   2. 筛选12个独立解（通过旋转/反射无法相互转化的解）
//   3. 求得第一个可行解后即终止
// ============================================================

class NQueens {
private:
    int  n;             // 棋盘大小（皇后数量）
    int* x;             // 当前解数组，x[i]表示第i行皇后所在的列
    int  solCount;      // 可行解计数器
    bool firstOnly;     // 是否只求第一个解
    bool found;         // 是否已找到（第一个）解

    // 判定将皇后k放在列i是否与之前放置的皇后冲突
    // 检查：是否在同一列 或 同一斜线
    bool Place(int k, int i);

    // 递归回溯：在当前第k行放置皇后
    void Backtrack(int k);

public:
    // 构造函数，n为皇后数量，默认8
    NQueens(int n = 8);
    // 析构函数
    ~NQueens();

    // 求解并返回解的数量
    // firstOnly=true: 只求第一个可行解
    int Solve(bool firstOnly = false);

    // 获取解的数量
    int GetSolCount() const { return solCount; }
};

// ============================================================
// 独立解筛选 —— 从所有解中筛选出12个独立解
// 独立解：不能通过旋转（90/180/270度）或反射（水平/垂直/对角线）
//         从另一个独立解变换得到
// ============================================================

// 生成一个解的所有8种对称变换
// 每种变换返回一个长度为n的数组（列位置）
std::vector<int*> GenerateTransformations(const int* solution, int n);

// 规范化一个解（取所有变换中字典序最小的表示）
std::vector<int> NormalizeSolution(const int* solution, int n);

// 判断两个解是否等价（可以通过对称变换相互转化）
bool IsEquivalent(const int* sol1, const int* sol2, int n);

// 从所有解中筛选独立解
// allSolutions: 所有解的数组（每行一个解）
// 返回独立解的索引列表
std::vector<int> FindIndependentSolutions(
    const std::vector<std::vector<int>>& allSolutions, int n);

#endif // NQUEENS_H
