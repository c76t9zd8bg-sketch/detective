#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "AccuseDialog.h"
#include "Case.h"
#include "Detective.h"
#include "Story.h"

#include <QMessageBox>
#include <QScrollBar>
#include <QStyle>
#include <vector>
using namespace std;

const int START_HOURS = 12;
const int SEARCH_COST = 2;
const int TRAVEL_COST = 1;
const int QUESTION_COST = 1;
const int WRONG_EVIDENCE_PENALTY = 2;

// Ink colours for the paper-style log
const QString INK_GREEN = "#2f6b3a";
const QString INK_RED   = "#a8302a";
const QString INK_BROWN = "#8a3b12";

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), theCase(nullptr), detective(nullptr),
      casesSolved(0), bestScore(0), interviewing(-1) {
    ui->setupUi(this);
    // Custom properties like variant="primary" are set after the stylesheet,
    // so apply the stylesheet again to pick them up
    setStyleSheet(styleSheet());
    ui->stack->setCurrentWidget(ui->startPage);
    ui->mainSplitter->setStretchFactor(0, 0);
    ui->mainSplitter->setStretchFactor(1, 1);
    ui->mainSplitter->setStretchFactor(2, 0);
    ui->mainSplitter->setSizes({280, 560, 330});

    // Start screen
    connect(ui->playButton, &QPushButton::clicked, this, &MainWindow::startCase);
    connect(ui->nameEdit, &QLineEdit::returnPressed, this, &MainWindow::startCase);
    connect(ui->howToButton, &QPushButton::clicked, this, &MainWindow::showHowToPlay);
    connect(ui->quitButton, &QPushButton::clicked, this, &MainWindow::close);

    // Investigation
    connect(ui->searchButton, &QPushButton::clicked, this, &MainWindow::search);
    connect(ui->travelButton, &QPushButton::clicked, this, &MainWindow::travel);
    connect(ui->travelList, &QListWidget::itemDoubleClicked, this, &MainWindow::travel);
    connect(ui->travelList, &QListWidget::currentRowChanged, this, &MainWindow::updateTravelButton);
    connect(ui->questionButton, &QPushButton::clicked, this, &MainWindow::question);
    connect(ui->suspectList, &QListWidget::itemDoubleClicked, this, &MainWindow::question);
    connect(ui->suspectList, &QListWidget::currentRowChanged, this, &MainWindow::updateSuspectPanel);
    connect(ui->showClueButton, &QPushButton::clicked, this, &MainWindow::showClueToSuspect);
    connect(ui->notebookList, &QListWidget::currentRowChanged, this, &MainWindow::updateClueDetail);
    connect(ui->accuseButton, &QPushButton::clicked, this, &MainWindow::makeAccusation);
    connect(ui->leaveButton, &QPushButton::clicked, this, &MainWindow::leaveCase);

    // Result screen
    connect(ui->menuButton, &QPushButton::clicked, this, &MainWindow::backToMenu);
    connect(ui->playAgainButton, &QPushButton::clicked, this, &MainWindow::startCase);

    refreshStats();
}

MainWindow::~MainWindow() {
    endCase();
    delete ui;
}

// Frees the current case and detective
void MainWindow::endCase() {
    delete detective;
    delete theCase;
    detective = nullptr;
    theCase = nullptr;
    interviewing = -1;
}

// ---------------- Helpers ----------------

QString MainWindow::q(const string& text) { return QString::fromStdString(text).toHtmlEscaped(); }

// Turns story text with \n and \n\n into HTML paragraphs
QString MainWindow::paragraphs(const string& text) {
    QString html = q(text);
    html.replace("\n\n", "</p><p>");
    html.replace("\n", "<br>");
    return "<p>" + html + "</p>";
}

// Re-applies the stylesheet after a dynamic property (like "low") changes
void MainWindow::repolish(QWidget* widget) {
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
}

void MainWindow::log(const QString& html) {
    logHtml += html;
    ui->logView->setHtml(logHtml);
    QScrollBar* bar = ui->logView->verticalScrollBar();
    bar->setValue(bar->maximum());
}

void MainWindow::logHeading(const QString& title, const QString& colour) {
    log("<h3 style='color:" + colour + "; margin-top:18px; margin-bottom:4px;'>" + title.toHtmlEscaped() + "</h3>");
}

void MainWindow::logText(const string& text) { log(paragraphs(text)); }

void MainWindow::logNote(const QString& text, const QString& colour) {
    log("<p style='color:" + colour + ";'><i>" + text.toHtmlEscaped() + "</i></p>");
}

