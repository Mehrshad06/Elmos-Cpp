// hi baby =)
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <queue>
#include <set>
#include <tuple>
#include <climits>
#include <iomanip>
#include <filesystem>
#include <ctime>
#include <random>
#include <algorithm>
#include <limits>
#include <chrono>
#include <thread>
#include <conio.h>
// :)

using namespace std;
namespace fs = filesystem;

// ساختار Node برای ذخیره اطلاعات هر گره در ماز
struct Node {
    int x, y, sum, steps;
    vector<pair<int, int>> path;
    set<pair<int, int>> visited;
};

const string historyFile = "C:/Me/VScode/C++/Maze_Maverick/Stats/history.txt";
const string mapfile = "C:/Me/VScode/C++/Maze_Maverick/Map";
const string Leaderboard_file = "C:/Me/VScode/C++/Maze_Maverick/Users/Leaderboard.txt";
const int SPECIAL_VALUE = std::numeric_limits<int>::max();

// ساختار GameRecord برای ذخیره اطلاعات هر بازی
struct GameRecord {
    string date;
    string username;
    string mapName;
    int timeSpent;
    string result;
};

// تابع بررسی اینکه آیا ورودی یک عدد است یا نه
bool check_number(string str) {
    if (str[0] == '-') {
        for (int i = 1; i < str.length(); i++)
            if (isdigit(str[i]) == false)
                return false;
        return true;
    }
    else {
        for (int i = 0; i < str.length(); i++)
            if (isdigit(str[i]) == false)
                return false;
        return true;
    }
}

// تابع یافتن عنصر مینیمم در یک بردار دو بعدی
int minelement(vector<vector<int>> matrix) {
    int min = std::numeric_limits<int>::max();
    for_each(matrix.begin(), matrix.end(),
        [&min](const auto& v)
        {
            min = std::min(*min_element(v.begin(), v.end()), min);
        }
    );
    return min;
}

// تابع یافتن عنصر ماکسیمم در یک بردار دو بعدی
int maxelement(vector<vector<int>> matrix) {
    int max = std::numeric_limits<int>::min();

    for_each(matrix.begin(), matrix.end(),
        [&max](const auto& v)
        {
            max = std::max(*max_element(v.begin(), v.end()), max);
        }
    );
    return max;
}

// تابع اضافه کردن هر نقشه جدیدی که با برنامه ساخته شده است در لیست نقشه‌ها در پلی‌آن
void newmap(vector<vector<int>> vec, int row, int col, int steps, string mapname) {
    if (!fs::exists(mapfile)) {
        fs::create_directory(mapfile);
    }
    string fullPath = mapfile + mapname + ".txt";
    ofstream file(fullPath);
    if (!file) {
        cerr << "Error File -_-: " << fullPath << endl;
        return;
    }
    file << row << " " << col << '\n' << steps << '\n';
    for (int i = 0; i < row; i++) {
        file << string(col * 6 + 1, '-') << '\n';
        file << "|";
        for (int j = 0; j < col; j++) {
            file << setw(5) << vec[i][j] << "|";
        }
        file << '\n';
    }
    file << string(col * 6 + 1, '-') << '\n';
    ofstream mapsfile("maps.txt", ios::app);
    mapsfile << "\n" << mapname;
}

// تابع بررسی اینکه آیا مختصات معتبر هستند یا نه 
bool is_Valid(int x, int y, int rows, int cols) {
    return x >= 0 && x < rows && y >= 0 && y < cols;
}

// تابع ایجاد مسیر اصلی در بازی
bool way(vector<vector<int>>& maze, int x, int y, int destX, int destY, int steps) {
    if (!is_Valid(x, y, maze.size(), maze[0].size())) {
        return false;
    }
    if (maze[x][y] == 0 || maze[destX][destY] == 0) {
        return false;
    }
    if (steps < 0) {
        return false;
    }
    if (x == destX && y == destY && steps == 0) {
        maze[x][y] = 0;
        return true;
    }
    maze[x][y] = 0;
    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
    srand(time(0));
    for (int i = 0; i < 4; ++i) {
        int j = rand() % (i + 1);
        swap(directions[i], directions[j]);
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if (way(maze, newX, newY, destX, destY, steps - 1)) {
            return true;
        }
    }
    maze[x][y] = SPECIAL_VALUE;
    return false;
}

// تابع ایجاد 0 بلاک های ماز
void blockmaker(vector<vector<int>>& matrix, int n) {
    int count = 0;
    srand(std::time(0));

    while (count < n) {
        size_t i = rand() % matrix.size();
        size_t j = rand() % matrix[i].size();

        if (matrix[i][j] == SPECIAL_VALUE) {
            matrix[i][j] = 0;
            ++count;
        }
    }
}

// تابع چاپ بازیمون
void printmaze(const vector<vector<int>>& maze, int min, int max) {
    const int rows = maze.size();
    const int cols = maze[0].size();
    const char* greenText = "\033[1;32m";
    const char* redText = "\033[1;31m";
    const char* yellowText = "\033[1;33m";
    const char* resetText = "\033[0m";
    cout << "-";
    for (int j = 0; j < cols; ++j) {
        cout << "------";
    }
    cout << endl;
    for (int i = 0; i < rows; ++i) {
        cout << "|";
        for (int j = 0; j < cols; ++j) {
            int currentValue = maze[i][j];
            if (currentValue == 0) {
                cout << yellowText << setw(5) << currentValue << resetText << "|";
            } else if (i == rows - 1 && j == cols - 1) {
                cout << redText << setw(5) << currentValue << resetText << "|";
            } else {
                if (currentValue < min && currentValue != 0) {
                    cout << greenText << setw(5) << currentValue + abs(max) * 2 + abs(min) * 2 + 1 << resetText << "|";
                } else {
                    cout << setw(5) << currentValue << "|";
                }
            }
        }
        cout << endl;
        cout << "-";
        for (int j = 0; j < cols; ++j) {
            cout << "------";
        }
        cout << endl;
    }
}

