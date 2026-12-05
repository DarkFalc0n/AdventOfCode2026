/**
 *   Advent of Code Template by DarkFalcon (Pratyay Roy)
 *   https://adventofcode.com
 *   Solved on: 2026-12-05
 */

#include <bits/stdc++.h>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>

#define endl '\n'
#define _ << ' ' <<
#define F first
#define S second
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define mt make_tuple
#define int long long
#define nl cout << endl;
#define SZ(A) (int)(A.size())
#define SUM(A) accumulate(all(A), 0LL)
#define print(...) cout << __VA_ARGS__ << endl
#define YN(f) cout << (f ? "YES" : "NO") << endl
#define FOR(i, a, b) for (int i = a; i < b; ++i)
#define LB(A, x) distance((A).begin(), lower_bound(all(A), (x)))
#define UB(A, x) distance((A).begin(), upper_bound(all(A), (x)))
#define UNQ(A) sort(all(A)), A.erase(unique(all(A)), A.end()), A.shrink_to_fit()
#define all(A) A.begin(), A.end()
#define rall(A) A.rbegin(), A.rend()
#define SOR(A) sort(all(A))
#define RSOR(A) sort(rall(A))
#define REV(A) reverse(all(A))
#define MAX(A) *max_element(all(A))
#define MIN(A) *min_element(all(A))

using namespace std;
using namespace __gnu_pbds;

using i128 = __int128;
using f128 = __float128;
using ld = long double;
using vi = vector<int>;
using vb = vector<bool>;
using vc = vector<char>;
using vs = vector<string>;
using pii = pair<int, int>;
using vvi = vector<vi>;
using vvb = vector<vb>;
using vvc = vector<vc>;
using vvs = vector<vs>;
using vpii = vector<pii>;

const int mod = 1000000007;
const int mod2 = 998244353;
const int INF32 = 1'010'000'000;
const ld PI = 3.1415926535897932384626;
const int INF64 = 2'020'000'000'000'000'000;

static auto __fast_io = []()
{ ios::sync_with_stdio(false); cin.tie(nullptr); return 0; }();

int binToDec(string s) { return bitset<64>(s).to_ullong(); }
string decToBin(int a) { return bitset<64>(a).to_string(); }

class Button
{
    int type;
    int x, y;
    int decToOct(int a)
    {
        string s = "";
        while (a > 0)
        {
            char digit = (a % 8) + '0';
            s.insert(s.begin(), digit);
            a /= 8;
        }
        if (s.empty())
        {
            s = "0";
        }
        return stoll(s);
    }
    int replaceDigit(int prev)
    {
        string s = to_string(prev);
        char digit = y + '0';
        for(int i = 0; i < SZ(s); i++)
        {
            if (s[i] == (x + '0'))
            {
                s[i] = digit;
            }
        }
        return stoll(s);
    }

public:
    Button(string s)
    {
        if (s.size() == 3)
        {
            type = 0;
            x = s[1] - '0';
            y = 0;
        }
        else if (s[1] == '*')
        {
            type = 1;
            x = s[2] - '0';
            y = 0;
        }
        else if (s[1] == '/')
        {
            type = 2;
            x = s[2] - '0';
            y = 0;
        }
        else if (s[2] == '-')
        {
            type = 3;
            x = s[1] - '0';
            y = s[4] - '0';
        }
        else if (s == "[oct]")
        {
            type = 4;
            x = 0;
            y = 0;
        }
        else if (s == "[bksp]")
        {
            type = 5;
            x = 0;
            y = 0;
        }
        else
        {
            type = 6;
            x = 0;
            y = 0;
        }
    }
    int operation(int prev)
    {
        if (type == 0)
            return prev * 10 + x;
        else if (type == 1)
            return prev * x;
        else if (type == 2)
            return prev / x;
        else if (type == 3)
            return replaceDigit(prev);
        else if (type == 4)
            return decToOct(prev);
        else if (type == 5)
            return prev / 10;
        else
            return prev;
    }
};

class Solution
{
public:
    // use `in >> x` for input
    void solve(istream &in = cin, ostream &out = cout)
    {
        vector<Button> buttons;
        string s;
        while(in >> s)
        {
            buttons.emplace_back(s);
        }

        unordered_set<int> results;
        results.insert(0);
        int prev = 0;
        for (int i = 0; i < buttons.size(); i++) {
            int l1_res = buttons[i].operation(prev);
            results.insert(l1_res);
            for(int i = 0; i < buttons.size(); i++)
            {
                int l2_res = buttons[i].operation(l1_res);
                results.insert(l2_res);
                for(int i = 0; i < buttons.size(); i++)
                {
                    int l3_res = buttons[i].operation(l2_res);
                    results.insert(l3_res);
                }
            }
        }
        int ans = 0;
        for(int res : results)
        {
            ans += res;
        }
        out << ans << endl;
    }
};

int32_t main()
{
    ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    ifstream fin;
    istream *inPtr = &cin;
    vector<string> tries = {"./input.txt", "input.txt", "../input.txt"};

    for (string &p : tries)
    {
        fin.open(p);
        if (fin)
        {
            inPtr = &fin;
            break;
        }
    }

    if (inPtr == &cin)
    {
        cerr << "Failed to open input.txt\n";
        return 1;
    }

    Solution sol;
    sol.solve(*inPtr);

    return 0;
}