void MainWindow::logClue(const Clue* clue) {
    log("<p style='margin-left:14px;'><b style='color:" + INK_GREEN + ";'>[" + q(clue->getType()) + "] "
        + q(clue->getName()) + "</b><br>" + q(clue->examine()) + "</p>");
}

void MainWindow::logSpeech(const string& who, const string& words) {
    log("<p><b style='color:" + INK_BROWN + ";'>" + q(who) + ":</b> &ldquo;" + q(words) + "&rdquo;</p>");
}

// ---------------- Start screen ----------------

void MainWindow::refreshStats() {
    ui->statsLabel->setText(QString("Cases solved: %1      Best score: %2").arg(casesSolved).arg(bestScore));
}

void MainWindow::showHowToPlay() {
    QMessageBox box(this);
    box.setWindowTitle("How to play");
    box.setTextFormat(Qt::RichText);
    box.setText(
        "<p>You have <b>12 hours</b> to solve the case.</p>"
        "<ul>"
        "<li><b>Search</b> a place to reveal the clues hidden there (2 hours).</li>"
        "<li><b>Travel</b> to another place (1 hour).</li>"
        "<li><b>Question</b> a suspect to hear their story (1 hour). While you're talking to them "
        "you can show them clues for free.</li>"
        "<li>Your <b>notebook</b> keeps every clue you find.</li>"
        "<li>To win, <b>accuse</b> the right suspect and present the clue that proves it.</li>"
        "</ul>"
        "<p>The wrong suspect loses the case. The right suspect with a weak clue costs 2 hours. "
        "When time runs out you must accuse someone.</p>"
        "<p>Score: 100 for solving, plus 10 for every hour left.</p>");
    box.exec();
}

// ---------------- Starting a case ----------------

void MainWindow::startCase() {
    endCase();
    theCase = createPitonCup();
    QString name = ui->nameEdit->text().trimmed();
    if (name.isEmpty()) name = "Holmes";
    detective = new Detective(name.toStdString(), START_HOURS);

    logHtml.clear();
    log("<h2 style='color:#2b2419; margin-bottom:2px;'>" + q(theCase->getTitle()) + "</h2>");
    logText(theCase->getStory());
    Location& start = theCase->getLocations()[detective->getLocation()];
    logNote("You arrive at " + q(start.getName()) + ". Your full case file is in the Case file tab.");

    ui->caseView->setHtml(caseFileHtml());
    ui->caseTitleLabel->setText(QString::fromStdString(theCase->getTitle()));
    ui->detectiveLabel->setText("Detective " + name);
    buildSuspectList();
    refreshAll();
    ui->sideTabs->setCurrentWidget(ui->caseTab);
    ui->stack->setCurrentWidget(ui->gamePage);
}

QString MainWindow::caseFileHtml() const {
    QString html = "<h2>" + q(theCase->getTitle()) + "</h2>" + paragraphs(theCase->getStory());
    html += "<h3>People involved</h3>";

    // The detective and the suspects are all Characters, so introduce()
    // runs the right version for each one (polymorphism)
    vector<Character*> people;
    people.push_back(detective);
    vector<Suspect>& suspects = theCase->getSuspects();
    for (int i = 0; i < (int)suspects.size(); i++) people.push_back(&suspects[i]);

    for (int i = 0; i < (int)people.size(); i++) {
        QString intro = q(people[i]->introduce());
        QString name = q(people[i]->getName());
        int at = intro.indexOf(name);
        if (at >= 0) intro.replace(at, name.length(), "<b style='color:" + INK_BROWN + ";'>" + name + "</b>");
        html += "<p style='margin-left:10px;'>" + intro + "</p>";
    }
    return html;
}

void MainWindow::buildSuspectList() {
    ui->suspectList->blockSignals(true);
    ui->suspectList->clear();
    vector<Suspect>& suspects = theCase->getSuspects();
    for (int i = 0; i < (int)suspects.size(); i++) {
        ui->suspectList->addItem(QString::fromStdString(suspects[i].getName()));
    }
    ui->suspectList->setCurrentRow(0);
    ui->suspectList->blockSignals(false);
}

// ---------------- Refreshing the screen ----------------

void MainWindow::refreshAll() {
    refreshHeader();
    refreshLocation();
    refreshTravel();
    refreshNotebook();
    updateSuspectPanel();
}