// تابع نمایش تاریخچه بازی
void showGameHistory() {
    ifstream file(historyFile);
    if (!file) {
        cout << "No history found! 😕" << endl;
        return;
    }
    string date, username, mapName, result;
    int timeSpent;
    cout << "Last 10 Games " << endl;
    while (getline(file, date)) {
        getline(file, username);
        getline(file, mapName);
        file >> timeSpent;
        file.ignore();
        getline(file, result);
        cout << "Date: " << date << "User: " << username << " | Map: " << mapName << " | Time: " << timeSpent << "s | Result: " << result << endl;
    }
    file.close();
}

// تابع ساخت بازی آسان
vector<vector<int>> easymazemaker() {
    random_device rd;
    mt19937 g(rd());
    string mapname;
    cout << "Map Name: ";
    cin.ignore(1, '\n');
    getline(cin, mapname);
    cout << endl;
    string checkrow, checkcol;
    int row, col;
    cout << "Size of your Maze" << endl << "Rows: ";
    try {
        cin >> checkrow;
        if (check_number(checkrow) == 0 || stoi(checkrow) <= 1) {
            throw checkrow;
        }
    }
    catch (...) {
        while (check_number(checkrow) == 0 || stoi(checkrow) <= 1) {
            cout << "Please enter the number of rows correctly" << endl << "The number of rows must be a digit greater than 1" << endl << "rows: ";
            cin >> checkrow;
        }
    }
    row = stoi(checkrow);
    cout << "columns:";
    try {
        cin >> checkcol;
        if (check_number(checkcol) == 0 || stoi(checkcol) <= 1) {
            throw checkcol;
        }
    }
    catch (...) {
        while (check_number(checkcol) == 0 || stoi(checkcol) <= 1) {
            cout << "Please enter the number of columns correctly" << endl << "The number of columns must be a digit greater than 1" << endl << "columns: ";
            cin >> checkcol;
        }
    }
    col = stoi(checkcol);
    int sum = 0;
    vector<vector<int>> maze(row, vector<int>(col));
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            maze[i][j] = SPECIAL_VALUE;
        }
    }
    vector<int> tartib;
    uniform_int_distribution<int> distribution(-3, 3);
    uniform_int_distribution<int> distribution2(2, 5);
    for (int i = 0; i < col - 1; i++) { tartib.push_back(1); }
    for (int i = 0; i < row - 1; i++) { tartib.push_back(0); }
    int y = 0;
    int x = 0;
    int val = 0;
    shuffle(tartib.begin(), tartib.end(), g);
    for (int i = 0; i < tartib.size(); i++) {
        val = distribution(g);
        while (val == 0) {
            val = distribution(g);
        }
        maze[y][x] = val;
        sum += val;
        while (sum == 0 && i == tartib.size() - 2) {
            sum -= val;
            val = distribution(g);
            while (val == 0) {
                val = distribution(g);
            }
            maze[y][x] = val;
            sum += val;
        }
        if (tartib[i] == 1) { x++; }
        else if (tartib[i] == 0) { y++; }
    }
    maze[row - 1][col - 1] = sum;
    blockmaker(maze, distribution2(g));
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (maze[i][j] == SPECIAL_VALUE) {
                val = distribution(g);
                while (val == 0) {
                    val = distribution(g);
                }
                maze[i][j] = val;
            }
        }
    }
    newmap(maze, row, col, row + col - 2, mapname);
    return maze;
}

