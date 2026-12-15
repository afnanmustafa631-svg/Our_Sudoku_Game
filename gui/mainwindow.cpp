#include "mainwindow.h"

#include <QColor>
#include <QComboBox>
#include <QFont>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSizePolicy>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include "ComputerPlayer.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include "RandomStrategy.h"

namespace {
const char *kXColour = "#0b6fa4";
const char *kOColour = "#29a3d4";
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Tic Tac Toe");
    setMinimumSize(520, 700);

    applyTheme();

    pages = new QStackedWidget(this);
    menuPage = buildMenuPage();
    gamePage = buildGamePage();
    pages->addWidget(menuPage);
    pages->addWidget(gamePage);
    setCentralWidget(pages);

    pages->setCurrentWidget(menuPage);
}

MainWindow::~MainWindow() = default;

void MainWindow::applyTheme()
{
    setStyleSheet(R"(
        QMainWindow {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                                        stop:0 #eaf7ff, stop:0.5 #d8eefc, stop:1 #c4e4f7);
        }
        QWidget { font-family: "Segoe UI", "Noto Sans", sans-serif; }
        QWidget#card {
            background: #ffffff;
            border: 1px solid #c9e4f5;
            border-radius: 22px;
        }
        QLabel#title {
            font-size: 30px;
            font-weight: 800;
            color: #0b4f74;
        }
        QLabel#subtitle {
            font-size: 12px;
            color: #6f9ab3;
        }
        QLabel#cardTitle {
            font-size: 15px;
            font-weight: 800;
            color: #0b4f74;
        }
        QPushButton#linkButton {
            background: transparent;
            color: #2b7fa6;
            border: 1px solid #bfe0f5;
            border-radius: 9px;
            padding: 6px 14px;
            font-size: 12px;
            font-weight: 600;
        }
        QPushButton#linkButton:hover { background: #f0f9ff; }
        QPushButton#linkButton:pressed { background: #dff1fd; }
        QLabel#fieldLabel {
            font-size: 12px;
            color: #3f6a83;
        }
        QComboBox, QLineEdit {
            background: #ffffff;
            border: 1px solid #bfe0f5;
            border-bottom: 2px solid #a9d6f2;
            border-radius: 9px;
            padding: 7px 10px;
            min-height: 22px;
            font-size: 12px;
            color: #26485c;
        }
        QComboBox:hover, QLineEdit:hover { border-color: #7cc4ec; }
        QComboBox::drop-down { border: none; width: 22px; }
        QPushButton#cell {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #ffffff, stop:1 #eaf6fe);
            border: 1px solid #c9e4f5;
            border-bottom: 4px solid #a9d6f2;
            border-radius: 16px;
            font-size: 34px;
            font-weight: 800;
            color: #26485c;
            min-width: 92px;
            min-height: 92px;
        }
        QPushButton#cell:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #ffffff, stop:1 #dbf1fe);
            border-color: #8ecdf0;
        }
        QPushButton#cell:pressed {
            background: #d3ecfb;
            border-bottom: 1px solid #a9d6f2;
            padding-top: 4px;
        }
        QPushButton#cell:disabled {
            background: #fbfdff;
            color: #b9d6e6;
            border-color: #e6f3fb;
            border-bottom: 1px solid #e6f3fb;
        }
        QPushButton#primaryButton {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #4fc3f7, stop:1 #0b8fd0);
            color: #ffffff;
            border: none;
            border-bottom: 4px solid #086a9c;
            border-radius: 12px;
            padding: 13px 18px;
            font-size: 13px;
            font-weight: 700;
        }
        QPushButton#primaryButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #6fd0fb, stop:1 #0a80bb);
        }
        QPushButton#primaryButton:pressed {
            background: #0a7cb5;
            border-bottom: 1px solid #086a9c;
            padding-top: 16px;
        }
        QPushButton#secondaryButton {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #29a3d4, stop:1 #14608f);
            color: #ffffff;
            border: none;
            border-bottom: 4px solid #0f4d73;
            border-radius: 12px;
            padding: 13px 18px;
            font-size: 13px;
            font-weight: 700;
        }
        QPushButton#secondaryButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #3db4e2, stop:1 #125781);
        }
        QPushButton#secondaryButton:pressed {
            background: #125781;
            border-bottom: 1px solid #0f4d73;
            padding-top: 16px;
        }
        QPushButton#ghostButton {
            background: #ffffff;
            color: #2b7fa6;
            border: 1px solid #bfe0f5;
            border-bottom: 4px solid #a9d6f2;
            border-radius: 12px;
            padding: 13px 18px;
            font-size: 13px;
            font-weight: 600;
        }
        QPushButton#ghostButton:hover { background: #f0f9ff; }
        QPushButton#ghostButton:pressed {
            background: #e2f4fd;
            border-bottom: 1px solid #a9d6f2;
            padding-top: 16px;
        }
        QLabel#result {
            font-size: 15px;
            font-weight: 700;
            color: #e2542f;
        }
        QLabel#winnerBanner {
            font-size: 46px;
            padding-bottom: 2px;
        }
        QLabel#status {
            font-size: 16px;
            font-weight: 700;
            color: #0b4f74;
        }
        QLabel#score {
            font-size: 13px;
            font-weight: 600;
            color: #4c7d97;
        }
    )");
}