void MainWindow::refreshHeader() {
    int hours = detective->getHoursLeft();
    ui->hoursBar->setValue(hours);
    ui->hoursBar->setFormat(hours == 1 ? "1 hour left" : QString("%1 hours left").arg(hours));
    ui->hoursBar->setProperty("low", hours <= 3);
    repolish(ui->hoursBar);

    int clues = detective->getNotebook().size();
    ui->cluesLabel->setText(clues == 1 ? "1 clue" : QString("%1 clues").arg(clues));
}

void MainWindow::refreshLocation() {
    Location& here = theCase->getLocations()[detective->getLocation()];
    ui->locationNameLabel->setText(QString::fromStdString(here.getName()));
    ui->locationDescLabel->setText(QString::fromStdString(here.getDescription()));

    if (here.hasBeenSearched()) {
        ui->searchButton->setText("Already searched");
        ui->searchButton->setEnabled(false);
    } else {
        ui->searchButton->setText(QString("Search this place (%1 hours)").arg(SEARCH_COST));
        ui->searchButton->setEnabled(detective->getHoursLeft() >= SEARCH_COST);
    }
}

void MainWindow::refreshTravel() {
    int selected = ui->travelList->currentRow();
    ui->travelList->blockSignals(true);
    ui->travelList->clear();

    vector<Location>& locations = theCase->getLocations();
    for (int i = 0; i < (int)locations.size(); i++) {
        QString label = QString::fromStdString(locations[i].getName());
        if (i == detective->getLocation()) label += "  (here)";
        else if (locations[i].hasBeenSearched()) label += "  (searched)";
        QListWidgetItem* item = new QListWidgetItem(label, ui->travelList);
        if (i == detective->getLocation()) item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
    }
    if (selected >= 0 && selected != detective->getLocation()) ui->travelList->setCurrentRow(selected);
    else ui->travelList->setCurrentRow(-1);

    ui->travelList->blockSignals(false);
    updateTravelButton();
}

void MainWindow::updateTravelButton() {
    if (detective == nullptr) return;
    int row = ui->travelList->currentRow();
    ui->travelButton->setEnabled(row >= 0 && row != detective->getLocation());
}

void MainWindow::refreshNotebook() {
    const vector<Clue*>& notebook = detective->getNotebook();
    int selected = ui->notebookList->currentRow();
    ui->notebookList->blockSignals(true);
    ui->notebookList->clear();
    for (int i = 0; i < (int)notebook.size(); i++) {
        QListWidgetItem* item = new QListWidgetItem(
            QString::fromStdString(notebook[i]->getName()), ui->notebookList);
        item->setToolTip(QString::fromStdString(notebook[i]->getType()));
    }
    if (selected >= 0 && selected < (int)notebook.size()) ui->notebookList->setCurrentRow(selected);
    ui->notebookList->blockSignals(false);

    int tab = ui->sideTabs->indexOf(ui->notebookTab);
    ui->sideTabs->setTabText(tab, notebook.empty() ? "Notebook" : QString("Notebook (%1)").arg(notebook.size()));
    updateClueDetail();
    refreshClueChoices();
}

void MainWindow::updateClueDetail() {
    if (detective == nullptr) return;
    const vector<Clue*>& notebook = detective->getNotebook();
    int row = ui->notebookList->currentRow();
    if (notebook.empty()) {
        ui->clueDetail->setHtml("<p style='color:#93a9ae;'>No clues yet. Search a place or question a suspect.</p>");
    } else if (row < 0) {
        ui->clueDetail->setHtml("<p style='color:#93a9ae;'>Select a clue to read it again.</p>");
    } else {
        const Clue* clue = notebook[row];
        ui->clueDetail->setHtml("<p style='color:#9fd3c7;'><b>" + q(clue->getType()) + "</b></p>"
                                "<p><b style='color:#f2d48a;'>" + q(clue->getName()) + "</b></p>"
                                "<p>" + q(clue->examine()) + "</p>");
    }
}

void MainWindow::refreshClueChoices() {
    const vector<Clue*>& notebook = detective->getNotebook();
    int selected = ui->clueCombo->currentIndex();
    ui->clueCombo->clear();
    for (int i = 0; i < (int)notebook.size(); i++) {
        ui->clueCombo->addItem(QString::fromStdString(notebook[i]->getName()));
    }
    if (selected >= 0 && selected < ui->clueCombo->count()) ui->clueCombo->setCurrentIndex(selected);
}