// تابع ساخت بازی سخت
vector<vector<int>> hardmazemaker() {
    random_device rd;
    mt19937 g(rd());
    string mapname;
    cout << endl << "Map Name: ";
    cin.ignore(1, '\n');
    getline(cin, mapname);
    cout << endl;
    string checkrow, checkcol;
    int row, col;
    cout << "Size of your Maze: " << endl << "Rows: ";
    try {
        cin >> checkrow;
        if (check_number(checkrow) == 0 || stoi(checkrow) <= 1) {
            throw checkrow;
        }
    }
    catch (...) {
        while (check_number(checkrow) == 0 || stoi(checkrow) <= 1) {
            cout << "Please enter the number of rows correctly" << endl << "The number of rows must be a digit greater than 1" << endl << "rows: ";
            cin >> checkrow;
        }
    }
    row = stoi(checkrow);
    cout << "columns:";
    try {
        cin >> checkcol;
        if (check_number(checkcol) == 0 || stoi(checkcol) <= 1) {
            throw checkcol;
        }
    }
    catch (...) {
        while (check_number(checkcol) == 0 || stoi(checkcol) <= 1) {
            cout << "Please enter the number of columns correctly" << endl << "The number of columns must be a digit greater than 1" << endl << "columns: ";
            cin >> checkcol;
        }
    }
    col = stoi(checkcol);
    int sum = 0;
    string checkmin, checkmax;
    int min, max;
    cout << "Enter the minimum and maximum of your maze" << endl << "min: ";
    try {
        cin >> checkmin;
        if (check_number(checkmin) == 0) {
            throw checkmin;
        }
    }
    catch (...) {
        while (check_number(checkmin) == 0) {
            cout << "The minimum of your maze should be a number" << endl << "min: ";
            cin >> checkmin;
        }
    }
    min = stoi(checkmin);
    cout << "max:";
    try {
        cin >> checkmax;
        if (check_number(checkmax) == 0) {
            throw checkmax;
        }
    }
    catch (...) {
        while (check_number(checkmax) == 0) {
            cout << "The maximum of your maze should be a number" << endl << "max: ";
            cin >> max;
        }
    }
    max = stoi(checkmax);
    vector<vector<int>> maze(row, vector<int>(col));
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            maze[i][j] = SPECIAL_VALUE;
        }
    }
    string checksteps;
    int step;
    cout << "Enter the steps of your path: ";
    try {
        cin >> checksteps;
        if (check_number(checksteps) == 0 || stoi(checksteps) < 0) {
            throw checkmin;
        }
    }
    catch (...) {
        while (check_number(checksteps) == 0 || stoi(checksteps) < 0) {
            cout << "Steps of you path should be a positive number" << endl << "steps: ";
            cin >> checksteps;
        }
    }
    step = stoi(checksteps);
    if (!way(maze, 0, 0, row - 1, col - 1, step)) {
        cout << "There is no path with this number of steps. " << endl;
        while (!way(maze, 0, 0, row - 1, col - 1, step)) {
            cout << "Try again :) " << endl << "Enter the steps of your path here: ";
            try {
                cin >> checksteps;
                if (check_number(checksteps) == 0 || stoi(checksteps) < 0) {
                    throw checkmin;
                }
            }
            catch (...) {
                while (check_number(checksteps) == 0 || stoi(checksteps) < 0) {
                    cout << "Steps of you path should be a positive number" << endl << "steps: ";
                    cin >> checksteps;
                }
            }
            step = stoi(checksteps);
        }
    }
    string checkbmin, checkbmax;
    int blockmin, blockmax;
    cout << "Enter the minimum and maximum number of the blocks in your maze" << endl << "minimum number of blocks: ";
    try {
        cin >> checkbmin;
        if (check_number(checkbmin) == 0 || stoi(checkbmin) < 0) {
            throw checkbmin;
        }
    }
    catch (...) {
        while (check_number(checkbmin) == 0 || stoi(checkbmin) < 0) {
            cout << "The minimum number of blocks must be a positive number" << endl << "minimum number of blocks: ";
            cin >> checkbmin;
        }
    }
    blockmin = stoi(checkbmin);
    cout << "maximum number of blocks:";
    try {
        cin >> checkbmax;
        if (check_number(checkbmax) == 0 || stoi(checkbmax) < blockmin || stoi(checkbmax) > row * col - step) {
            throw checkbmax;
        }
    }
    catch (...) {
        if (check_number(checkbmax) == 0 || stoi(checkbmax) < blockmin) {
            while (check_number(checkbmax) == 0 || stoi(checkbmax) < min) {
                cout << "The maximum number of blocks must be a positive number greater than minimum number of blocks" << endl << "maximum number of blocks: ";
                cin >> checkbmax;
            }
        }
        else {
            while (stoi(checkbmax) > row * col - step) {
                cout << "Too many blocks for your path!" << endl << "maximum number of blocks: ";
                cin >> checkbmax;
            }
        }
    }
    blockmax = stoi(checkbmax);
    uniform_int_distribution<int> distribution(min, max);
    uniform_int_distribution<int> distribution1(blockmin, blockmax);
    sum = 0;
    int val = 0;
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (i == row - 1 && j == col - 1) {
                break;
            }
            if (maze[i][j] == 0) {
                val = distribution(g);
                while (val == 0) {
                    val = distribution(g);
                }
                maze[i][j] = val;
                sum += val;
                while (((i == row - 2 && j == col - 2) || (i == row - 1 && j == row - 2) || (j == col - 1 && i == row - 2)) && sum == 0) {
                    sum -= val;
                    val = distribution(g);
                    while (val == 0) {
                        val = distribution(g);
                    }
                    maze[i][j] = val;
                    sum += val;
                }
            }
        }
    }
    maze[row - 1][col - 1] = 0;
    blockmaker(maze, distribution1(g));
    maze[row - 1][col - 1] = sum;
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (maze[i][j] == SPECIAL_VALUE && ((i != row - 1) || (j != col - 1))) {
                val = distribution(g);
                while (val == 0) {
                    val = distribution(g);
                }
                maze[i][j] = val;
            }
        }
    }
    newmap(maze, row, col, step, mapname);
    return maze;
}

// تابع خواندن یک نقشه از یک فایل
vector<vector<int>> read_Map(string filename, int &targetSum) {
    ifstream file(filename);
    vector<vector<int>> maze;
    string line;
    int rows = 0, cols = 0;

    if (!file) {
        cerr << "Error opening file! -_-" << endl;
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
                while (pos < line.length() && (isdigit(line[pos]) || line[pos] == '-'))
                    pos++;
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

// تابع یافتن مسیر معتبر در بازی
vector<pair<int, int>> find_Valid_Path(vector<vector<int>> &maze, int targetSum) {
    int rows = maze.size();
    int cols = maze[0].size();
    vector<pair<int, int>> directions = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };    
    queue<Node> q;
    set<pair<int, int>> initialVisited = { {0, 0} };
    q.push({0, 0, maze[0][0], 1, { {0, 0} }, initialVisited});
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

// تابع ذخیره مسیر حل شده در یک فایل
void savePathToFile(string filename, vector<vector<int>> &maze, vector<pair<int, int>> path) {
    ofstream file(filename);
    if (!file) {
        cerr << "Error creating file! -_-" << endl;
        return;
    }
    int rows = maze.size();
    int cols = maze[0].size();
    vector<vector<string>> display(rows, vector<string>(cols, ""));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            display[i][j] = to_string(maze[i][j]);
        }
    }
    for (size_t i = 0; i + 1 < path.size(); i++) {
        int cx = path[i].first, cy = path[i].second;
        int nx = path[i+1].first, ny = path[i+1].second;
        string arrow = " ";
        if (nx == cx && ny == cy + 1) arrow = "→";
        else if (nx == cx && ny == cy - 1) arrow = "←";
        else if (nx == cx + 1 && ny == cy) arrow = "↓";
        else if (nx == cx - 1 && ny == cy) arrow = "↑";
        display[cx][cy] += " " + arrow;
    }
    if (!path.empty()) {
        display[path.front().first][path.front().second] += " *";
        display[path.back().first][path.back().second] += " *";
    }
    int cellWidth = 6;
    for (int i = 0; i < rows; i++) {
        file << string(cols * (cellWidth + 1) + 1, '-') << "\n";
        for (int j = 0; j < cols; j++) {
            file << "| " << setw(cellWidth - 1) << display[i][j] << " ";
        }
        file << "|\n";
    }
    file << string(cols * (cellWidth + 1) + 1, '-') << "\n";
    file.close();
}

