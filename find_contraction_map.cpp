#include <iostream>
#include <cstdio>
#include <algorithm>
#include <string>
#include <vector>
#include <stack>

using namespace std;

const int N = 12;
int n = 1, m = 1;      // 左边与右边的项数
int alpha[N], beta[N]; // 左边与右边的系数
string sl[N], sr[N];   // 左边与右边的字符串
string ipt, LHS, RHS;
int f[1 << N], totarea = 0, totarea_input, fix_num[1 << N]; // contraction table, totarea not include purifier
bool vis[200], fix[1 << N][N], breakdown = 0;               // fix的第二下标：从低到高位数
bool eq[1 << N][1 << N];
bool ind_bdy[1 << N], invec[1 << N];
vector<int> vec, alphabet; // 存完全fix的下标, 出现过的area
stack<int> sta;

int d_alpha(int x, int y)
{
    int ans = 0;
    for (int i = n; i >= 1; --i)
    {
        ans += abs((int)(x & 1) - (int)(y & 1)) * alpha[i];
        x >>= 1;
        y >>= 1;
    }
    return ans;
}
int d_beta(int x, int y)
{
    int vx = f[x], vy = f[y];
    int ans = 0;
    for (int i = m; i >= 1; --i)
    {
        ans += abs((int)(vx & 1) - (int)(vy & 1)) * beta[i] * fix[x][m - i] * fix[y][m - i];
        vx >>= 1;
        vy >>= 1;
    }
    return ans;
}

void input()
{
    cin >> totarea_input;
    getchar();
    getline(cin, ipt);
    int pos = ipt.find('>');
    LHS = ipt.substr(0, pos);
    RHS = ipt.substr(pos + 1);
    // cout << LHS << ' ' << RHS << endl;
    for (int i = 0; i < LHS.size(); ++i)
    {
        if (LHS[i] == '+')
        {
            n++;
            continue;
        }
        int tot = 0, j = i;
        bool ok = 0;
        while (LHS[j] >= '0' && LHS[j] <= '9' && j < LHS.size())
        {
            tot = tot * 10 + (LHS[j] - '0');
            j++;
            ok = 1;
        }
        if (!ok)
            tot = 1;
        alpha[n] = tot;
        while (LHS[j] >= 'A' && LHS[j] <= 'Z' && j < LHS.size())
        {
            if (!vis[LHS[j]])
            {
                vis[LHS[j]] = 1;
                totarea++;
            }
            sl[n] += LHS[j];
            j++;
        }
        i = j - 1;
    }
    for (int i = 0; i < RHS.size(); ++i)
    {
        if (RHS[i] == '+')
        {
            m++;
            continue;
        }
        int tot = 0, j = i;
        bool ok = 0;
        while (RHS[j] >= '0' && RHS[j] <= '9' && j < RHS.size())
        {
            tot = tot * 10 + (RHS[j] - '0');
            j++;
            ok = 1;
        }
        if (!ok)
            tot = 1;
        beta[m] = tot;
        while (RHS[j] >= 'A' && RHS[j] <= 'Z' && j < RHS.size())
        {
            if (!vis[RHS[j]])
            {
                vis[RHS[j]] = 1;
                totarea++;
            }
            sr[m] += RHS[j];
            j++;
        }
        i = j - 1;
    }
    for (int i = 1; i <= n; ++i)
    {
        sort(sl[i].begin(), sl[i].end());
    }
    for (int i = 1; i <= m; ++i)
    {
        sort(sr[i].begin(), sr[i].end());
    }
    // cout << "LHS terms and corresponding alpha values:" << endl;
    // for (int i = 1; i <= n; ++i)
    // {
    //     cout << "sl[" << i << "] = " << sl[i] << ", alpha[" << i << "] = " << alpha[i] << endl;
    // }
    return;
}

void bdy_condition()
{
    cout << totarea << endl;
    if (totarea == totarea_input)
    {
        f[0] = 0;
        fix_num[0] = m;
        ind_bdy[0] = 1;
        vec.push_back(0);
        for (int i = 0; i < m; ++i)
            fix[0][i] = 1;
        invec[0] = 1;
    }
    for (int i = 1; i <= 26; ++i)
    {
        int ind = 0;
        if (!vis['A' - 1 + i])
            continue;
        for (int j = 1; j <= n; ++j)
        {
            char ch = 'A' - 1 + i;
            ind <<= 1;
            if (sl[j].find(ch) != string::npos)
                ind++;
        }
        // cout << ind << endl;
        int val = 0;
        for (int j = 1; j <= m; ++j)
        {
            char ch = 'A' - 1 + i;
            val <<= 1;
            if (sr[j].find(ch) != string::npos)
                val++;
        }
        f[ind] = val;
        ind_bdy[ind] = 1;
        fix_num[ind] = m;
        for (int j = 0; j < m; ++j)
            fix[ind][j] = 1;
        vec.push_back(ind);
        invec[ind] = 1;
    }
    // f[25] = 13;
    // invec[25] = 1;
    // vec.push_back(25);
    // ind_bdy[25] = 1;
    // fix_num[25] = m;
    // for (int i = 0; i < m; ++i)
    //     fix[25][i] = 1;
}

