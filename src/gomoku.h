#ifndef GOMOKU_H
#define GOMOKU_H

#include <vector>
#include <string>

const int BOARD_SIZE = 15;
const int EMPTY = 0;
const int BLACK = 1;  // Player
const int WHITE = 2;  // AI

// 表示一个棋步
struct Move {
    int row;
    int col;
    int score;  // AI评分用
    Move() : row(-1), col(-1), score(0) {}
    Move(int r, int c) : row(r), col(c), score(0) {}
    Move(int r, int c, int s) : row(r), col(c), score(s) {}
};

class Gomoku {
public:
    Gomoku();
    ~Gomoku();

    // 重置棋盘
    void reset();

    // 玩家落子，返回是否成功
    bool playerMove(int row, int col);

    // AI落子，返回AI落子位置
    Move aiMove();

    // 检查是否有人获胜
    int checkWin() const;

    // 检查棋盘是否已满
    bool isFull() const;

    // 获取棋盘状态
    int getBoard(int row, int col) const;

    // 打印棋盘到控制台
    void printBoard() const;

    // 获取当前玩家
    int getCurrentPlayer() const;

private:
    std::vector<std::vector<int>> board;

    // AI评估函数
    int evaluate(int player) const;

    // 评估某个方向的连子情况
    int evaluateDirection(int row, int col, int dr, int dc, int player) const;

    // 检查某个位置在某个方向的连子数
    int countConsecutive(int row, int col, int dr, int dc, int player) const;

    // 获取所有可落子位置
    std::vector<Move> getAvailableMoves() const;

    // 判断某个位置是否在棋盘内
    bool inBounds(int row, int col) const;

    // Minimax + Alpha-Beta剪枝
    int minimax(int depth, int alpha, int beta, bool isMaximizing);
    Move findBestMove(int depth);
};

#endif // GOMOKU_H
