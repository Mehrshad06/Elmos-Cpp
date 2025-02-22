// hi :)
#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <set>
#include <tuple>
#include <climits>

using namespace std;

struct Node {
    int x, y, sum, steps;
    vector<pair<int, int>> path;
    set<pair<int, int>> visited;
};

vector<vector<int>> readMap(string filename, int &targetSum) {
    ifstream file(filename);
    vector<vector<int>> maze;
    string line;
    int rows = 0, cols = 0;

    if (!file) {
        cerr << "Error opening file!" << endl;
        exit(1);
    }

    while (getline(file, line)) {
        if (line[0] == '-') continue;
        vector<int> row;
        int num;
        size_t pos = 0;
        while (pos < line.length()) {
            if (isdigit(line[pos]) || line[pos] == '-') {
                num = stoi(line.substr(pos));
                row.push_back(num);
                while (pos < line.length() && (isdigit(line[pos]) || line[pos] == '-')) pos++;
            } else {
                pos++;
            }
        }
        if (!row.empty()) {
            if (cols == 0) cols = row.size();
            maze.push_back(row);
            rows++;
        }
    }

    targetSum = maze[rows - 1][cols - 1];
    file.close();
    return maze;
}

vector<pair<int, int>> findValidPath(vector<vector<int>> &maze, int targetSum) {
    int rows = maze.size();
    int cols = maze[0].size();
    
    vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    
    queue<Node> q;
    set<pair<int, int>> initialVisited = {{0, 0}};
    q.push({0, 0, maze[0][0], 1, {{0, 0}}, initialVisited});

    int minSteps = INT_MAX;
    vector<pair<int, int>> shortestPath;

    while (!q.empty()) {
        Node node = q.front();
        q.pop();

        int x = node.x, y = node.y, sum = node.sum, steps = node.steps;
        vector<pair<int, int>> path = node.path;
        set<pair<int, int>> visited = node.visited;

        if (x == rows - 1 && y == cols - 1) {
            int adjustedSum = sum - maze[x][y];

            if (adjustedSum == targetSum) {
                if (steps < minSteps) {
                    minSteps = steps;
                    shortestPath = path;
                }
            }
            continue;
        }

        for (auto &[dx, dy] : directions) {
            int newX = x + dx, newY = y + dy;

            if (newX >= 0 && newX < rows && newY >= 0 && newY < cols && visited.find({newX, newY}) == visited.end()) {
                vector<pair<int, int>> newPath = path;
                newPath.push_back({newX, newY});
                set<pair<int, int>> newVisited = visited;
                newVisited.insert({newX, newY});
                q.push({newX, newY, sum + maze[newX][newY], steps + 1, newPath, newVisited});
            }
        }
    }

    return shortestPath;
}

void savePathToFile(string filename, vector<vector<int>> &maze, vector<pair<int, int>> path) {
    ofstream file(filename);
    if (!file) {
        cerr << "Error creating file!" << endl;
        return;
    }

    int rows = maze.size();
    int cols = maze[0].size();
    pair<int, int> lastCell = path.back();

    for (int i = 0; i < rows; i++) {
        file << "------------------------------------\n";
        for (int j = 0; j < cols; j++) {
            bool isPath = false;
            for (auto &[px, py] : path) {
                if (px == i && py == j) {
                    if (px == lastCell.first && py == lastCell.second) {
                        file << "| " << maze[i][j] << " * ";
                    } else {
                        file << "| " << maze[i][j] << " * ";
                    }
                    isPath = true;
                    break;
                }
            }
            if (!isPath) {
                file << "| " << maze[i][j] << " ";
            }
        }
        file << "|\n";
    }
    file << "------------------------------------\n";
    file.close();
}

int main() {
    string inputFile = "map-test-2.txt"; 
    string outputFile = "Solved_map-9-mehrshad.txt";

    int targetSum;
    vector<vector<int>> maze = readMap(inputFile, targetSum);

    vector<pair<int, int>> path = findValidPath(maze, targetSum);

    if (path.empty()) {
        cout << "No valid path found!" << endl;
    } else {
        cout << "Path found! Saving to " << outputFile << endl;
        savePathToFile(outputFile, maze, path);
    }

    return 0;
}