bool check(int i, int j)
{
    if (ind_bdy[i] && ind_bdy[j])
        return false;
    if (ind_bdy[i] && fix_num[j] < m)
        return true;
    if (ind_bdy[j] && fix_num[i] < m)
        return true;
    if (fix_num[i] < m && fix_num[j] < m)
        return true;
    return false;
}

bool construct_contraction_map()
{
    bool have_new_fix = 0;
    while (!sta.empty())
        sta.pop();
    for (int i = 0; i < vec.size(); ++i)
        for (int j = i + 1; j < vec.size(); ++j)
        {
            int val = d_alpha(vec[i], vec[j]) - d_beta(vec[i], vec[j]);
            // cout << vec[i] << ' ' << vec[j] << ' ' << val << endl;
            if (val < 0)
            {
                breakdown = 1;
                return 0;
            }
            if (val > 1)
                continue;
            for (int z = 0; z < (1 << n); ++z)
            {
                if (z == vec[i] || z == vec[j] || fix_num[z] == m || d_alpha(vec[i], vec[j]) != d_alpha(vec[i], z) + d_alpha(vec[j], z))
                    continue;
                cout << "pr" << ' ' << z << endl;
                int va = f[vec[i]], vb = f[vec[j]];
                for (int k = 0; k < m; ++k)
                {
                    if (((va & 1) == (vb & 1)) && !fix[z][k])
                    {
                        have_new_fix = 1;
                        f[z] += ((va & 1) << k);
                        fix_num[z]++;
                        fix[z][k] = 1;
                        if (fix_num[z] == m)
                            break;
                    }
                    va >>= 1;
                    vb >>= 1;
                }
                if (fix_num[z] == m)
                    sta.push(z);
            }
        }
    while (!sta.empty())
    {
        int st = sta.top();
        if (!invec[st])
        {
            vec.push_back(st);
            invec[st] = 1;
        }
        sta.pop();
    }
    for (int i = 0; i < (1 << n); ++i)
        for (int j = i + 1; j < (1 << n); ++j)
            if (d_alpha(i, j) == d_beta(i, j) && check(i, j))
            {
                for (int k = 0; k < m; ++k)
                    if (!fix[i][k] && fix[j][k])
                    {
                        int btf = (f[j] >> k) & 1;
                        f[i] += btf << k;
                        fix[i][k] = 1;
                        fix_num[i]++;
                        have_new_fix = 1;
                    }
                for (int k = 0; k < m; ++k)
                    if (!fix[i][k] && fix[j][k])
                    {
                        int btf = (f[i] >> k) & 1;
                        f[j] += btf << k;
                        fix[j][k] = 1;
                        fix_num[j]++;
                        have_new_fix = 1;
                    }
                if (fix_num[i] == m && !invec[i])
                {
                    vec.push_back(i);
                    invec[i] = 1;
                }
                if (fix_num[j] == m && !invec[i])
                {
                    vec.push_back(j);
                    invec[j] = 1;
                }
                eq[i][j] = eq[j][i] = 1; // 除fix的外都相同
            }
    if (have_new_fix)
        return true;
    return false;
}

bool check_contraction_map()
{
    for (int i = 0; i < (1 << n); ++i)
        for (int j = i + 1; j < (1 << n); ++j)
        {
            if (d_alpha(i, j) < d_beta(i, j))
            {
                cout << i << ' ' << j << endl;
                return false;
            }
        }
    return true;
}
bool found = false;

void dfs()
{
    if (found)
        return;
    if (!check_contraction_map())
        return;
    bool all_fixed = true;
    for (int i = 1; i < (1 << n); ++i)
        if (fix_num[i] < m)
            all_fixed = false;
    if (all_fixed)
    {
        found = true;
        return;
    }
    for (int i = 1; i < (1 << n); ++i)
    {
        if (fix_num[i] == m)
            continue;
        for (int k = m - 1; k >= 0; --k)
        {
            if (!fix[i][k])
            {
                fix[i][k] = 1;
                fix_num[i]++;
                f[i] &= ~(1 << k);
                for (int q = 0; q < (1 << n); ++q)
                    if (eq[i][q] && !fix[q][k])
                    {
                        f[q] &= ~(1 << k);
                        fix[q][k] = 1;
                        fix_num[q]++;
                    }
                dfs();
                if (found)
                    return;
                fix[i][k] = 0;
                fix_num[i]--;
                for (int q = 0; q < (1 << n); ++q)
                    if (eq[i][q])
                    {
                        fix[q][k] = 0;
                        fix_num[q]--;
                    }
                fix[i][k] = 1;
                fix_num[i]++;
                f[i] |= (1 << k);
                for (int q = 0; q < (1 << n); ++q)
                    if (eq[i][q] && !fix[q][k])
                    {
                        f[q] |= (1 << k);
                        fix[q][k] = 1;
                        fix_num[q]++;
                    }
                dfs();
                if (found)
                    return;
                fix[i][k] = 0;
                fix_num[i]--;
                f[i] &= ~(1 << k);
                for (int q = 0; q < (1 << n); ++q)
                    if (eq[i][q])
                    {
                        f[q] &= ~(1 << k);
                        fix[q][k] = 0;
                        fix_num[q]--;
                    }
                return;
            }
        }
    }
}

