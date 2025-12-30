#include "MainWindow.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QButtonGroup>
#include <QRadioButton>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QGridLayout>

#include "UnitFactory.h"
#include "FireIncident.h"
#include "Tile.h"
#include "AggressiveFireSpreadStrategy.h"

// styling for UI
static QString cellCss(const QString& bg, const QString& fg = "#111") {
    return QString(
        "background:%1;"
        "color:%2;"
        "border-radius:10px;"
        "border:1px solid rgba(0,0,0,0.25);"
        "font: 800 18px 'Menlo','Consolas','Courier New',monospace;"
        "min-width:54px; min-height:54px;"
        "qproperty-alignment: AlignCenter;"
    ).arg(bg, fg);
}

static QString panelLabelCss() {
    return "font: 800 15px 'Inter','Helvetica','Arial'; color:#111; padding:2px 0;";
}

static QString statCss() {
    return "font: 900 14px 'Inter','Helvetica','Arial'; color:#2d89ef; padding:6px 0;";
}

static QString btnCssPrimary() {
    return
        "QPushButton{background:#2d89ef;color:white;border-radius:10px;padding:10px 12px;font:800 13px 'Inter';}"
        "QPushButton:hover{background:#1f6fc5;}"
        "QPushButton:pressed{background:#16518f;}"
        "QPushButton:disabled{background:#7a7a7a;}";
}

static QString btnCssSecondary() {
    return
        "QPushButton{background:#2b2b2b;color:white;border-radius:10px;padding:10px 12px;font:800 12px 'Inter';}"
        "QPushButton:hover{background:#3a3a3a;}"
        "QPushButton:pressed{background:#202020;}"
        "QPushButton:disabled{background:#7a7a7a;}";
}

static QString btnCssMove() {
    return
        "QPushButton{background:#151515;color:white;border-radius:12px;padding:12px 0;font:900 18px 'Inter'; min-width:64px;}"
        "QPushButton:hover{background:#2a2a2a;}"
        "QPushButton:pressed{background:#0f0f0f;}"
        "QPushButton:disabled{background:#7a7a7a;}";
}

QString MainWindow::legendHtml() const {
    QString base =
        "<b>Legend</b><br/>"
        "<span style='background:#e9ecef;border:1px solid #bbb;border-radius:6px;padding:2px 6px;'>.</span> Road&nbsp;&nbsp;"
        "<span style='background:#b7f7b7;border:1px solid #bbb;border-radius:6px;padding:2px 6px;'>P</span> Park&nbsp;&nbsp;"
        "<span style='background:#d2a679;border:1px solid #bbb;border-radius:6px;padding:2px 6px;'>B</span> Building&nbsp;&nbsp;"
        "<span style='background:#c3c7cf;border:1px solid #bbb;border-radius:6px;padding:2px 6px;'>R</span> Rubble&nbsp;&nbsp;"
        "<span style='background:#8ac6ff;border:1px solid #bbb;border-radius:6px;padding:2px 6px;'>~</span> Water<br/>";

    if (selectedUnit == UnitType::Firefighter) {
        return base +
            "<span style='background:#ff7a00;border:1px solid #bbb;border-radius:6px;padding:2px 6px;color:white;'>S</span> Smolder&nbsp;&nbsp;"
            "<span style='background:#d60000;border:1px solid #bbb;border-radius:6px;padding:2px 6px;color:white;'>F</span> Burning&nbsp;&nbsp;"
            "<span style='background:#111;border:1px solid #bbb;border-radius:6px;padding:2px 6px;color:white;'>FF</span> Firefighter";
    }

    if (selectedUnit == UnitType::Medic) {
        return base +
            "<span style='background:#ffb703;border:1px solid #bbb;border-radius:6px;padding:2px 6px;'>+</span> Injured Civilian&nbsp;&nbsp;"
            "<span style='background:#111;border:1px solid #bbb;border-radius:6px;padding:2px 6px;color:white;'>MD</span> Medic";
    }

    if (selectedUnit == UnitType::Electrician) {
        return base +
            "<span style='background:#7209b7;border:1px solid #bbb;border-radius:6px;padding:2px 6px;color:white;'>⚡</span> Power Outage&nbsp;&nbsp;"
            "<span style='background:#111;border:1px solid #bbb;border-radius:6px;padding:2px 6px;color:white;'>EL</span> Electrician";
    }

    return base;
}

