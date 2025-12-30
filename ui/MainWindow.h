#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <vector>

#include "GameController.h"
#include "UnitFactory.h"
#include "IGameEventListener.h"

class QLabel;
class QPushButton;
class QPlainTextEdit;
class QGridLayout;
class QButtonGroup;
class QRadioButton;

class MainWindow : public QMainWindow, public IGameEventListener
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onMoveUp();
    void onMoveDown();
    void onMoveLeft();
    void onMoveRight();

    void onExtinguish(); // This will become "Special Action"
    void onUndo();
    void onEndTurn();
    void onRestart();

private:
    void buildUi();
    QWidget* buildStartScreen();
    void connectSignals();

    void resetGame();

    void render();
    void updateEndTurnButtonText();
    void updateSpecialActionTooltip();
    QString cellTextFor(int x, int y) const;
    QString styleFor(int x, int y) const;
    void setCell(int r, int c, const QString& text, const QString& style);

    void logLine(const QString& msg);
    void disableInputs(bool disable);

    void keyPressEvent(QKeyEvent* e) override;
    void onGameEvent(const GameEvent& event) override;

    QString legendHtml() const;

private:
    GameController* controller = nullptr;
    bool gameEnded = false;
    UnitType selectedUnit = UnitType::Firefighter;

    QStackedWidget* stack = nullptr;
    QWidget* startScreen = nullptr;
    QWidget* gameScreen = nullptr;
    QWidget* central = nullptr;

    QGridLayout* board = nullptr;
    std::vector<std::vector<QLabel*>> cells;

    QLabel* lblTurn = nullptr;
    QLabel* lblAP = nullptr;
    QLabel* lblScore = nullptr;
    QLabel* lblStatus = nullptr;
    QLabel* legend = nullptr;

    QPushButton* btnUp = nullptr;
    QPushButton* btnDown = nullptr;
    QPushButton* btnLeft = nullptr;
    QPushButton* btnRight = nullptr;
    QPushButton* btnExt = nullptr;
    QPushButton* btnUndo = nullptr;
    QPushButton* btnEnd = nullptr;
    QPushButton* btnRestart = nullptr;

    QPlainTextEdit* logBox = nullptr;
};

#endif
