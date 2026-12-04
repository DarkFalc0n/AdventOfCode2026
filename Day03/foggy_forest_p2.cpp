/**
 *   Advent of Code Template by DarkFalcon (Pratyay Roy)
 *   https://adventofcode.com
 *   Solved on: 2026-12-04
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

class Solution
{
public:
    bool isValidSquare(vector<pii> &pts, vector<string> &grid)
    {
        for (pii &p : pts)
        {
            if (p.F < 0 || p.F >= SZ(grid) || p.S < 0 || p.S >= SZ(grid))
                return false;
            if (grid[p.F][p.S] != '#')
                return false;
        }
        return true;
    }
    vector<pii> getNewPtsRight(vector<pii> &pts, int shift_x, int shift_y)
    {
        vector<pii> new_pts;
        new_pts.pb({pts[0].F + shift_y, pts[0].S - shift_x});
        new_pts.pb({pts[1].F - shift_x, pts[1].S - shift_y});
        new_pts.pb({pts[2].F + shift_x, pts[2].S + shift_y});
        new_pts.pb({pts[3].F - shift_y, pts[3].S + shift_x});
        SOR(new_pts);
        return new_pts;
    }
    vector<pii> getNewPtsLeft(vector<pii> &pts, int shift_x, int shift_y)
    {
        vector<pii> new_pts;
        new_pts.pb({pts[0].F - shift_x, pts[0].S + shift_y});
        new_pts.pb({pts[1].F + shift_y, pts[1].S + shift_x});
        new_pts.pb({pts[2].F - shift_y, pts[2].S - shift_x});
        new_pts.pb({pts[3].F + shift_x, pts[3].S - shift_y});
        SOR(new_pts);
        return new_pts;
    }
    // use `in >> x` for input
    void solve(istream &in = cin, ostream &out = cout)
    {
        vector<string> grid;
        string line;
        while (getline(in, line))
        {
            grid.push_back(line);
        }
        int n = (int)grid.size();
        int box_size = n;
        set<vector<pii>> unique_squares;
        while (box_size > 1)
        {
            for (int i = 0; i + box_size - 1 < n; i++)
            {
                for (int j = 0; j + box_size - 1 < n; j++)
                {
                    for (int x = 0; x <= box_size / 2; x++)
                    {
                        if (i - x < 0 || j - x < 0)
                            break;
                        for (int y = 0; y <= box_size / 2; y++)
                        {
                            if (i + y >= n || j + y >= n || x + y > box_size)
                                break;
                            vector<pii> pts = {{i, j}, {i, j + box_size - 1}, {i + box_size - 1, j}, {i + box_size - 1, j + box_size - 1}};
                            auto new_pts_right = getNewPtsRight(pts, x, y);
                            auto new_pts_left = getNewPtsLeft(pts, x, y);
                            if (isValidSquare(new_pts_left, grid))
                            {
                                unique_squares.insert(new_pts_left);
                            }

                            if (isValidSquare(new_pts_right, grid))
                            {
                                unique_squares.insert(new_pts_right);
                            }
                        }
                    }
                }
            }
            box_size--;
        }
        cout << unique_squares.size() << endl;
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