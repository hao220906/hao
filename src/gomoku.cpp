#include "gomoku.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <ctime>

// 四个方向: 水平、垂直、对角线、反对角线
const int DIRS[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

// 评分权重
const int FIVE    = 1000000;  // 五连
const int FOUR    = 100000;   // 活四
const int BLOCKED_FOUR = 10000; // 冲四
const int THREE   = 5000;    // 活三
const int BLOCKED_THREE = 500;  // 眠三
const int TWO     = 200;     // 活二
const int BLOCKED_TWO = 50;   // 眠二
const int ONE     = 10;      // 活一

Gomoku::Gomoku() {
    srand(static_cast<unsigned>(time(nullptr)));
    board = std::vector<std::vector<int>>(BOARD_SIZE, std::vector<int>(BOARD_SIZE, EMPTY));
}

Gomoku::~Gomoku() {}

void Gomoku::reset() {
    for (auto& row : board) {
        std::fill(row.begin(), row.end(), EMPTY);
    }
}

bool Gomoku::playerMove(int row, int col) {
    if (!inBounds(row, col) || board[row][col] != EMPTY) {
        return false;
    }
    board[row][col] = BLACK;
    return true;
}

Move Gomoku::aiMove() {
    // 如果棋盘为空，下中心
    bool isEmpty = true;
    for (int i = 0; i < BOARD_SIZE && isEmpty; ++i)
        for (int j = 0; j < BOARD_SIZE && isEmpty; ++j)
            if (board[i][j] != EMPTY) isEmpty = false;

    if (isEmpty) {
        int center = BOARD_SIZE / 2;
        board[center][center] = WHITE;
        return Move(center, center);
    }

    // 使用Minimax + Alpha-Beta 搜索深度为2
    Move best = findBestMove(2);
    board[best.row][best.col] = WHITE;
    return best;
}

Move Gomoku::findBestMove(int depth) {
    std::vector<Move> candidates = getAvailableMoves();
    if (candidates.empty()) return Move(-1, -1);

    Move bestMove = candidates[0];
    int bestScore = INT_MIN;

    for (auto& move : candidates) {
        board[move.row][move.col] = WHITE;
        int score = minimax(depth - 1, INT_MIN + 1, INT_MAX - 1, false);
        board[move.row][move.col] = EMPTY;

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

int Gomoku::minimax(int depth, int alpha, int beta, bool isMaximizing) {
    int winner = checkWin();
    if (winner == WHITE) return FIVE * 2;
    if (winner == BLACK) return -(FIVE * 2);
    if (isFull()) return 0;
    if (depth == 0) return evaluate(WHITE) - evaluate(BLACK);

    std::vector<Move> candidates = getAvailableMoves();
    if (candidates.empty()) return 0;

    if (isMaximizing) {
        int maxEval = INT_MIN;
        for (auto& move : candidates) {
            board[move.row][move.col] = WHITE;
            int eval = minimax(depth - 1, alpha, beta, false);
            board[move.row][move.col] = EMPTY;
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = INT_MAX;
        for (auto& move : candidates) {
            board[move.row][move.col] = BLACK;
            int eval = minimax(depth - 1, alpha, beta, true);
            board[move.row][move.col] = EMPTY;
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

int Gomoku::evaluate(int player) const {
    int score = 0;
    int opponent = (player == BLACK) ? WHITE : BLACK;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == player) {
                for (int d = 0; d < 4; ++d) {
                    score += evaluateDirection(i, j, DIRS[d][0], DIRS[d][1], player);
                }
            } else if (board[i][j] == opponent) {
                for (int d = 0; d < 4; ++d) {
                    score -= evaluateDirection(i, j, DIRS[d][0], DIRS[d][1], opponent) / 2;
                }
            }
        }
    }

    return score;
}

int Gomoku::evaluateDirection(int row, int col, int dr, int dc, int player) const {
    // 只在起始位置评估（前一格为空或越界时）
    int pr = row - dr, pc = col - dc;
    if (inBounds(pr, pc) && board[pr][pc] == player) return 0;

    int count = countConsecutive(row, col, dr, dc, player);
    if (count == 0) return 0;

    // 检查两端
    int endR = row + count * dr;
    int endC = col + count * dc;
    bool openStart = !inBounds(pr, pc) || board[pr][pc] == EMPTY;
    bool openEnd = !inBounds(endR, endC) || board[endR][endC] == EMPTY;

    int openCount = (openStart ? 1 : 0) + (openEnd ? 1 : 0);

    switch (count) {
        case 5: return FIVE;
        case 4:
            if (openCount == 2) return FOUR;
            if (openCount == 1) return BLOCKED_FOUR;
            return 0;
        case 3:
            if (openCount == 2) return THREE;
            if (openCount == 1) return BLOCKED_THREE;
            return 0;
        case 2:
            if (openCount == 2) return TWO;
            if (openCount == 1) return BLOCKED_TWO;
            return 0;
        case 1:
            if (openCount == 2) return ONE;
            return 0;
        default: return 0;
    }
}

int Gomoku::countConsecutive(int row, int col, int dr, int dc, int player) const {
    int count = 0;
    int r = row, c = col;
    while (inBounds(r, c) && board[r][c] == player) {
        ++count;
        r += dr;
        c += dc;
    }
    return count;
}

std::vector<Move> Gomoku::getAvailableMoves() const {
    std::vector<Move> moves;

    // 只生成已有棋子周围2格内的空位
    int searchRadius = 2;
    bool hasNeighbor[BOARD_SIZE][BOARD_SIZE] = {{false}};

    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] != EMPTY) {
                for (int di = -searchRadius; di <= searchRadius; ++di) {
                    for (int dj = -searchRadius; dj <= searchRadius; ++dj) {
                        int ni = i + di, nj = j + dj;
                        if (inBounds(ni, nj) && board[ni][nj] == EMPTY) {
                            hasNeighbor[ni][nj] = true;
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (hasNeighbor[i][j]) {
                moves.push_back(Move(i, j));
            }
        }
    }

    return moves;
}

int Gomoku::checkWin() const {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == EMPTY) continue;
            int player = board[i][j];

            // 检查四个方向
            for (int d = 0; d < 4; ++d) {
                int count = countConsecutive(i, j, DIRS[d][0], DIRS[d][1], player);
                if (count >= 5) return player;
            }
        }
    }
    return 0;
}

bool Gomoku::isFull() const {
    for (const auto& row : board) {
        for (int cell : row) {
            if (cell == EMPTY) return false;
        }
    }
    return true;
}

int Gomoku::getBoard(int row, int col) const {
    if (inBounds(row, col)) return board[row][col];
    return -1;
}

void Gomoku::printBoard() const {
    // 列号
    std::cout << "    ";
    for (int j = 0; j < BOARD_SIZE; ++j) {
        std::cout << std::setw(2) << (j % 10) << " ";
    }
    std::cout << "\n";

    // 顶部边框
    std::cout << "    ";
    for (int j = 0; j < BOARD_SIZE; ++j) {
        if (j == 0) std::cout << "┌──";
        else if (j == BOARD_SIZE - 1) std::cout << "┬──";
        else std::cout << "┬──";
    }
    std::cout << "┐\n";

    for (int i = 0; i < BOARD_SIZE; ++i) {
        // 行号
        std::cout << std::setw(2) << (i % 10) << "  ";

        // 棋盘内容
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (j == 0) std::cout << "│";
            if (board[i][j] == BLACK) {
                std::cout << "● ";
            } else if (board[i][j] == WHITE) {
                std::cout << "○ ";
            } else {
                std::cout << "· ";
            }
        }
        std::cout << "│ " << std::setw(2) << (i % 10) << "\n";

        // 行分隔线
        if (i < BOARD_SIZE - 1) {
            std::cout << "    ";
            for (int j = 0; j < BOARD_SIZE; ++j) {
                if (j == 0) std::cout << "├──";
                else if (j == BOARD_SIZE - 1) std::cout << "┼──";
                else std::cout << "┼──";
            }
            std::cout << "┤\n";
        }
    }

    // 底部边框
    std::cout << "    ";
    for (int j = 0; j < BOARD_SIZE; ++j) {
        if (j == 0) std::cout << "└──";
        else if (j == BOARD_SIZE - 1) std::cout << "┴──";
        else std::cout << "┴──";
    }
    std::cout << "┘\n";

    // 列号
    std::cout << "    ";
    for (int j = 0; j < BOARD_SIZE; ++j) {
        std::cout << std::setw(2) << (j % 10) << " ";
    }
    std::cout << "\n";

    std::cout << "  ● = 你(黑)    ○ = AI(白)\n";
}

bool Gomoku::inBounds(int row, int col) const {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

int Gomoku::getCurrentPlayer() const {
    int blackCount = 0, whiteCount = 0;
    for (const auto& row : board) {
        for (int cell : row) {
            if (cell == BLACK) ++blackCount;
            else if (cell == WHITE) ++whiteCount;
        }
    }
    return (blackCount <= whiteCount) ? BLACK : WHITE;
}