void MainWindow::updateEndTurnButtonText() {
    if (!btnEnd) return;

    switch (selectedUnit) {
        case UnitType::Firefighter:
            btnEnd->setText("🔥 Advance Fire");
            break;

        case UnitType::Medic:
            btnEnd->setText("🏥 Check Civilians");
            break;

        case UnitType::Electrician:
            btnEnd->setText("⚡ Check Grid");
            break;
    }
}

void MainWindow::updateSpecialActionTooltip() {
    if (!btnExt) return;

    switch (selectedUnit) {
        case UnitType::Firefighter:
            btnExt->setToolTip("Extinguish fire on current tile");
            break;

        case UnitType::Medic:
            btnExt->setToolTip("Heal injured civilians on current tile");
            break;

        case UnitType::Electrician:
            btnExt->setToolTip("Repair power outage on current tile");
            break;
    }
}


// constructor
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    stack = new QStackedWidget(this);

    // Build game screen first
    buildUi();
    gameScreen = central;  // gameScreen is the widget built in buildUi()

    // Build start screen
    startScreen = buildStartScreen();

    // Add both to stacked widget
    stack->addWidget(startScreen);
    stack->addWidget(gameScreen);

    setCentralWidget(stack);
    stack->setCurrentWidget(startScreen);

    setWindowTitle("City Shield");
    resize(980, 600);
}

// Start Screen
QWidget* MainWindow::buildStartScreen() {
    auto* w = new QWidget(this);
    auto* layout = new QVBoxLayout(w);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(18);

    auto* title = new QLabel("City Shield");
    title->setStyleSheet("font: 900 40px 'Inter';");
    title->setAlignment(Qt::AlignCenter);

    auto* subtitle = new QLabel("Disaster Response Simulation");
    subtitle->setStyleSheet("font: 14px 'Inter'; color:#555;");
    subtitle->setAlignment(Qt::AlignCenter);

    auto* group = new QButtonGroup(w);

    auto* rbFF = new QRadioButton("🔥 Firefighter");
    auto* rbMedic = new QRadioButton("🚑 Medic");
    auto* rbElec = new QRadioButton("⚡ Electrician");

    rbFF->setChecked(true);

    group->addButton(rbFF, static_cast<int>(UnitType::Firefighter));
    group->addButton(rbMedic, static_cast<int>(UnitType::Medic));
    group->addButton(rbElec, static_cast<int>(UnitType::Electrician));

    // Style radio buttons to match theme
    QString radioStyle = "font: 800 16px 'Inter'; padding: 10px;";
    rbFF->setStyleSheet(radioStyle);
    rbMedic->setStyleSheet(radioStyle);
    rbElec->setStyleSheet(radioStyle);

    auto* startBtn = new QPushButton("Start Game");
    startBtn->setStyleSheet(btnCssPrimary());

    connect(startBtn, &QPushButton::clicked, this, [=]() {
        selectedUnit = static_cast<UnitType>(group->checkedId());
        resetGame();
        controller->events().subscribe(this);
        render();
        stack->setCurrentWidget(gameScreen);
        logBox->clear();
        logLine("Game started. Use WASD or arrow keys to move.");
        legend->setText(legendHtml());
        updateEndTurnButtonText();
        updateSpecialActionTooltip();
    });

    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(12);
    layout->addWidget(rbFF);
    layout->addWidget(rbMedic);
    layout->addWidget(rbElec);
    layout->addSpacing(14);
    layout->addWidget(startBtn);

    return w;
}

// reset
void MainWindow::resetGame() {
    gameEnded = false;

    delete controller;
    controller = new GameController(GameState(7,7));
    auto& st = controller->state();

    // seed fires
    st.incidents.push_back(std::make_unique<FireIncident>(3,3));
    st.incidents.push_back(std::make_unique<FireIncident>(4,3));

    auto created = UnitFactory::create(selectedUnit, &st.map, 2, 3, 6);
    st.units.push_back(std::move(created));

    // fire strategy
    controller->setFireStrategy(std::make_unique<AggressiveFireSpreadStrategy>());

    // Important: resubscribe if we recreated controller after UI exists
    // (Constructor subscribes once, but restart recreates controller too)
    // we will re-subscribe in onRestart() after resetGame().
}

