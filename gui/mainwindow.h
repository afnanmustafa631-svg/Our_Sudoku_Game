#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <array>
#include <memory>

#include "Board.h"
#include "Scoreboard.h"

class QPushButton;
class QLabel;
class QComboBox;
class QLineEdit;
class QWidget;
class Strategy;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void startGame();
    void handleCellClick(int index);
    void newRound();
    void resetScore();
    void backToMenu();
    void computerMove();

private:
    QWidget *buildMenuPage();
    QWidget *buildGamePage();
    void applyTheme();

    void refreshBoard();
    void updateStatus();
    void updateScore();
    void applyTurnState();
    void endRound(char winner);
    void startRound();
    void chooseStarter(int player);
    char currentSymbol() const;
    QString playerName(int player) const;
    std::unique_ptr<Strategy> makeStrategy() const;

    QStackedWidget *pages = nullptr;
    QWidget *menuPage = nullptr;
    QWidget *gamePage = nullptr;

    QComboBox *modeBox = nullptr;
    QComboBox *symbolBox = nullptr;
    QComboBox *starterBox = nullptr;
    QComboBox *difficultyBox = nullptr;
    QLineEdit *player1NameEdit = nullptr;
    QLineEdit *player2NameEdit = nullptr;

    std::array<QPushButton *, 9> cellButtons{};
    QLabel *winnerBanner = nullptr;
    QLabel *resultLabel = nullptr;
    QLabel *statusLabel = nullptr;
    QLabel *scoreLabel = nullptr;
    QWidget *starterBar = nullptr;
    QPushButton *starterP1Button = nullptr;
    QPushButton *starterP2Button = nullptr;
    QPushButton *newRoundButton = nullptr;
    QPushButton *resetScoreButton = nullptr;

    Board board;
    Scoreboard scoreboard;

    char symbolP1 = 'X';
    char symbolP2 = 'O';
    bool againstComputer = false;
    int currentPlayer = 1;
    int starterPlayer = 1;
    int difficulty = 1;
    bool roundOver = false;
    bool awaitingStarter = false;
};

#endif // MAINWINDOW_H
