#include <iostream>
#include <cstdio>

using namespace std;

int table;
int ba, bb, bc;
bool f(bool x, bool y, int tb)
{
    if (!x && !y)
        return tb & 1;
    tb >>= 1;
    if (!x && y)
        return tb & 1;
    tb >>= 1;
    if (x && !y)
        return tb & 1;
    tb >>= 1;
    if (x && y)
        return tb & 1;
}

void output()
{
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            cout << i << ' ' << j << ' ' << f(i, j, table) << endl;
    cout << "------------------------" << endl;
    return;
}

bool validate()
{
    for (int p = 0; p < 2; ++p)
        for (int q = 0; q < 2; ++q)
            for (int r = 0; r < 2; ++r)
                for (int s = 0; s < 2; ++s)
                {
                    if (ba * abs(p - r) + bb * abs(q - s) < bc * (f(p, q, table) ^ f(r, s, table)))
                    {
                        cout << "Invalid" << endl;
                        cout << p << ' ' << q << ' ' << r << ' ' << s << endl;
                        output();
                        return false;
                    }
                }
    return true;
}

int main()
{
    cin >> ba >> bb;
    bc = ba + bb;
    for (int i = 0; i <= 15; ++i)
    {
        table = i;
        if (validate())
        {
            output();
            continue;
        }
    }
    return 0;
}