// تابع حل بازی 
void solveMaze() {
    string inputFile;
    cout << "Enter the path to the maze file for exmaple (e.g., E:/Me/VsCode/C++/Maze_Maverick/Map/): ";
    cin >> inputFile;
    if (!fs::exists(inputFile)) {
        cout << "File does not exist! Please check the path and try again." << endl;
        return;
    }

    filesystem::path inputPath(inputFile);
    filesystem::path outputPath = mapfile + "halesh_" + inputPath.filename().string();
    string outputFile = outputPath.string();

    int targetSum;
    vector<vector<int>> maze = read_Map(inputFile, targetSum);

    vector<pair<int, int>> path = find_Valid_Path(maze, targetSum);

    if (path.empty()) {
        cout << "No valid path found!" << endl;
    } else {
        cout << "Path found! Saving to " << outputFile << endl;
        savePathToFile(outputFile, maze, path);
    }
}

// تابع انتخاب یک نقشه از نقشه‌های موجود
string choosmap() {
    string str;
    ifstream file("maps.txt");
    vector<string> vec;
    while (getline(file, str)) {
        if (!str.empty()) {
            vec.push_back(str);
        }
    }
    file.close();

    if (vec.empty()) {
        cerr << "No maps available!" << endl;
        return "";
    }

    for (int i = 0; i < vec.size(); i++) {
        cout << i + 1 << "." << vec[i] << endl;
    }

    string choice;
    cout << "Enter your choice: ";
    cin >> choice;

    if (check_number(choice) == 0 || stoi(choice) < 1 || stoi(choice) > vec.size()) {
        while (check_number(choice) == 0 || stoi(choice) < 1 || stoi(choice) > vec.size()) {
            cout << endl << "Invalid choice" << endl << "Enter your choice: ";
            cin >> choice;
        }
    }

    int index = stoi(choice) - 1;
    string mapname = vec[index];

    // بررسی طول mapname و اضافه کردن .txt در صورت نیاز
    if (mapname.size() < 4 || mapname.substr(mapname.size() - 4) != ".txt") {
        mapname += ".txt";
    }

    return mapname;
}

// تابع بررسی اینکه آیا یک فایل وجود دارد یا خیر
inline bool exists_test(const std::string& name) {
    ifstream f(name.c_str());
    return f.good();
}

// تابع تبدیل فایل کاربر به یک بردار
vector<vector<int>> userfiletovec(string& mapname) {
    vector<vector<int>> vec;
    string checktxt;
    if (mapname.size() > 4) 
    {
        checktxt = mapname.substr(mapname.size() - 4, 4);
        if (checktxt != ".txt") {
            mapname = mapname + ".txt";
        }
    }
    else {
        mapname = mapname + ".txt";
    }
    int exists = exists_test(mapname);
    if (exists == 0) {
        cout << "file does not exist!";
        while (exists == 0) {
            cout << "enter the name of your file correctly or enter '>' to exit: ";
            cin >> mapname;
            if (mapname == ">") {
                vec.push_back({ 0 });
                return vec;
            }
            else {
                if (mapname.size() > 4) {
                    checktxt = mapname.substr(mapname.size() - 4, 4);
                    if (checktxt != ".txt") {
                        mapname = mapname + ".txt";
                    }
                }
                else {
                    mapname = mapname + ".txt";
                }

                exists = exists_test(mapname);
            }
        }
    }
    ifstream file(mapname);
    string row, col;
    string steps;
    file >> row >> col >> steps;
    int row1 = stoi(row);
    int col1 = stoi(col);
    string** arr = new string * [row1];
    for (int i = 0; i < row1; i++) {
        arr[i] = new string[col1];
    }
    for (int i = 0; i < stoi(row); i++) {
        for (int j = 0; j < stoi(col); j++) {
            file >> arr[i][j];
        }
    }
    for (int i = 0; i < stoi(row); i++) {
        vec.push_back(vector<int>());
        for (int j = 0; j < stoi(col); j++) {
            int temp = stoi(arr[i][j]);
            vec[i].push_back(temp);
        }
    }
    mapname.erase(mapname.size() - 4, 4);
    return vec;
}

// تابع تبدیل فایل نقشه‌های موجود به یک بردار
vector<vector<int>> filetovec(string mapname) {
    string checktxt = mapname.substr(mapname.size() - 4, 4);
    if (checktxt != ".txt") {
        mapname = mapname + ".txt";
    }
    ifstream file(mapname);
    string row, col;
    string steps;
    file >> row >> col >> steps;
    int row1 = stoi(row);
    int col1 = stoi(col);
    string** arr = new string * [row1];
    for (int i = 0; i < row1; i++) {
        arr[i] = new string[col1];
    }
    vector<vector<int>> vec;
    for (int i = 0; i < stoi(row); i++) {
        for (int j = 0; j < stoi(col); j++) {
            file >> arr[i][j];
        }
    }
    for (int i = 0; i < stoi(row); i++) {
        vec.push_back(vector<int>());
        for (int j = 0; j < stoi(col); j++) {
            vec[i].push_back(stoi(arr[i][j]));
        }
    }
    return vec;
}

// تابع دریافت تعداد مراحل از یک فایل نقشه
int getstepsfromfile(string mapname) {
    string checktxt = mapname.substr(mapname.size() - 4, 4);
    if (checktxt != ".txt") {
        mapname = mapname + ".txt";
    }
    ifstream file(mapname);
    string row, col;
    string steps;
    file >> row >> col >> steps;
    int steps1 = stoi(steps);
    return steps1;
}

// تابع بررسی اینکه آیا حرکت معتبر است در ماز پلی
bool valid_moveplay(vector<vector<int>>& maze, int x, int y, int minyy) {
    return x >= 0 && y >= 0 && x < maze.size() && y < maze[0].size() &&
        (maze[x][y] != 0 && (maze[x][y] >= minyy || (maze[x][y] < minyy && x == maze.size() - 1 && y == maze[0].size() - 1)));
}