// UI
void MainWindow::buildUi() {
    central = new QWidget(this);
    auto* root = new QHBoxLayout(central);
    root->setContentsMargins(14, 14, 14, 14);
    root->setSpacing(14);

    // left: board
    auto* boardWrap = new QWidget(central);
    board = new QGridLayout(boardWrap);
    board->setSpacing(10);
    board->setContentsMargins(6, 6, 6, 6);
    boardWrap->setLayout(board);
    boardWrap->setStyleSheet("background:#f3f4f6; border-radius:16px;");

    cells.resize(7, std::vector<QLabel*>(7, nullptr));
    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            auto* lab = new QLabel(".");
            lab->setStyleSheet(cellCss("#e9ecef"));
            board->addWidget(lab, y, x);
            cells[y][x] = lab;
        }
    }

    // right: panel
    auto* panel = new QWidget(central);
    panel->setStyleSheet("background:#ffffff; border-radius:16px;");
    auto* side = new QVBoxLayout(panel);
    side->setContentsMargins(16, 16, 16, 16);
    side->setSpacing(10);

    lblTurn = new QLabel();
    lblAP = new QLabel();
    lblScore = new QLabel();
    lblTurn->setStyleSheet(panelLabelCss());
    lblAP->setStyleSheet(panelLabelCss());
    lblScore->setStyleSheet(panelLabelCss());

    lblStatus = new QLabel("Contain the fire");
    lblStatus->setStyleSheet(statCss());

    // movement on D-Pad
    btnUp = new QPushButton("▲");
    btnDown = new QPushButton("▼");
    btnLeft = new QPushButton("◀");
    btnRight = new QPushButton("▶");
    btnUp->setStyleSheet(btnCssMove());
    btnDown->setStyleSheet(btnCssMove());
    btnLeft->setStyleSheet(btnCssMove());
    btnRight->setStyleSheet(btnCssMove());

    auto* dpad = new QGridLayout();
    dpad->setSpacing(8);
    dpad->addWidget(btnUp, 0, 1);
    dpad->addWidget(btnLeft, 1, 0);
    dpad->addWidget(btnRight, 1, 2);
    dpad->addWidget(btnDown, 2, 1);

    btnExt = new QPushButton("Special Action");
    btnUndo = new QPushButton("Undo");
    btnEnd = new QPushButton("End Turn");
    btnRestart = new QPushButton("Restart");

    btnExt->setStyleSheet(btnCssPrimary());
    btnUndo->setStyleSheet(btnCssSecondary());
    btnEnd->setStyleSheet(btnCssSecondary());
    btnRestart->setStyleSheet(btnCssSecondary());

    // Back to menu button
    auto* btnBack = new QPushButton("Back to Menu");
    btnBack->setStyleSheet(btnCssSecondary());
    side->addWidget(btnBack);

    connect(btnBack, &QPushButton::clicked, this, [this]() {
    delete controller;
    controller = nullptr;
    gameEnded = false;

    logBox->clear();
    lblStatus->setText("Select a role");
    legend->clear();
    btnEnd->setText("End Turn");

    stack->setCurrentWidget(startScreen);
});


    // Legend
    legend = new QLabel();
    legend->setTextFormat(Qt::RichText);
    legend->setStyleSheet("font: 12px 'Inter','Helvetica','Arial'; color:#111; padding-top:4px;");
    legend->setText(legendHtml());

    // Log
    logBox = new QPlainTextEdit();
    logBox->setReadOnly(true);
    logBox->setFixedHeight(140);
    logBox->setStyleSheet(
        "QPlainTextEdit{background:#0f172a;color:#bfe8ff;border-radius:12px;padding:10px;"
        "font: 12px 'Menlo','Consolas','Courier New',monospace;}"
    );

    side->addWidget(lblTurn);
    side->addWidget(lblAP);
    side->addWidget(lblScore);
    side->addSpacing(6);
    side->addLayout(dpad);
    side->addWidget(btnExt);
    side->addWidget(btnUndo);
    side->addWidget(btnEnd);
    side->addWidget(btnRestart);
    side->addSpacing(6);
    side->addWidget(legend);
    side->addStretch(1);
    side->addWidget(lblStatus);
    side->addWidget(logBox);

    root->addWidget(boardWrap, 1);
    root->addWidget(panel, 0);

    connectSignals();
}

