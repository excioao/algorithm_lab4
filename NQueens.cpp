#include "NQueens.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <functional>
using namespace std;

// ============================================================
// NQueens 类实现
// ============================================================

NQueens::NQueens(int n) {
    this->n = n;
    x = new int[n];
    for (int j = 0; j < n; j++)
        x[j] = -1;          // 初始化为-1表示未放置
    solCount = 0;
    firstOnly = false;
    found = false;
}

NQueens::~NQueens() {
    delete[] x;
}

bool NQueens::Place(int k, int i) {
    // 检查与前k-1个皇后是否冲突
    for (int j = 0; j < k; j++) {
        // 同一列，或同一斜线（行差 = 列差）
        if ((x[j] == i) || (abs(x[j] - i) == abs(j - k)))
            return false;
    }
    return true;
}

void NQueens::Backtrack(int k) {
    // 如果只求第一个解且已找到，直接返回
    if (firstOnly && found) return;

    for (int i = 0; i < n; i++) {
        if (Place(k, i)) {
            x[k] = i;

            if (k == n - 1) {           // 到达叶节点，找到一个可行解
                solCount++;

                // 输出解
                cout << "解 " << solCount << ": ";
                for (int j = 0; j < n; j++)
                    cout << x[j] << " ";
                cout << endl;

                if (firstOnly) {
                    found = true;
                    return;
                }
            }
            else {
                Backtrack(k + 1);       // 递归搜索下一行
                if (firstOnly && found) return;
            }
        }
    }
}

int NQueens::Solve(bool firstOnly) {
    this->firstOnly = firstOnly;
    solCount = 0;
    found = false;

    for (int j = 0; j < n; j++)
        x[j] = -1;

    Backtrack(0);
    return solCount;
}

// ============================================================
// 独立解筛选 —— 变换与规范化
// ============================================================

// 生成一个解的所有8种对称变换
vector<int*> GenerateTransformations(const int* solution, int n) {
    vector<int*> transforms;

    // 变换0：恒等变换（原始解）
    int* t0 = new int[n];
    for (int i = 0; i < n; i++) t0[i] = solution[i];
    transforms.push_back(t0);

    // 变换1：旋转90度顺时针
    // 位置(r, c) -> (c, n-1-r)，即 new_sol[c] = n-1-r（其中 old_sol[r] = c）
    int* t90 = new int[n];
    for (int r = 0; r < n; r++)
        t90[solution[r]] = n - 1 - r;
    transforms.push_back(t90);

    // 变换2：旋转180度
    // (r, c) -> (n-1-r, n-1-c)，即 new_sol[n-1-r] = n-1-old_sol[r]
    int* t180 = new int[n];
    for (int r = 0; r < n; r++)
        t180[n - 1 - r] = n - 1 - solution[r];
    transforms.push_back(t180);

    // 变换3：旋转270度（逆时针90度）
    // (r, c) -> (n-1-c, r)，即 new_sol[n-1-old_sol[r]] = r
    int* t270 = new int[n];
    for (int r = 0; r < n; r++)
        t270[n - 1 - solution[r]] = r;
    transforms.push_back(t270);

    // 变换4：水平反射（关于垂直中轴线）
    // (r, c) -> (r, n-1-c)，即 new_sol[r] = n-1-old_sol[r]
    int* th = new int[n];
    for (int r = 0; r < n; r++)
        th[r] = n - 1 - solution[r];
    transforms.push_back(th);

    // 变换5：垂直反射（关于水平中轴线）
    // (r, c) -> (n-1-r, c)，即 new_sol[n-1-r] = old_sol[r]
    int* tv = new int[n];
    for (int r = 0; r < n; r++)
        tv[n - 1 - r] = solution[r];
    transforms.push_back(tv);

    // 变换6：主对角线反射
    // (r, c) -> (c, r)，即 new_sol[old_sol[r]] = r
    int* td1 = new int[n];
    for (int r = 0; r < n; r++)
        td1[solution[r]] = r;
    transforms.push_back(td1);

    // 变换7：副对角线反射
    // (r, c) -> (n-1-c, n-1-r)，即 new_sol[n-1-old_sol[r]] = n-1-r
    int* td2 = new int[n];
    for (int r = 0; r < n; r++)
        td2[n - 1 - solution[r]] = n - 1 - r;
    transforms.push_back(td2);

    return transforms;
}

// 规范化：取所有变换中字典序最小的表示
vector<int> NormalizeSolution(const int* solution, int n) {
    vector<int*> transforms = GenerateTransformations(solution, n);
    vector<int> best(transforms[0], transforms[0] + n);

    for (size_t t = 1; t < transforms.size(); t++) {
        vector<int> current(transforms[t], transforms[t] + n);
        if (current < best)     // 字典序比较
            best = current;
    }

    // 释放临时内存
    for (int* t : transforms)
        delete[] t;

    return best;
}

// 判断两个解是否等价
bool IsEquivalent(const int* sol1, const int* sol2, int n) {
    vector<int> norm1 = NormalizeSolution(sol1, n);
    vector<int> norm2 = NormalizeSolution(sol2, n);
    return norm1 == norm2;
}

// 从所有解中筛选独立解
vector<int> FindIndependentSolutions(const vector<vector<int>>& allSolutions, int n) {
    vector<int> independent;  // 存储独立解在allSolutions中的索引

    for (size_t i = 0; i < allSolutions.size(); i++) {
        bool isNew = true;

        // 检查是否与已有独立解等价
        for (int idx : independent) {
            if (IsEquivalent(&allSolutions[i][0], &allSolutions[idx][0], n)) {
                isNew = false;
                break;
            }
        }

        if (isNew)
            independent.push_back((int)i);
    }

    return independent;
}