void MainWindow::updateSuspectPanel() {
    if (detective == nullptr) return;
    vector<Suspect>& suspects = theCase->getSuspects();
    int row = ui->suspectList->currentRow();
    bool hasClues = !detective->getNotebook().empty();

    if (row < 0) {
        ui->suspectDetail->setText("Pick someone to question.");
        ui->questionButton->setEnabled(false);
    } else {
        ui->suspectDetail->setText(QString::fromStdString(suspects[row].introduce()));
        ui->questionButton->setEnabled(detective->getHoursLeft() >= QUESTION_COST);
        ui->questionButton->setText(interviewing == row ? "Talking to them now"
                                    : QString("Question them (%1 hour)").arg(QUESTION_COST));
        if (interviewing == row) ui->questionButton->setEnabled(false);
    }

    bool canShow = row >= 0 && interviewing == row && hasClues;
    ui->clueCombo->setEnabled(canShow);
    ui->showClueButton->setEnabled(canShow);
    if (!hasClues) ui->showClueHint->setText("You have no clues to show yet.");
    else if (row >= 0 && interviewing != row) ui->showClueHint->setText("Question them first, then you can show them clues.");
    else ui->showClueHint->clear();
}

// ---------------- Actions ----------------

void MainWindow::noteClue(Clue* clue) {
    if (detective->addClue(clue)) {
        logNote("Added to your notebook: " + QString::fromStdString(clue->getName()), INK_GREEN);
    }
}

void MainWindow::search() {
    Location& here = theCase->getLocations()[detective->getLocation()];
    if (here.hasBeenSearched()) {
        logNote("You've already searched " + QString::fromStdString(here.getName()) + ". No time spent.");
        return;
    }
    if (!detective->spendHours(SEARCH_COST)) {
        logNote("There isn't enough time left to search.");
        return;
    }
    interviewing = -1;

    vector<Clue*> found = here.search();
    logHeading("Searching " + QString::fromStdString(here.getName()));
    if (found.empty()) logNote("You search carefully but find nothing useful.");
    else logNote(found.size() == 1 ? "You found 1 clue:" : QString("You found %1 clues:").arg(found.size()));
    for (int i = 0; i < (int)found.size(); i++) {
        detective->addClue(found[i]);
        logClue(found[i]);
    }
    refreshAll();
    if (!found.empty()) {
        ui->notebookList->setCurrentRow(ui->notebookList->count() - 1);
        ui->sideTabs->setCurrentWidget(ui->notebookTab);
    }
    checkTimeUp();
}

void MainWindow::travel() {
    int choice = ui->travelList->currentRow();
    if (choice < 0 || choice == detective->getLocation()) return;
    if (!detective->spendHours(TRAVEL_COST)) {
        logNote("There isn't enough time left to travel.");
        return;
    }
    interviewing = -1;
    detective->moveTo(choice);

    Location& here = theCase->getLocations()[choice];
    logHeading("You travel to " + QString::fromStdString(here.getName()));
    logText(here.getDescription());
    ui->travelList->setCurrentRow(-1);
    refreshAll();
    checkTimeUp();
}

void MainWindow::question() {
    int choice = ui->suspectList->currentRow();
    if (choice < 0 || choice == interviewing) return;
    if (!detective->spendHours(QUESTION_COST)) {
        logNote("There isn't enough time left for an interview.");
        return;
    }
    interviewing = choice;

    Suspect& suspect = theCase->getSuspects()[choice];
    logHeading("Interview: " + QString::fromStdString(suspect.getName()), INK_BROWN);
    logText(suspect.introduce());
    logSpeech(suspect.getName(), suspect.getAlibi());

    Clue* testimony = suspect.giveTestimony();
    if (testimony != nullptr) {
        log("<p style='margin-left:14px;'>" + q(testimony->examine()) + "</p>");
        noteClue(testimony);
    }
    refreshAll();
    ui->sideTabs->setCurrentWidget(ui->suspectsTab);
    checkTimeUp();
}

void MainWindow::showClueToSuspect() {
    if (interviewing < 0) return;
    const vector<Clue*>& notebook = detective->getNotebook();
    int which = ui->clueCombo->currentIndex();
    if (which < 0 || which >= (int)notebook.size()) return;

    Suspect& suspect = theCase->getSuspects()[interviewing];
    logNote("You show " + QString::fromStdString(suspect.getName()) + ": "
            + QString::fromStdString(notebook[which]->getName()));
    logSpeech(suspect.getName(), suspect.reactTo(*notebook[which]));
}

void MainWindow::makeAccusation() { accuse(false); }

