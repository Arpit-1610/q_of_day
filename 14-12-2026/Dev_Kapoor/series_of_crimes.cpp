#include <iostream>
#include <vector>

using namespace std;

void mapper(int r, int c, vector<vector<int>> *ptr);
vector<int> finder(vector<vector<int>> *pos);

int main()
{
    int r, c;
    cin >> r >> c;

    vector<vector<int>> stars;
    vector<vector<int>> *ptr = &stars;

    mapper(r, c, ptr);

    vector<int> res = finder(ptr);
    cout << res[0] << " " << res[1];
    return 0;
}

void mapper(int r, int c, vector<vector<int>> *ptr)
{
    char tmp;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            cin >> tmp;
            if (tmp == '*')
            {
                ptr->push_back({i, j});
            }
        }
    }
}

vector<int> finder(vector<vector<int>> *pos)
{
    vector<int> res = {0, 0};
    for (int coord = 0; coord < 2; ++coord)
    {
        int vals[3] = {(*pos)[0][coord], (*pos)[1][coord], (*pos)[2][coord]};
        for (int i = 0; i < 3; ++i)
        {
            int matches = (vals[0] == vals[i]) + (vals[1] == vals[i]) + (vals[2] == vals[i]);
            if (matches == 1)
            {
                res[coord] = vals[i] + 1;
                break;
            }
        }
    }
    return res;
}