#include <bits/stdc++.h>
using namespace std;

const int N = 12; // Maze size
int maze[N][N];   // 0 = free, 1 = wall
int flood[N][N];  // flood fill distance

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

bool isValid(int x, int y) {
    return x >= 0 && y >= 0 && x < N && y < N && maze[x][y] == 0;
}

void generateMaze() {
    srand(time(0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j] = (rand() % 100 < 30) ? 1 : 0; // 30% walls
        }
    }
}

// Flood fill to compute distances from goal to all reachable cells
void floodFill(pair<int,int> goal) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            flood[i][j] = -1;

    queue<pair<int,int>> q;
    q.push(goal);
    flood[goal.first][goal.second] = 0;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (isValid(nx, ny) && flood[nx][ny] == -1) {
                flood[nx][ny] = flood[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
}

// Walk from start toward goal using flood values
bool buildPath(pair<int,int> start, pair<int,int> goal, vector<pair<int,int>>& path) {
    if (flood[start.first][start.second] == -1)
        return false; // no path exists

    pair<int,int> cur = start;
    path.push_back(cur);

    while (cur != goal) {
        int x = cur.first, y = cur.second;
        int bestVal = INT_MAX;
        pair<int,int> next = cur;

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx >= 0 && ny >= 0 && nx < N && ny < N && flood[nx][ny] != -1) {
                if (flood[nx][ny] < bestVal) {
                    bestVal = flood[nx][ny];
                    next = {nx, ny};
                }
            }
        }

        if (next == cur) return false; // stuck
        cur = next;
        path.push_back(cur);
    }

    return true;
}

void printMaze(pair<int,int> start, pair<int,int> goal, vector<pair<int,int>> path = {}) {
    vector<vector<char>> view(N, vector<char>(N, '.'));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            view[i][j] = (maze[i][j] == 1) ? '#' : '.';

    for (auto [x, y] : path)
        if (make_pair(x, y) != start && make_pair(x, y) != goal)
            view[x][y] = '$';

    view[start.first][start.second] = 'S';
    view[goal.first][goal.second] = 'E';

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << view[i][j] << ' ';
        cout << '\n';
    }
}

int main() {
    generateMaze();

    pair<int,int> start, goal;
    do { start = {rand() % N, rand() % N}; } while (maze[start.first][start.second] == 1);
    do { goal  = {rand() % N, rand() % N}; } while (maze[goal.first][goal.second] == 1 || goal == start);

    cout << "\nGenerated Maze:\n";
    printMaze(start, goal);

    // Step 1: Flood fill from goal
    floodFill(goal);

    // Step 2: Follow gradient from start -> goal
    vector<pair<int,int>> path;
    bool found = buildPath(start, goal, path);

    cout << "\nFlood Fill Distance Map:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (flood[i][j] == -1) cout << setw(3) << "##";
            else cout << setw(3) << flood[i][j];
        }
        cout << '\n';
    }

    if (found) {
        cout << "\nShortest path found! Length = " << path.size()-1 << "\n";
        cout << "Path coordinates:\n";
        for (auto [x, y] : path)
            cout << "(" << x << "," << y << ") ";
        cout << "\n\nMaze with path ($):\n";
        printMaze(start, goal, path);
    } else {
        cout << "\nNo path found between S and E.\n";
    }

    return 0;
}
