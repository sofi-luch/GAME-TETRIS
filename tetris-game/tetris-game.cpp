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

bool fits(const vector<string>& board, const Cells& cells, int xFalingFigure, int yFalingFigure) {
  //Is it possible to place the pieces on the board at position (x, y)?
  for (const auto& [xCellShifts, yCellShifts] : cells) {
    int new_xFalingFigure = xFalingFigure + xCellShifts, new_yFalingFigure = yFalingFigure + yCellShifts;
    if (new_xFalingFigure < 0 || new_xFalingFigure >= WIDTH_SCREEN || new_yFalingFigure >= HEIGHT_SCREEN) return false;
    if (new_yFalingFigure >= 0 && board[new_yFalingFigure][new_xFalingFigure] != ' ') return false;
  }
  return true;
}

void lockPiece(vector<string>& board, const Cells& cells, int xFalingFigure, int yFalingFigure) {
  //Secure the piece on the field.
  for (const auto& [xCellShifts, yCellShifts] : cells) board[yFalingFigure + yCellShifts][xFalingFigure + xCellShifts] = '#';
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

vector<string> draw(const vector<string>& board, const Cells& cells, int xFalingFigure, int yFalingFigure) {
  //A copy of the field with a falling piece placed over the fixed cells.
  vector<string> canvas = board;
  for (const auto& [xCellShifts, yCellShifts] : cells) canvas[yFalingFigure + yCellShifts][xFalingFigure + xCellShifts] = '*';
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
    for (const auto& [xCellShifts, yCellShifts] : cells) rows = max(rows, yCellShifts + 1);
    vector<string> mini(rows, string(4, ' '));
    for (const auto& [xCellShifts, yCellShifts] : cells) mini[yCellShifts][xCellShifts] = '*';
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
    int xCurrentFigure = WIDTH_SCREEN / 2 - 2;
    int yCurrentFigure = 0;
    if (!fits(board, cells, xCurrentFigure, yCurrentFigure)) {
      show(board, lines);
      cout << "The game is over!\n";
      break;
    }

    while (true) {
      show(draw(board, cells, xCurrentFigure, yCurrentFigure), lines);
      cout << "Command (left/right/rotate/skip): ";
      string raw;
      if (!getline(cin, raw)) return 0;
      string cmd = trimLower(raw);

      int newXCurrentFigure = xCurrentFigure, newRot = rotation;
      if (cmd == "left" || cmd == "a") {
        newXCurrentFigure -= 1;
      }
      else if (cmd == "right" || cmd == "d") {
        newXCurrentFigure += 1;
      }
      else if (cmd == "rotate" || cmd == "r") {
        newRot = (rotation + 1) % static_cast<int>(SHAPES[name].size());
      }
      else if (cmd == "skip" || cmd == "e") {
        return 0;
      }

      Cells newCells = SHAPES[name][newRot];
      if (fits(board, newCells, newXCurrentFigure, yCurrentFigure)) {
        xCurrentFigure = newXCurrentFigure;
        rotation = newRot;
        cells = newCells;
      }

      //Instant reset: the same check as for a regular step down.
      if (cmd == "drop")
          while (fits(board, cells, xCurrentFigure, yCurrentFigure + 1)) ++y;

      if (fits(board, cells, xCurrentFigure, yCurrentFigure + 1)) {
        ++yCurrentFigure;
      }

      else {
        lockPiece(board, cells, xCurrentFigure, yCurrentFigure);
        auto [newBoard, cleared] = clearRows(board);
        board = newBoard;
        lines += cleared;
        break;
      }
    }
  }
  return 0;
}