QWidget *MainWindow::buildMenuPage()
{
    auto *page = new QWidget;
    auto *outer = new QVBoxLayout(page);
    outer->setContentsMargins(24, 24, 24, 24);

    auto *card = new QWidget(page);
    card->setObjectName("card");
    auto *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(30);
    shadow->setColor(QColor(20, 110, 165, 45));
    shadow->setOffset(0, 8);
    card->setGraphicsEffect(shadow);

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(26, 30, 26, 26);
    layout->setSpacing(6);

    auto *title = new QLabel("TIC TAC TOE", card);
    title->setObjectName("title");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    auto *subtitle = new QLabel("pick your settings, then start", card);
    subtitle->setObjectName("subtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    layout->addWidget(subtitle);

    layout->addSpacing(18);

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(4);

    auto addField = [card, grid](const QString &text, QWidget *field, int row, int column) {
        auto *label = new QLabel(text, card);
        label->setObjectName("fieldLabel");
        grid->addWidget(label, row, column);
        grid->addWidget(field, row + 1, column);
    };

    modeBox = new QComboBox(card);
    modeBox->addItems({"Player vs Player", "Player vs Computer"});
    difficultyBox = new QComboBox(card);
    difficultyBox->addItems({"Easy", "Medium", "Hard"});
    difficultyBox->setCurrentIndex(1);
    symbolBox = new QComboBox(card);
    symbolBox->addItems({"Play as X", "Play as O"});
    starterBox = new QComboBox(card);
    starterBox->addItems({"X starts", "O starts"});
    player1NameEdit = new QLineEdit("Player 1", card);
    player2NameEdit = new QLineEdit("Player 2", card);

    addField("Mode", modeBox, 0, 0);
    addField("Difficulty", difficultyBox, 0, 1);
    addField("Your symbol", symbolBox, 2, 0);
    addField("First turn", starterBox, 2, 1);
    addField("Player 1 name", player1NameEdit, 4, 0);
    addField("Player 2 name", player2NameEdit, 4, 1);

    layout->addLayout(grid);
    layout->addStretch();

    auto *startButton = new QPushButton("Start Game", card);
    startButton->setObjectName("primaryButton");
    startButton->setCursor(Qt::PointingHandCursor);
    startButton->setMinimumHeight(46);
    layout->addWidget(startButton);

    outer->addWidget(card);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startGame);

    return page;
}