void MainWindow::leaveCase() {
    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Leave the case", "Walk away from this case? Your progress will be lost.");
    if (answer != QMessageBox::Yes) return;
    endCase();
    backToMenu();
}

void MainWindow::backToMenu() {
    refreshStats();
    ui->stack->setCurrentWidget(ui->startPage);
    ui->nameEdit->setFocus();
}

// ---------------- Accusing ----------------

bool MainWindow::checkTimeUp() {
    if (detective == nullptr || detective->getHoursLeft() > 0) return false;
    logHeading("Time is up", INK_RED);
    logNote("The police want an answer now. You must name the culprit.");
    accuse(true);
    return true;
}

bool MainWindow::accuse(bool forced) {
    const vector<Clue*>& notebook = detective->getNotebook();
    if (notebook.empty()) {
        if (!forced) {
            QMessageBox::information(this, "No evidence",
                "You have no evidence yet. You can't accuse anyone without proof.");
            return false;
        }
        finishCase(false, "Case lost", "With no evidence at all, the case falls apart.");
        return true;
    }

    vector<Suspect>& suspects = theCase->getSuspects();
    QStringList names, clueNames, clueDetails;
    for (int i = 0; i < (int)suspects.size(); i++) names << QString::fromStdString(suspects[i].getName());
    for (int i = 0; i < (int)notebook.size(); i++) {
        clueNames << QString::fromStdString(notebook[i]->getName());
        clueDetails << QString::fromStdString(notebook[i]->examine());
    }

    AccuseDialog dialog(names, clueNames, clueDetails, forced, this);
    if (dialog.exec() != QDialog::Accepted) return false;
    int who = dialog.chosenSuspect();
    int which = dialog.chosenClue();
    QString suspectName = names[who].toHtmlEscaped();
    QString clueName = clueNames[which].toHtmlEscaped();

    Verdict verdict = theCase->judge(who, *notebook[which]);
    if (verdict == SOLVED) {
        finishCase(true, "Case closed",
                   "You point at <b>" + suspectName + "</b> and present your evidence: <b>" + clueName
                   + "</b>. The room goes silent. It's over.");
        return true;
    }

    if (verdict == WEAK_EVIDENCE) {
        QString weak = "Your instinct about " + suspectName + " feels right, but &ldquo;" + clueName
                       + "&rdquo; doesn't prove it. The police let them go for now.";
        if (forced || detective->getHoursLeft() <= WRONG_EVIDENCE_PENALTY) {
            finishCase(false, "Case lost", weak + " There is no time left to build a better case.");
            return true;
        }
        detective->spendHours(WRONG_EVIDENCE_PENALTY);
        interviewing = -1;
        logHeading("Accusation failed", INK_RED);
        log("<p>" + weak + "</p>");
        logNote(QString("You lose %1 hours. Find stronger proof.").arg(WRONG_EVIDENCE_PENALTY), INK_RED);
        refreshAll();
        QMessageBox::warning(this, "Not enough proof",
            QString("That clue doesn't prove it. You lose %1 hours.").arg(WRONG_EVIDENCE_PENALTY));
        return false;
    }

    finishCase(false, "Wrong suspect",
               "<b>" + suspectName + "</b> is arrested, but the real culprit slips away.");
    return true;
}

void MainWindow::finishCase(bool solved, const QString& headline, const QString& story) {
    QString subtitle;
    QString body = "<p>" + story + "</p>";

    if (solved) {
        int score = 100 + detective->getHoursLeft() * 10;
        casesSolved++;
        if (score > bestScore) bestScore = score;

        QString rank = "Rookie";
        if (score >= 160) rank = "Legendary Detective";
        else if (score >= 130) rank = "Senior Inspector";
        else if (score >= 110) rank = "Detective";

        subtitle = QString("Score %1   |   Rank: %2").arg(score).arg(rank);
        body += QString("<p style='color:#93a9ae;'>100 for solving + 10 for each of the %1 hours left.</p>")
                    .arg(detective->getHoursLeft());
    } else {
        subtitle = "The culprit was " + QString::fromStdString(theCase->getCulpritName());
    }
    body += "<h3 style='color:#e0b03a;'>What really happened</h3>" + paragraphs(theCase->getEnding());

    ui->resultTitle->setText(headline);
    ui->resultTitle->setProperty("outcome", solved ? "win" : "lose");
    repolish(ui->resultTitle);
    ui->resultSubtitle->setText(subtitle);
    ui->resultBody->setHtml(body);

    endCase();
    refreshStats();
    ui->stack->setCurrentWidget(ui->resultPage);
}