// تابع چاپ ماز در ماز پلی
void printmazeplay(const vector<vector<int>>& array, int min, int max, int x, int y) {
    const int numRows = array.size();
    const int numCols = (numRows > 0) ? array[0].size() : 0;

    const char* greenText = "\033[1;32m";
    const char* redText = "\033[1;31m";
    const char* bluetext = "\033[34m";
    const char* yellowText = "\033[1;33m";
    const char* resetText = "\033[0m";

    cout << "*";
    for (int j = 0; j < numCols; ++j) {
        cout << "------";
    }
    cout << endl;

    for (int i = 0; i < numRows; ++i) {
        cout << "|";
        for (int j = 0; j < numCols; ++j) {
            int currentValue = array[i][j];
            if (currentValue == 0) {
                cout << yellowText << setw(5) << currentValue << resetText << "|";
            }
            else if (x == i && y == j) {
                cout << bluetext << setw(5) << currentValue << resetText << "|";
            }
            else if (i == numRows - 1 && j == numCols - 1) {
                cout << redText << setw(5) << currentValue << resetText << "|";
            }
            else {
                if (currentValue < min && currentValue != 0) {
                    cout << greenText << setw(5) << currentValue + abs(max) * 2 + abs(min) * 2 + 1 << resetText << "|";
                }
                else {
                    cout << setw(5) << currentValue << "|";
                }
            }
        }
        cout << endl;

        cout << "*";
        for (int j = 0; j < numCols; ++j) {
            cout << "------";
        }
        cout << endl;
    };
}