QWidget *MainWindow::buildGamePage()
{
    auto *page = new QWidget;
    auto *outer = new QVBoxLayout(page);
    outer->setContentsMargins(24, 24, 24, 24);

    auto *card = new QWidget(page);
    card->setObjectName("card");
    auto *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(30);
    shadow->setColor(QColor(20, 110, 165, 45));
    shadow->setOffset(0, 8);
    card->setGraphicsEffect(shadow);

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(24, 20, 24, 24);
    layout->setSpacing(10);

    auto *header = new QHBoxLayout;
    auto *cardTitle = new QLabel("TIC TAC TOE", card);
    cardTitle->setObjectName("cardTitle");
    auto *menuButton = new QPushButton("Menu", card);
    menuButton->setObjectName("linkButton");
    menuButton->setCursor(Qt::PointingHandCursor);
    menuButton->setFixedWidth(84);
    header->addWidget(cardTitle);
    header->addStretch();
    header->addWidget(menuButton);
    layout->addLayout(header);

    winnerBanner = new QLabel(card);
    winnerBanner->setObjectName("winnerBanner");
    winnerBanner->setAlignment(Qt::AlignCenter);
    winnerBanner->setText(QString::fromUtf8("\xF0\x9F\x90\xA6\xE2\x80\x8D\xF0\x9F\x94\xA5"));
    winnerBanner->setToolTip("Phoenix");
    winnerBanner->hide();
    layout->addWidget(winnerBanner);

    statusLabel = new QLabel("Your turn (X)", card);
    statusLabel->setObjectName("status");
    statusLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(statusLabel);

    resultLabel = new QLabel(card);
    resultLabel->setObjectName("result");
    resultLabel->setAlignment(Qt::AlignCenter);
    resultLabel->hide();
    layout->addWidget(resultLabel);

    auto *grid = new QGridLayout;
    grid->setSpacing(8);
    for (int i = 0; i < 9; ++i)
    {
        auto *button = new QPushButton(QString::number(i + 1), card);
        button->setObjectName("cell");
        button->setCursor(Qt::PointingHandCursor);
        button->setFocusPolicy(Qt::NoFocus);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        cellButtons[i] = button;
        grid->addWidget(button, i / 3, i % 3);
        connect(button, &QPushButton::clicked, this, [this, i]() { handleCellClick(i); });
    }
    layout->addLayout(grid, 1);

    scoreLabel = new QLabel(card);
    scoreLabel->setObjectName("score");
    scoreLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(scoreLabel);

    starterBar = new QWidget(card);
    auto *starterLayout = new QHBoxLayout(starterBar);
    starterLayout->setContentsMargins(0, 0, 0, 0);
    starterLayout->setSpacing(8);
    auto *starterLabel = new QLabel("Who starts this round?", starterBar);
    starterLabel->setObjectName("fieldLabel");
    starterP1Button = new QPushButton(starterBar);
    starterP1Button->setObjectName("linkButton");
    starterP1Button->setCursor(Qt::PointingHandCursor);
    starterP2Button = new QPushButton(starterBar);
    starterP2Button->setObjectName("linkButton");
    starterP2Button->setCursor(Qt::PointingHandCursor);
    starterLayout->addWidget(starterLabel);
    starterLayout->addStretch();
    starterLayout->addWidget(starterP1Button);
    starterLayout->addWidget(starterP2Button);
    starterBar->hide();
    layout->addWidget(starterBar);

    connect(starterP1Button, &QPushButton::clicked, this, [this]() { chooseStarter(1); });
    connect(starterP2Button, &QPushButton::clicked, this, [this]() { chooseStarter(2); });

    newRoundButton = new QPushButton("New Round", card);
    newRoundButton->setObjectName("primaryButton");
    newRoundButton->setCursor(Qt::PointingHandCursor);
    newRoundButton->setMinimumHeight(46);
    layout->addWidget(newRoundButton);

    resetScoreButton = new QPushButton("Reset Scores", card);
    resetScoreButton->setObjectName("secondaryButton");
    resetScoreButton->setCursor(Qt::PointingHandCursor);
    resetScoreButton->setMinimumHeight(46);
    layout->addWidget(resetScoreButton);

    outer->addWidget(card);

    connect(newRoundButton, &QPushButton::clicked, this, &MainWindow::newRound);
    connect(resetScoreButton, &QPushButton::clicked, this, &MainWindow::resetScore);
    connect(menuButton, &QPushButton::clicked, this, &MainWindow::backToMenu);

    return page;
}

void MainWindow::startGame()
{
    againstComputer = (modeBox->currentIndex() == 1);
    symbolP1 = (symbolBox->currentIndex() == 0) ? 'X' : 'O';
    symbolP2 = (symbolP1 == 'X') ? 'O' : 'X';
    starterPlayer = (starterBox->currentIndex() == 0) ? 1 : 2;
    difficulty = difficultyBox->currentIndex();

    if (player1NameEdit->text().trimmed().isEmpty())
    {
        player1NameEdit->setText("Player 1");
    }
    if (player2NameEdit->text().trimmed().isEmpty())
    {
        player2NameEdit->setText("Player 2");
    }

    scoreboard.resetScores();
    updateScore();
    startRound();

    pages->setCurrentWidget(gamePage);

    if (againstComputer && currentPlayer == 2)
    {
        QTimer::singleShot(350, this, &MainWindow::computerMove);
    }
}

void MainWindow::startRound()
{
    board.reset();
    roundOver = false;
    awaitingStarter = false;
    if (starterBar != nullptr)
    {
        starterBar->hide();
    }
    if (winnerBanner != nullptr)
    {
        winnerBanner->hide();
    }
    if (resultLabel != nullptr)
    {
        resultLabel->hide();
    }
    currentPlayer = starterPlayer;
    refreshBoard();
    updateStatus();
    applyTurnState();
}

void MainWindow::newRound()
{
    startRound();

    awaitingStarter = true;
    starterP1Button->setText(playerName(1));
    starterP2Button->setText(playerName(2));
    starterBar->show();
    statusLabel->setText("Who starts this round?");
    applyTurnState();
}

void MainWindow::chooseStarter(int player)
{
    awaitingStarter = false;
    starterBar->hide();
    currentPlayer = player;
    updateStatus();
    applyTurnState();

    if (againstComputer && currentPlayer == 2)
    {
        QTimer::singleShot(350, this, &MainWindow::computerMove);
    }
}

void MainWindow::resetScore()
{
    scoreboard.resetScores();
    updateScore();
}

