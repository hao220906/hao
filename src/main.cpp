#include "gomoku.h"
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN "cls"
#else
#define CLEAR_SCREEN "clear"
#endif

void clearScreen() {
    std::system(CLEAR_SCREEN);
}

void printTitle() {
    std::cout << R"(
  ╔══════════════════════════════════════════╗
  ║          五 子 棋  (Gomoku)              ║
  ║          C++ Console Edition              ║
  ╚══════════════════════════════════════════╝
)" << std::endl;
}

void printHelp() {
    std::cout << R"(
操作说明:
  · 输入格式: 行号+列号 (如: 7 7 表示第7行第7列)
  · 行号和列号范围: 0 ~ 14
  · 输入 'q' 退出游戏
  · 输入 'r' 重新开始
  · 输入 'h' 显示帮助
  · 你执黑棋(●)，AI执白棋(○)
  · 先形成五连者获胜!
)" << std::endl;
}

bool parseInput(const std::string& input, int& row, int& col) {
    std::istringstream iss(input);
    if (iss >> row >> col) {
        return true;
    }
    return false;
}

int main() {
    Gomoku game;

    clearScreen();
    printTitle();
    printHelp();

    std::cout << "按回车键开始游戏...";
    std::cin.get();

    bool gameOver = false;
    int winner = 0;

    while (true) {
        clearScreen();
        printTitle();

        // 打印棋盘
        game.printBoard();

        if (gameOver) {
            std::cout << "\n";
            if (winner == BLACK) {
                std::cout << "🎉 恭喜你获胜了！你真是五子棋高手！\n";
            } else if (winner == WHITE) {
                std::cout << "🤖 AI获胜了！再接再厉！\n";
            } else {
                std::cout << "🤝 平局！棋盘已满！\n";
            }
            std::cout << "\n输入 'r' 重新开始, 输入 'q' 退出: ";

            std::string cmd;
            std::getline(std::cin, cmd);
            if (cmd == "q" || cmd == "Q") {
                break;
            } else if (cmd == "r" || cmd == "R") {
                game.reset();
                gameOver = false;
                winner = 0;
                continue;
            }
            continue;
        }

        // 判断轮到谁
        int current = game.getCurrentPlayer();

        if (current == BLACK) {
            // 玩家回合
            std::cout << "\n轮到你了 (● 黑棋)，请输入行号和列号 (如: 7 7): ";
            std::string input;
            std::getline(std::cin, input);

            if (input == "q" || input == "Q") {
                std::cout << "再见！\n";
                break;
            } else if (input == "r" || input == "R") {
                game.reset();
                gameOver = false;
                winner = 0;
                continue;
            } else if (input == "h" || input == "H") {
                printHelp();
                std::cout << "\n按回车键继续...";
                std::cin.get();
                continue;
            }

            int row, col;
            if (!parseInput(input, row, col)) {
                std::cout << "⚠ 输入格式错误！请输入两个数字，如: 7 7\n";
                std::cout << "按回车键继续...";
                std::cin.get();
                continue;
            }

            if (!game.playerMove(row, col)) {
                std::cout << "⚠ 无效位置！该位置可能超出范围或已被占据。\n";
                std::cout << "按回车键继续...";
                std::cin.get();
                continue;
            }

            // 检查玩家是否获胜
            int result = game.checkWin();
            if (result == BLACK) {
                gameOver = true;
                winner = BLACK;
            } else if (game.isFull()) {
                gameOver = true;
                winner = 0;
            }
        } else {
            // AI回合
            std::cout << "\nAI 思考中";
            for (int i = 0; i < 3; ++i) {
                std::cout << ".";
                std::cout.flush();
            }
            std::cout << "\n";

            game.aiMove();

            // 再检查一次
            int result = game.checkWin();
            if (result == WHITE) {
                gameOver = true;
                winner = WHITE;
            } else if (game.isFull()) {
                gameOver = true;
                winner = 0;
            }
        }
    }

    std::cout << "\n感谢游玩！再见！\n";
    return 0;
}