void build()
{
    while (true)
        if (!construct_contraction_map())
            break;
    if (breakdown)
    {
        cout << "Invalid!" << endl;
        return;
    }
    dfs();
    for (int i = 1; i <= n; ++i)
        cout << sl[i] << '\t';
    cout << "|\t";
    for (int j = 1; j <= m; ++j)
        cout << sr[j] << '\t';
    cout << endl;
    for (int i = 0; i < (1 << n); ++i)
    {
        for (int k = 1; k <= n; ++k)
            cout << ((i >> (n - k)) & 1) << '\t';
        cout << "|\t";
        for (int k = 1; k <= m; ++k)
            if (fix[i][m - k])
                cout << ((f[i] >> (m - k)) & 1) << '\t';
            else
                cout << "?\t";
        cout << endl;
    }
    cout << (check_contraction_map() ? "Valid" : "Invalid") << endl;

    bool all_fix_one = true;
    for (int i = 0; i < (1 << n); ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (fix_num[i] == m && fix[i][j] != 1)
            {
                cout << "Warning: fix[" << i << "][" << j << "] is not 1 when fix_num[" << i << "] == m" << endl;
                all_fix_one = false;
            }
        }
    }
    if (all_fix_one)
    {
        cout << "All fix[i][j] are 1 for fully fixed i." << endl;
    }

    return;
}

int main()
{
    input();
    bdy_condition();
    build();
    return 0;
}
// ABC+ABD+ACE+BCD+BCE>A+BC+BD+CE+ABCD+ABCE
// A = phi
// BC+BD+CE+BCD+BCE>BC+BD+CE+BCD+BCE
// BD+CE+BCD+BCE>BD+CE+BCD+BCE
// DEA+EAB+ABC+BCD+CDE>BC+CD+DE+EA+AB+ABCDE
// E=phi
// DA+AB+ABC+BCD+CD>BC+CD+D+A+AB+ABCD
// cancel AB
// DA+ABC+BCD+CD>BC+CD+D+A+ABCD
// cancel CD
// DA+ABC+BCD>BC+D+A+ABCD

// ABC+ADE+BCDE>A+BC+DE+ABCDE
// 若A=phi：BC+DE+BCDE>BC+DE+BCDE
// 若B=phi：AC+ADE+CDE>A+C+DE+ACDE
// 若C=phi：AB+ADE+BDE>A+B+DE+ABDE
// 若D=phi：ABC+AE+BCE>A+BC+E+ABCE
// 若E=phi：ABC+AD+BCD>A+BC+D+ABCD

// ABC+ABD+ABE+ACD+ACE+ADE+BCE+BDE+CDE>AB+AC+AD+BE+CE+DE+BCD+ABCE+ABDE+ACDE

// 2ABC+ABD+ABE+ACD+ADE+BCE+BDE>AB+AC+AD+BC+BE+DE+ABCD+ABCE+ABDE
// E = phi:
// 2ABC+ABD+AB+ACD+AD+BC+BD>AB+AC+AD+BC+B+D+ABCD+ABC+ABD
// cancel AB
// 2ABC+ABD+ACD+AD+BC+BD>AC+AD+BC+B+D+ABCD+ABC+ABD
// cancel AD
// 2ABC+ABD+ACD+BC+BD>AC+BC+B+D+ABCD+ABC+ABD
// cancel BC
// 2ABC+ABD+ACD+BD>AC+B+D+ABCD+ABC+ABD
// cancel ABD
// 2ABC+ACD+BD>AC+B+D+ABCD+ABC
// cancel ABC
// ABC+ACD+BD>AC+B+D+ABCD

// 研究两边的cancel
// DEA+EAB+ABC+BCD+CDE>BC+CD+DE+EA+AB+ABCDE
// 2DEA+EAB+ABC+BCD+CDE>BC+CD+DE+EA+AB+ABCDE+DEA
// 3DEA+EAB+ABC+BCD+CDE>BC+CD+DE+EA+AB+ABCDE+2DEA
// 1001DEA+EAB+ABC+BCD+CDE>BC+CD+DE+EA+AB+ABCDE+1000DEA

// DEF+AEF+CDE+DEA+EAB>AB+BC+CD+ABCF+BCDF+F
// DF+AF+CD+DA+AB>AB+BC+CD+ABCF+BCDF+F