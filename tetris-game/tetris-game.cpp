#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>

using namespace std;

const int WIDTH_SCREEN = 10;
const int HEIGHT_SCREEN = 20;

using Cells = vector<pair<int, int>>;

//Set of pieces: name -> list of rotations, each rotation is a set of cells (dx, dy)
map<char, vector<Cells>> SHAPES = {
  {'I', {{{0, 0}, {1, 0}, {2, 0}, {3, 0}},{{1, 0}, {1, 1}, {1, 2}, {1, 3}}}},
  {'O', {{{0, 0}, {1, 0}, {0, 1}, {1, 1}}}},
  {'T', {{{1, 0}, {0, 1}, {1, 1}, {2, 1}},{{1, 0}, {1, 1}, {1, 2}, {2, 1}},
        {{0, 1}, {1, 1}, {2, 1}, {1, 2}},{{0, 1}, {1, 0}, {1, 1}, {1, 2}}}},
  {'L', {{{0, 0}, {0, 1}, {0, 2}, {1, 2}},{{0, 0}, {1, 0}, {2, 0}, {0, 1}},  
        {{1, 0}, {2, 0}, {2, 1}, {2, 2}},{{2, 1}, {0, 2}, {1, 2}, {2, 2}}}},
};

bool fits(const vector<string>& board, const Cells& cells, int x, int y) {
  //Is it possible to place the pieces on the board at position (x, y)?
  for (const auto& [dx, dy] : cells) {
    int new_x = x + dx, new_y = y + dy;
    if (new_x < 0 || new_x >= WIDTH_SCREEN || new_y >= HEIGHT_SCREEN) return false;
    if (new_y >= 0 && board[new_y][new_x] != ' ') return false;
  }
  return true;
}

void lockPiece(vector<string>& board, const Cells& cells, int x, int y) {
  //Secure the piece on the field.
  for (const auto& [dx, dy] : cells) board[y + dy][x + dx] = '#';
}

pair<vector<string>, int> clearRows(const vector<string>& board) {
  //Delete the filled rows and shift the others down.
  vector<string> remaining;
  for (const auto& row : board)
    if (row.find(' ') != string::npos) remaining.push_back(row);
  int cleared = HEIGHT_SCREEN - static_cast<int>(remaining.size());
  for (int i = 0; i < cleared; ++i)
    remaining.insert(remaining.begin(), string(WIDTH_SCREEN, ' '));
  return {remaining, cleared};
}

string trimLower(string s) {
  size_t begin = s.find_first_not_of(" \t\r\n");
  if (begin == string::npos) return "";
  size_t end = s.find_last_not_of(" \t\r\n");
  s = s.substr(begin, end - begin + 1);
  for (char& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
  return s;
}

vector<string> draw(const vector<string>& board, const Cells& cells, int x, int y) {
  //A copy of the field with a falling piece placed over the fixed cells.
  vector<string> canvas = board;
  for (const auto& [dx, dy] : cells) canvas[y + dy][x + dx] = '*';
  return canvas;
}

void show(const vector<string>& board, int lines, char nextName = 0) {
  cout << '+' << string(WIDTH_SCREEN, '-') << "+\n";
  for (const auto& row : board) cout << '|' << row << "|\n";
  cout << '+' << string(WIDTH_SCREEN, '-') << "+\n";
  cout << "Rows removed: " << lines << "\n";
  if (nextName != 0) {
    const Cells& cells = SHAPES[nextName][0];
    int rows = 0;
    for (const auto& [dx, dy] : cells) rows = max(rows, dy + 1);
    vector<string> mini(rows, string(4, ' '));
    for (const auto& [dx, dy] : cells) mini[dy][dx] = '*';
    cout << "Next: " << nextName << "\n";
    for (const auto& row : mini) cout << row << "\n";
  }
}

int main() {
  mt19937 rng(random_device{}());
  vector<char> names;
  for (const auto& [name, rotations] : SHAPES) names.push_back(name);
  auto randomShape = [&names, &rng]() { return names[rng() % names.size()]; };

  vector<string> board(HEIGHT_SCREEN, string(WIDTH_SCREEN, ' '));
  int lines = 0;
  char nextName = randomShape();
  while (true) {
    //char name = randomShape();
    //The shown figure will become the current one.
    char name = nextName;      
    int rotation = 0;
    Cells cells = SHAPES[name][rotation];
    int x = WIDTH_SCREEN / 2 - 2;
    int y = 0;
    if (!fits(board, cells, x, y)) {
      show(board, lines);
      cout << "The game is over!\n";
      break;
    }

    while (true) {
      show(draw(board, cells, x, y), lines);
      cout << "Command (left/right/rotate/skip): ";
      string raw;
      if (!getline(cin, raw)) return 0;
      string cmd = trimLower(raw);

      int newX = x, newRot = rotation;
      if (cmd == "left" || cmd == "a") {
        newX -= 1;
      }
      else if (cmd == "right" || cmd == "d") {
        newX += 1;
      }
      else if (cmd == "rotate" || cmd == "r") {
        newRot = (rotation + 1) % static_cast<int>(SHAPES[name].size());
      }
      else if (cmd == "exit" || cmd == "quit") {
        return 0;
      }

      Cells newCells = SHAPES[name][newRot];
      if (fits(board, newCells, newX, y)) {
        x = newX;
        rotation = newRot;
        cells = newCells;
      }

      if (fits(board, cells, x, y + 1)) {
        ++y;
      }
      else {
        lockPiece(board, cells, x, y);
        auto [newBoard, cleared] = clearRows(board);
        board = newBoard;
        lines += cleared;
        break;
      }
    }
  }
  return 0;
}