void MainWindow::backToMenu()
{
    pages->setCurrentWidget(menuPage);
}

char MainWindow::currentSymbol() const
{
    return (currentPlayer == 1) ? symbolP1 : symbolP2;
}

QString MainWindow::playerName(int player) const
{
    if (player == 2 && againstComputer)
    {
        return "Computer";
    }
    const QString name = (player == 1) ? player1NameEdit->text().trimmed()
                                       : player2NameEdit->text().trimmed();
    return name.isEmpty() ? QString("Player %1").arg(player) : name;
}

std::unique_ptr<Strategy> MainWindow::makeStrategy() const
{
    if (difficulty == 0)
    {
        return std::make_unique<RandomStrategy>();
    }
    if (difficulty == 1)
    {
        return std::make_unique<MediumStrategy>();
    }
    return std::make_unique<MinimaxStrategy>();
}

void MainWindow::handleCellClick(int index)
{
    if (roundOver || awaitingStarter || (againstComputer && currentPlayer == 2))
    {
        return;
    }

    if (!board.makeMove(index + 1, currentSymbol()))
    {
        return;
    }

    refreshBoard();

    const char winner = board.checkWinner();
    if (winner != ' ')
    {
        endRound(winner);
        return;
    }
    if (board.isDraw())
    {
        endRound(' ');
        return;
    }

    currentPlayer = (currentPlayer == 1) ? 2 : 1;
    updateStatus();
    applyTurnState();

    if (againstComputer && currentPlayer == 2)
    {
        QTimer::singleShot(350, this, &MainWindow::computerMove);
    }
}

void MainWindow::computerMove()
{
    if (roundOver || awaitingStarter || currentPlayer != 2)
    {
        return;
    }

    ComputerPlayer computer("Computer", symbolP2, makeStrategy());
    const int move = computer.getMove(board);

    if (move < 1 || !board.makeMove(move, symbolP2))
    {
        return;
    }

    refreshBoard();

    const char winner = board.checkWinner();
    if (winner != ' ')
    {
        endRound(winner);
        return;
    }
    if (board.isDraw())
    {
        endRound(' ');
        return;
    }

    currentPlayer = 1;
    updateStatus();
    applyTurnState();
}

void MainWindow::endRound(char winner)
{
    roundOver = true;

    QString message;
    if (winner == ' ')
    {
        scoreboard.addDraw();
        statusLabel->setText("It's a draw!");
        message = "It's a draw!";
    }
    else if (winner == symbolP1)
    {
        scoreboard.addWin(1);
        winnerBanner->show();
        statusLabel->setText(playerName(1) + " wins!");
        message = playerName(1) + " wins! Congratulations!";
    }
    else
    {
        scoreboard.addWin(2);
        winnerBanner->show();
        statusLabel->setText(playerName(2) + " wins!");
        message = playerName(2) + " wins! Congratulations!";
    }

    updateScore();
    applyTurnState();

    resultLabel->setText(message);
    resultLabel->show();
}

void MainWindow::refreshBoard()
{
    for (int i = 0; i < 9; ++i)
    {
        const char value = board.getCell(i + 1);
        QPushButton *button = cellButtons[i];

        if (value == ' ')
        {
            button->setText(QString::number(i + 1));
            button->setStyleSheet(QString());
        }
        else
        {
            button->setText(QString(QLatin1Char(value)));
            const QString colour = (value == 'X') ? kXColour : kOColour;
            button->setStyleSheet(QString("QPushButton { color: %1; }").arg(colour));
        }
    }
}

void MainWindow::updateStatus()
{
    if (roundOver)
    {
        return;
    }

    const QString symbol = QString(QLatin1Char(currentSymbol()));

    if (againstComputer)
    {
        statusLabel->setText(currentPlayer == 1 ? QString("Your turn (%1)").arg(symbol)
                                                : QString("Computer is thinking..."));
    }
    else
    {
        statusLabel->setText(QString("%1's turn (%2)").arg(playerName(currentPlayer), symbol));
    }
}

void MainWindow::updateScore()
{
    scoreLabel->setText(QString("%1: %2     %3: %4     Draws: %5")
                            .arg(QString(QLatin1Char(symbolP1)))
                            .arg(scoreboard.getPlayer1Wins())
                            .arg(QString(QLatin1Char(symbolP2)))
                            .arg(scoreboard.getPlayer2Wins())
                            .arg(scoreboard.getDraws()));
}

void MainWindow::applyTurnState()
{
    const bool locked = roundOver || awaitingStarter || (againstComputer && currentPlayer == 2);
    for (int i = 0; i < 9; ++i)
    {
        cellButtons[i]->setEnabled(!locked && board.isValidMove(i + 1));
    }
}