// signals
void MainWindow::connectSignals() {
    connect(btnUp, &QPushButton::clicked, this, &MainWindow::onMoveUp);
    connect(btnDown, &QPushButton::clicked, this, &MainWindow::onMoveDown);
    connect(btnLeft, &QPushButton::clicked, this, &MainWindow::onMoveLeft);
    connect(btnRight, &QPushButton::clicked, this, &MainWindow::onMoveRight);
    connect(btnExt, &QPushButton::clicked, this, &MainWindow::onExtinguish);
    connect(btnUndo, &QPushButton::clicked, this, &MainWindow::onUndo);
    connect(btnEnd, &QPushButton::clicked, this, &MainWindow::onEndTurn);
    connect(btnRestart, &QPushButton::clicked, this, &MainWindow::onRestart);
}

// keyboard
void MainWindow::keyPressEvent(QKeyEvent* e) {
    if (stack->currentWidget() != gameScreen) {
        QMainWindow::keyPressEvent(e);
        return;
    }

    if (gameEnded && e->key() != Qt::Key_R) {
        QMainWindow::keyPressEvent(e);
        return;
    }

    switch (e->key()) {
        case Qt::Key_W:
        case Qt::Key_Up:    onMoveUp(); break;

        case Qt::Key_S:
        case Qt::Key_Down:  onMoveDown(); break;

        case Qt::Key_A:
        case Qt::Key_Left:  onMoveLeft(); break;

        case Qt::Key_D:
        case Qt::Key_Right: onMoveRight(); break;

        case Qt::Key_E:     onExtinguish(); break;
        case Qt::Key_U:     onUndo(); break;
        case Qt::Key_T:     onEndTurn(); break;
        case Qt::Key_R:     onRestart(); break;

        default:
            QMainWindow::keyPressEvent(e);
            return;
    }
}

// rendering
QString MainWindow::cellTextFor(int x, int y) const {
    auto& st = controller->state();
    Tile* t = st.map.getTile(x, y);

    // Fire has highest priority
    if (t->getFireState() == FireState::BURNING) return "F";
    if (t->getFireState() == FireState::SMOLDERING) return "S";

    // Injured civilians
    if (t->hasInjured()) return "+";

    // Power outage
    if (t->hasPowerOutage()) return "⚡";

    // Terrain glyphs
    switch (t->getTerrain()) {
        case TerrainType::ROAD:     return ".";
        case TerrainType::PARK:     return "P";
        case TerrainType::BUILDING: return "B";
        case TerrainType::RUBBLE:   return "R";
        case TerrainType::WATER:    return "~";
    }
    return "?";
}


QString MainWindow::styleFor(int x, int y) const {
    auto& st = controller->state();
    Tile* t = st.map.getTile(x, y);
    if (!t) return cellCss("#e9ecef");

    if (t->hasInjured())     return cellCss("#ffb3b3", "#900");
    if (t->hasPowerOutage()) return cellCss("#ffe066", "#664d00");

    if (t->getFireState() == FireState::BURNING)
        return cellCss("#d60000", "#fff");

    if (t->getFireState() == FireState::SMOLDERING)
        return cellCss("#ff7a00", "#fff");

    switch (t->getTerrain()) {
        case TerrainType::ROAD:     return cellCss("#e9ecef");
        case TerrainType::PARK:     return cellCss("#b7f7b7");
        case TerrainType::BUILDING: return cellCss("#d2a679");
        case TerrainType::RUBBLE:   return cellCss("#c3c7cf");
        case TerrainType::WATER:    return cellCss("#8ac6ff");
    }
    return cellCss("#e9ecef");
}

