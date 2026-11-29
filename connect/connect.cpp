#include "connect.h"

#include <set>
#include <utility>

namespace connect {

static const std::vector<std::pair<int, int>> moves{{-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}};
static const char players[2]{'O', 'X'};

static bool isWinner(const std::vector<std::string>& cells, char player, const std::pair<int, int>& pt,
                     std::set<std::pair<int, int>>& path) {
    const int nr = cells.size(), nc = cells[0].size(), r = pt.first, c = pt.second;
    if (r < 0 || r >= nr || c < 0 || c >= nc || cells[r][c] != player || !path.insert(pt).second) {
        return false;
    }

    if ((player == 'O' && pt.first == nr - 1) || (player == 'X' && pt.second == nc - 1)) {
        return true;
    }

    for (const auto& delta : moves) {
        if (isWinner(cells, player, {pt.first + delta.first, pt.second + delta.second}, path)) {
            return true;
        }
    }

    path.erase(pt);
    return false;
}

std::string winner(const std::vector<std::string>& board) {
    const int nr = board.size();
    std::vector<std::string> cells;
    for (int r = 0; r < nr; r++) {
        cells.push_back("");
        for (char ch : board[r]) {
            if (ch != ' ') {
                cells[r] += ch;
            }
        }
    }

    const int nc = cells[0].size();
    for (auto player : players) {
        const int count = (player == 'O') ? nr : nc;
        for (int i = 0; i < count; i++) {
            std::set<std::pair<int, int>> path;
            const std::pair<int, int> pt = (player == 'O') ? std::make_pair(0, i) : std::make_pair(i, 0);
            if (isWinner(cells, player, pt, path)) {
                return std::string{player};
            }
        }
    }

    return "";
}
}  // namespace connect