// تابع بازی در ماز
int play(vector<vector<int>> maze, int min, int max, int& steps) {
    char play;
    int sum = 0;
    int x = 0, y = 0;
    int adjustment = 2 * (abs(min) + abs(max)) + 1;
    cout << "start playing:" << endl;
    cout << "You Fucking do it my boy 😉" << endl;
    cout << "w to go up" << endl;
    cout << "s to go down" << endl;
    cout << "a to go left" << endl;
    cout << "d to go right" << endl;
    cout << "Lets go baby ╰(*°▽°*)╯" << endl;
    printmazeplay(maze, min, max, 0, 0);
    while (steps > 0 && !(x == maze.size() - 1 && y == maze[0].size() - 1) && (valid_moveplay(maze, x - 1, y, min)
        || valid_moveplay(maze, x + 1, y, min) || valid_moveplay(maze, x, y - 1, min) || valid_moveplay(maze, x, y + 1, min))) {
        char play = _getch();
        if (play == 'a' || play == 'A') {
            y--;
            if (valid_moveplay(maze, x, y, min)) {
                y++;
                sum += maze[x][y];
                maze[x][y] -= adjustment;
                y--;
                steps--;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
            else {
                y++;
                cout << "you cant go there" << endl;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
        }
        else if (play == 'd' || play == 'D') {
            y++;
            if (valid_moveplay(maze, x, y, min)) {
                y--;
                sum += maze[x][y];
                maze[x][y] -= adjustment;
                y++;
                steps--;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
            else {
                y--;
                cout << "you cant go there" << endl;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
        }
        else if (play == 's' || play == 'S') {
            x++;
            if (valid_moveplay(maze, x, y, min)) {
                x--;
                sum += maze[x][y];
                maze[x][y] -= adjustment;
                x++;
                steps--;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
            else {
                x--;
                cout << "you cant go there" << endl;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
        }
        else if (play == 'w' || play == 'W') {
            x--;
            if (valid_moveplay(maze, x, y, min)) {
                x++;
                sum += maze[x][y];
                maze[x][y] -= adjustment;
                x--;
                steps--;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
            else {
                x++;
                cout << "you cant go there" << endl;
                printmazeplay(maze, min, max, x, y);
                cout << "steps left:" << steps << endl;
                cout << "sum:" << sum << endl;
            }
        }
        else {
            cout << "w to go up" << endl;
            cout << "s to go down" << endl;
            cout << "a to go left" << endl;
            cout << "d to go right" << endl;
        }
    }
    if (steps == 0 && x == maze.size() - 1 && y == maze[0].size() - 1 && maze[x][y] == sum) {
        cout << "\u001b[32;1m------> God Joub Man <------\u001b[0m" << endl;
        cout << "\u001b[32;1m------>    You Win   <------\u001b[0m" << endl;
        return 1;
    }
    else {
        cout << " \u001b[31m------>  You're a loserrrrrrrrrrrrrr ^o^  <------\u001b[0m" << endl;
        return 0;
    }
}

// تابع دریافت زمان 
std::string get_localtime() {
    char buffer[80];
    time_t now = std::time(nullptr);
    struct tm localTime;
    localtime_s(&localTime, &now);
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d-%H:%M:%S", &localTime);
    return std::string(buffer);
}

// ساختار زمان
struct time {
    int minutes;
    int seconds;
};

// ساختار ذخیره اطلاعات کاربر
struct userinfo {
    string name;
    int playcount;
    int wincount;
    string lastwin;
    int playingtime;
    int winplayingtime;
};

// تابع دریافت اطلاعات کاربر از فایل
userinfo getuserinfo(string name) {
    ifstream usernamesfile("username.txt");
    vector<string> usernames;
    string str;
    int check = 0;
    while (getline(usernamesfile, str)) {
        if (!str.empty()) {
            usernames.push_back(str);
            if (str == name) {
                check++;
                break;
            }
        }
    }
    userinfo user;
    if (check == 1) {
        name = name + ".txt";
        ifstream userfile(name);
        string playcount, wincount, playingtime, winplayingtime;
        getline(userfile, user.name);
        getline(userfile, playcount);
        getline(userfile, wincount);
        getline(userfile, user.lastwin);
        getline(userfile, playingtime);
        getline(userfile, winplayingtime);
        user.playcount = stoi(playcount);
        user.wincount = stoi(wincount);
        user.playingtime = stoi(playingtime);
        user.winplayingtime = stoi(winplayingtime);
        userfile.close();
    }
    else {
        user.name = name;
        user.playcount = 0;
        user.wincount = 0;
        user.lastwin = "never";
        user.playingtime = 0;
        user.winplayingtime = 0;
        ofstream usersfile("username.txt", ios::app);
        usersfile << "\n" << user.name;
        name = name + ".txt";
        ofstream thisuserfile(name);
        thisuserfile << user.name << "\n" << user.playcount << "\n" << user.wincount << "\n" << user.lastwin << "\n" << user.playingtime << "\n" << user.winplayingtime << "\n";
    }
    return user;
}

// تابع به‌روزرسانی اطلاعات کاربر بعد از بازی
void updateuserinfo(userinfo user, int gameresult, int playingtime) {
    user.playcount++;
    user.playingtime += playingtime;
    if (gameresult == 1) {
        user.wincount++;
        user.lastwin = get_localtime();
        user.winplayingtime += playingtime;
    }
    string name = user.name + ".txt";
    ofstream userfile(name);
    userfile << user.name << "\n" << user.playcount << "\n" << user.wincount << "\n" << user.lastwin << "\n" << user.playingtime << "\n" << user.winplayingtime << "\n";
}

// تابع چاپ اطلاعات کاربر
void printuserinfo(userinfo user) {
    struct time playtime;
    playtime.minutes = user.playingtime / 60;
    playtime.seconds = user.playingtime % 60;
    cout << endl << "\u001b[1m Name: " << "\u001b[0m " << user.name << endl << "\u001b[24m Play count: " << "\u001b[0m " << user.playcount << endl << "\u001b[27m Win count: " << "\u001b[0m " << user.wincount << endl << "\u001b[30m Last win date: " << "\u001b[0m " << user.lastwin << endl << "\u001b[45m Time spent on playing: " << "\u001b[0m " << playtime.minutes << " minutes and " << playtime.seconds << " seconds" << endl;
}

// ساختار ذخیره تاریخچه
struct history {
    string playername;
    string mapname;
    string result;
    string date;
    int playingtime;
};

// تابع دریافت تاریخچه از فایل
vector <history>  gethistory() {
    ifstream historyfile("history.txt");
    vector <history> historyvec;
    history vecfill;
    for (int i = 0; i < 10; i++) {
        historyvec.push_back(vecfill);
    }
    string playingtime;
    for (int i = 0; i < 10; i++) {
        getline(historyfile, historyvec[i].playername);
        getline(historyfile, historyvec[i].mapname);
        getline(historyfile, historyvec[i].result);
        getline(historyfile, historyvec[i].date);
        getline(historyfile, playingtime);
        historyvec[i].playingtime = stoi(playingtime);
    }
    historyfile.close();
    return historyvec;
}

// تابع به‌روزرسانی تاریخچه بعد از یک بازی
void updatehistory(string playername, string mapname, int result, int playingtime, vector<history> historyvec) {
    history thisgame;
    thisgame.playername = playername;
    thisgame.mapname = mapname;
    if (result == 1) {
        thisgame.result = "win";
    }
    else {
        thisgame.result = "loose";
    }
    thisgame.date = get_localtime();
    thisgame.playingtime = playingtime;
    historyvec.erase(historyvec.begin());
    historyvec.push_back(thisgame);
    ofstream historyfile("history.txt");
    for (int i = 0; i < 10; i++) {
        historyfile << historyvec[i].playername << "\n" << historyvec[i].mapname << "\n" << historyvec[i].result << "\n" << historyvec[i].date << "\n" << historyvec[i].playingtime << "\n";
    }
}

// تابع نمایش تاریخچه بازی
void showhistory(vector<history> vec) {
    cout << endl << "\u001b[40m ----------> Game History <----------\u001b[0m" << endl << endl;
    struct time playtime[10];
    for (int i = 9; i >= 0; i--) {
        playtime[i].minutes = vec[i].playingtime / 60;
        playtime[i].seconds = vec[i].playingtime % 60;
        if (i % 2 == 0) {
            cout << 10 - i << "\u001b[35;1m.Player Name: " << "\u001b[0m " << vec[i].playername << endl << "\u001b[35;1mMap name: " << "\u001b[0m " << vec[i].mapname << endl << "\u001b[35;1mResult: " << "\u001b[0m " << vec[i].result << endl << "\u001b[35;1mDate: " << "\u001b[0m " << vec[i].date << endl << "\u001b[35;1mPlaying time: " << "\u001b[0m " << playtime[i].minutes << " minutes and  " << playtime[i].seconds << " seconds" << endl << endl;
        }
        else {
            cout << 10 - i << "\u001b[33;1m.Player Name: " << "\u001b[0m " << vec[i].playername << endl << "\u001b[33;1mMap name: " << "\u001b[0m " << vec[i].mapname << endl << "\u001b[33;1mResult: " << "\u001b[0m " << vec[i].result << endl << "\u001b[33;1mDate: " << "\u001b[0m " << vec[i].date << endl << "\u001b[33;1mPlaying time: " << "\u001b[0m " << playtime[i].minutes << " minutes and  " << playtime[i].seconds << " seconds" << endl << endl;
        }
    }
}

// ساختار ذخیره اطلاعات برترین بازیکنان
struct topplayer {
    string name;
    int wincount;
    time_t playingtime;
};
void updatetopplayers(userinfo user) {
    string wincount, winplayingtime;
    topplayer thisuser;
    thisuser.name = user.name;
    thisuser.wincount = user.wincount;
    thisuser.playingtime = user.winplayingtime;
    ifstream topplayerfile(Leaderboard_file);
    if (!topplayerfile) {
        cerr << "Error: Could not open Leaderboard file!" << endl;
        return;
    }
    topplayer tops[4];
    topplayer tmptops[3];
    int check = 0;
    for (int i = 0; i < 3; i++) {
        if (!getline(topplayerfile, tops[i].name)) {
            cerr << "Error: Invalid data in Leaderboard file (missing name)!" << endl;
            return;
        }
        if (!getline(topplayerfile, wincount)) {
            cerr << "Error: Invalid data in Leaderboard file (missing win count)!" << endl;
            return;
        }
        if (!getline(topplayerfile, winplayingtime)) {
            cerr << "Error: Invalid data in Leaderboard file (missing playing time)!" << endl;
            return;
        }
        // بررسی اینکه آیا مقادیر رشته‌ای معتبر هستند قبل از تبدیل به عدد صحیح
        if (wincount.empty() || winplayingtime.empty()) {
            cerr << "Error: Invalid data in Leaderboard file (empty values)!" << endl;
            return;
        }
        try {
            tops[i].wincount = stoi(wincount);
            tops[i].playingtime = stoi(winplayingtime);
        } catch (const std::invalid_argument& e) {
            cerr << "Error: Invalid data in Leaderboard file (non-numeric values)! " << e.what() << endl;
            return;
        }
        tmptops[i] = tops[i];
    }
    for (int i = 0; i < 3; i++) {
        if (thisuser.name == tops[i].name) {
            check++;
            break;
        }
    }
    topplayerfile.close();
    if (check == 0) {
        for (int i = 0; i < 3; i++) {
            if (thisuser.wincount >= tops[i].wincount) {
                if (thisuser.wincount > tops[i].wincount) {
                    auto buffer = tops[i];
                    tops[i] = thisuser;
                    tops[i + 1] = buffer;
                    break;
                }
                if (thisuser.wincount == tops[i].wincount) {
                    if (thisuser.playingtime < tops[i].playingtime) {
                        auto buffer = tops[i];
                        tops[i] = thisuser;
                        tops[i + 1] = buffer;
                        break;
                    }
                }
            }
        }
    } else {
        for (int i = 0; i < 3; i++) {
            if (tops[i].name == thisuser.name) {
                int tartib = i;
                tops[i] = thisuser;
                for (int j = i - 1; j >= 0; j--) {
                    if (tops[tartib].wincount >= tops[j].wincount) {
                        if (tops[tartib].wincount > tops[j].wincount) {
                            auto buffer = tops[j];
                            tops[j] = tops[tartib];
                            tops[j + 1] = buffer;
                            tartib--;
                        }
                    }
                }
            }
        }
    }
    ofstream newtops(Leaderboard_file);
    for (int i = 0; i < 3; i++) {
        newtops << tops[i].name << "\n" << tops[i].wincount << "\n" << tops[i].playingtime << "\n";
    }
}

void showtopplayers() {
    cout << "\u001b[2m ----------> Leader Board <----------\u001b[0m" << endl << endl;
    ifstream topplayerfile(Leaderboard_file);
    if (!topplayerfile) {
        cerr << "Error: Could not open Leaderboard file!" << endl;
        return;
    }
    topplayer tops[3];
    struct time playtime[3];
    for (int i = 0; i < 3; i++) {
        string wincount, winplayingtime;
        if (!getline(topplayerfile, tops[i].name)) {
            cerr << "Error: Invalid data in Leaderboard file (missing name)!" << endl;
            return;
        }
        if (!getline(topplayerfile, wincount)) {
            cerr << "Error: Invalid data in Leaderboard file (missing win count)!" << endl;
            return;
        }
        if (!getline(topplayerfile, winplayingtime)) {
            cerr << "Error: Invalid data in Leaderboard file (missing playing time)!" << endl;
            return;
        }
        // بررسی اینکه آیا مقادیر رشته‌ای معتبر هستند قبل از تبدیل به عدد صحیح
        if (wincount.empty() || winplayingtime.empty()) {
            cerr << "Error: Invalid data in Leaderboard file (empty values)!" << endl;
            return;
        }
        try {
            tops[i].wincount = stoi(wincount);
            tops[i].playingtime = stoi(winplayingtime);
        } catch (const std::invalid_argument& e) {
            cerr << "Error: Invalid data in Leaderboard file (non-numeric values)! " << e.what() << endl;
            return;
        }
        playtime[i].minutes = tops[i].playingtime / 60;
        playtime[i].seconds = tops[i].playingtime % 60;
    }
    for (int i = 0; i < 3; i++) {
        if (1 % 2 == 0) {
            cout << endl << i + 1 << "\u001b[33;1m. Name:" << "\u001b[0m" << tops[i].name << endl << " \u001b[33;1mScore: " << "\u001b[0m" << tops[i].wincount << endl << "\u001b[33;1mPlaying time: " << "\u001b[0m" << playtime[i].minutes << " minutes and  " << playtime[i].seconds << " seconds" << endl << endl;
        } else {
            cout << endl << i + 1 << "\u001b[35;1m. Name:" << "\u001b[0m" << tops[i].name << endl << " \u001b[35;1mScore: " << "\u001b[0m" << tops[i].wincount << endl << "\u001b[35;1mPlaying time: " << "\u001b[0m" << playtime[i].minutes << " minutes and  " << playtime[i].seconds << " seconds" << endl << endl;
        }
    }
}
void Kirismas() {
    cout << endl << "\u001b[50m ---------->  It's time to play baby =)  <----------\u001b[0m" << endl << endl;
    cout << "Name: ";
    string username;
    getline(cin, username);
menu:
    cout << endl;
    cout << "*******************************************************************************" << endl;
    cout << "                                      ⨥" << endl;
    cout << "                                      ^        " << endl;
    cout << "                                     / \\       " << endl;
    cout << "                                    /   \\     " << endl;
    cout << "                                   /     \\    " << endl;
    cout << "                                  /       \\   " << endl;
    cout << "                                 /         \\  " << endl;
    cout << "                                /           \\           " << endl;
    cout << "                               /             \\          " << endl;
    cout << "                              /               \\         " << endl;
    cout << "                             /                 \\        " << endl;
    cout << "                            /                   \\       " << endl;
    cout << "                           /                     \\      " << endl;
    cout << "                          /   \u001b[31;1m1. Making new maze\u001b[0m  \\     " << endl;
cout << "                         /    \u001b[33;1m2. Playground\u001b[0m        \\    " << endl;
cout << "                        /     \u001b[32;1m3. Solve a maze\u001b[0m       \\   " << endl;
cout << "                       /      \u001b[34;1m4. User information\u001b[0m    \\  " << endl;
cout << "                      /       \u001b[36;1m5. History\u001b[0m              \\ " << endl;
cout << "                     /        \u001b[35;1m6. Leaderboard\u001b[0m           \\" << endl;
cout << "                    /         \u001b[31m7. Exit\u001b[0m                   \\" << endl;
    cout << "                   /_____________________________________\\" << endl;
    cout << "                                 |       |                 " << endl;
    cout << "                                 |       |                 " << endl;
    cout << "                                 |  (❤️ ) |                 " << endl;
    cout << "                                 |       |                 " << endl;
    cout << "                                 |       |                 " << endl;
    cout << "                                 |       |                 " << endl;
    cout << "*******************************************************************************" << endl;
    string choice;
    cin >> choice;
    if (choice != "1" && choice != "2" && choice != "3" && choice != "4" && choice != "5" && choice != "6" && choice != "7" && choice != "0") {
        while (choice != "1" && choice != "2" && choice != "3" && choice != "4" && choice != "5" && choice != "6" && choice != "7" && choice != "0") {
            cout << endl << "Invalid choice" << endl << "Enter your choice: " << endl;
            cin >> choice;
        }
    }
    if (choice == "1") {
    newmaze:
        cout << endl << "\u001b[31m ----------> Make a New Maze <----------\u001b[0m" << endl;
        cout << endl << "1.Easy mode" << endl << "2.Hard mode" << endl << "Enter your choice: ";
        cin >> choice;
        if (choice == "1") {
            vector<vector<int>> maze = easymazemaker();
            printmaze(maze, -3, 3);
        }
        else if (choice == "2") {
            vector<vector<int>> maze = hardmazemaker();
            int min = minelement(maze);
            int max = maxelement(maze);
            printmaze(maze, min, max);
        }
        else {
            while (choice != "1" && choice != "2") {
                cout << endl << "Invalid choice" << endl << "Enter fukind 1 or 2 Bich:" << endl;
                cin >> choice;
                if (choice == "0")
                {
                    goto menu;
                }
            }
            if (choice == "1") {
                vector<vector<int>> maze = easymazemaker();
                printmaze(maze, -3, 3);
            }
            else if (choice == "2") {
                vector<vector<int>> maze = hardmazemaker();
                int min = minelement(maze);
                int max = maxelement(maze);
                printmaze(maze, min, max);
            }
        }
        cout << "Good..." << endl << "Back to menu..." << endl;
        cout << endl;
        goto menu;
    }
    else if (choice == "2") {
    playground:
        cout << endl << "\u001b[9m ----------> PLAYGROUND <----------\u001b[0m" << endl;
        cout << endl << "1.Choose from existing map" << endl << "2.Import a custom map" << endl << "Enter your choice: ";
        cin >> choice;
        if (choice != "1" && choice != "2") {
            while (choice != "1" && choice != "2") {
                cout << endl << "Invalid choice" << endl << "Enter 1 or 2 Bich:" << endl;
                cin >> choice;
                if (choice == "0") {
                    goto menu;
                }
            }
        }
        if (choice == "1") {
            cout << endl;
            string mapname = choosmap();
            vector<vector<int>> maze = filetovec(mapname);
            int min = minelement(maze);
            int max = maxelement(maze);
            int steps = getstepsfromfile(mapname);
            auto start = std::chrono::high_resolution_clock::now(); 
            int result = play(maze, min, max, steps);
            auto stop = std::chrono::high_resolution_clock::now(); 
            auto duration = std::chrono::duration_cast<std::chrono::seconds>(stop - start); 
            int playingtime = duration.count();
            if (playingtime < 60) {
                cout << endl << "Your playing time: " << playingtime << " seconds" << endl;
            }
            else {
                struct time playtime;
                playtime.minutes = playingtime / 60;
                playtime.seconds = playingtime % 60;
                cout << endl << "Your playing time: " << playtime.minutes << " minutes and " << playtime.seconds << "seconds" << endl;
            }
            userinfo thisuser = getuserinfo(username);
            updateuserinfo(thisuser, result, playingtime);
            thisuser = getuserinfo(username);
            vector<history> gamehistory = gethistory();
            updatehistory(username, mapname, result, playingtime, gamehistory);
            updatetopplayers(thisuser);
            cout << endl << "\u001b[13m ----------> YOUR UPDATED USER INFORMATION <----------\u001b[0m" << endl;
            printuserinfo(thisuser);
            cout << endl;
            cout << endl << endl << "Good Man!" << endl << "Back to menu..." << endl;
            cout << endl;
            goto menu;
        }
        else if (choice == "2") {
            cout << endl;
            string mapname;
            cout << "Enter the name of your file: ";
            cin >> mapname;
            cout << endl;
            vector<vector<int>> maze = userfiletovec(mapname);
            if (maze.size() == 1) {
                goto menu;
            }
            int min = minelement(maze);
            int max = maxelement(maze);
            int steps = getstepsfromfile(mapname);
            auto start = std::chrono::high_resolution_clock::now(); 
            int result = play(maze, min, max, steps);
            auto stop = std::chrono::high_resolution_clock::now(); 
            auto duration = std::chrono::duration_cast<std::chrono::seconds>(stop - start); 
            int playingtime = duration.count();
            if (playingtime < 60) {
                cout << endl << "Your playing time: " << playingtime << " seconds" << endl;
            }
            else {
                struct time playtime;
                playtime.minutes = playingtime / 60;
                playtime.seconds = playingtime % 60;
                cout << endl << "Your playing time: " << playtime.minutes << " minutes and " << playtime.seconds << "seconds" << endl;
            }
            userinfo thisuser = getuserinfo(username);
            updateuserinfo(thisuser, result, playingtime);
            thisuser = getuserinfo(username);
            vector<history> gamehistory = gethistory();
            updatehistory(username, mapname, result, playingtime, gamehistory);
            updatetopplayers(thisuser);
            cout << endl << "\u001b[17m ----------> YOUR UPDATED USER INFORMATION <----------\u001b[0m" << endl;
            printuserinfo(thisuser);
            cout << endl;
            cout << endl << endl << "Good Man!" << endl << "Back to menu..." << endl;
            cout << endl;
            goto menu;
        }
    }
    else if (choice == "3") {
        solveMaze();
        goto menu;
    }
    else if (choice == "4") {
        userinfo thisuserinfo = getuserinfo(username);
        cout << endl << "Here you are: " << endl;
        cout << endl << "\u001b[20m ----------> YOUR USER INFORMATION <----------\u001b[0m" << endl;
        printuserinfo(thisuserinfo);
        cout << endl << endl << "Back to menu..." << endl;
        cout << endl;
        goto menu;
    }
    else if (choice == "5") {
        showGameHistory();
        goto menu;
    }
    else if (choice == "6") {
        showtopplayers();
        cout << endl << endl << endl << "Back to menu..." << endl;
        cout << endl;
        goto menu;
    }
    else if (choice == "7") {
        return;
    }
}
int main() {
    Kirismas();
    return 0;
}