void MainWindow::setCell(int r, int c, const QString& text, const QString& style) {
    if (r < 0 || c < 0) return;
    if (r >= static_cast<int>(cells.size())) return;
    if (c >= static_cast<int>(cells[r].size())) return;

    cells[r][c]->setText(text);
    cells[r][c]->setStyleSheet(style);
}

void MainWindow::render() {
    auto& st = controller->state();

    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            setCell(y, x, cellTextFor(x, y), styleFor(x, y));
        }
    }

    // draw firefighter on top
    auto& u = st.activeUnit();
    QString unitTag = "U";
    if (selectedUnit == UnitType::Firefighter) unitTag = "FF";
    else if (selectedUnit == UnitType::Medic) unitTag = "MD";
    else if (selectedUnit == UnitType::Electrician) unitTag = "EL";

    setCell(u.getY(), u.getX(), unitTag, cellCss("#111", "#fff"));

    lblTurn->setText(QString("Turn: %1").arg(st.turn));
    lblAP->setText(QString("AP: %1").arg(u.getAP()));
    lblScore->setText(QString("Score: %1").arg(st.score));
}

// logging
void MainWindow::logLine(const QString& msg) {
    logBox->appendPlainText(msg);
}

// enable and disable
void MainWindow::disableInputs(bool disable) {
    btnUp->setDisabled(disable);
    btnDown->setDisabled(disable);
    btnLeft->setDisabled(disable);
    btnRight->setDisabled(disable);
    btnExt->setDisabled(disable);
    btnUndo->setDisabled(disable);
    btnEnd->setDisabled(disable);
}

// slots
void MainWindow::onMoveUp()    { if (!gameEnded && controller->moveActive(0,-1)) { logLine("Moved up."); render(); } }
void MainWindow::onMoveDown()  { if (!gameEnded && controller->moveActive(0, 1)) { logLine("Moved down."); render(); } }
void MainWindow::onMoveLeft()  { if (!gameEnded && controller->moveActive(-1,0)) { logLine("Moved left."); render(); } }
void MainWindow::onMoveRight() { if (!gameEnded && controller->moveActive(1, 0)) { logLine("Moved right."); render(); } }

void MainWindow::onExtinguish() {
    if (gameEnded) return;

    bool ok = false;

    // Try the actions in a sensible order.
    // Firefighter: extinguish
    ok = controller->extinguish();
    if (!ok) ok = controller->heal();     // Medic
    if (!ok) ok = controller->repair();   // Electrician

    if (ok) logLine("Special action successful.");
    else logLine("No valid special action on this tile.");

    render();
}

void MainWindow::onUndo() {
    if (gameEnded) return;
    if (controller->undo()) logLine("Undo.");
    else logLine("Nothing to undo.");
    render();
}

void MainWindow::onEndTurn() {
    if (gameEnded) return;
    controller->endTurn();
    logLine("Turn ended.");
    render();
}

void MainWindow::onRestart() {
    resetGame();
    controller->events().subscribe(this); // new controller, re-subscribe
    disableInputs(false);
    if (selectedUnit == UnitType::Firefighter)
        lblStatus->setText("Contain the fire");
    else if (selectedUnit == UnitType::Medic)
        lblStatus->setText("Heal injured civilians (✚)");
    else if (selectedUnit == UnitType::Electrician)
        lblStatus->setText("Restore power (⚡)");

    updateEndTurnButtonText();
    legend->setText(legendHtml());

    gameEnded = false;
    logBox->clear();
    logLine("Game restarted.");
    render();
}

// events
void MainWindow::onGameEvent(const GameEvent& event) {
    switch (event.type) {
        case GameEventType::Move:
        case GameEventType::Extinguish:
        case GameEventType::FireSpread:
        case GameEventType::TurnEnd:
            logLine(QString::fromStdString(event.message));
            break;

        case GameEventType::GameWon:
            lblStatus->setText("CITY SAVED");
            logLine("You saved the city.");
            gameEnded = true;
            disableInputs(true);
            break;

        case GameEventType::GameLost:
            lblStatus->setText("CITY LOST");
            logLine("The city was overwhelmed by fire.");
            gameEnded = true;
            disableInputs(true);
            break;

        default:
            break;
    }
}