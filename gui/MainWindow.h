#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <string>

class Case;
class Clue;
class Detective;

namespace Ui { class MainWindow; }

// The Qt version of Game: same rules, but buttons and lists instead of typed menus.
// The layout lives in MainWindow.ui so it can be edited in Qt Designer.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    // Start screen
    void startCase();
    void showHowToPlay();

    // Actions during a case
    void search();
    void travel();
    void question();
    void showClueToSuspect();
    void makeAccusation();
    void leaveCase();

    // Result screen
    void backToMenu();

    // Keeping the side panels in sync with what is selected
    void updateClueDetail();
    void updateSuspectPanel();
    void updateTravelButton();

private:
    Ui::MainWindow* ui;
    Case* theCase;
    Detective* detective;
    int casesSolved;
    int bestScore;
    int interviewing;     // suspect currently being questioned, or -1
    QString logHtml;

    // Game flow
    void endCase();
    bool checkTimeUp();   // forces an accusation when the clock hits zero
    bool accuse(bool forced);   // returns true when the case is over
    void finishCase(bool solved, const QString& headline, const QString& story);

    // Refreshing the screen
    void refreshAll();
    void refreshHeader();
    void refreshLocation();
    void refreshTravel();
    void refreshNotebook();
    void refreshClueChoices();
    void refreshStats();
    void buildSuspectList();
    QString caseFileHtml() const;

    // Writing to the investigation log
    void log(const QString& html);
    void logHeading(const QString& title, const QString& colour = "#2b2419");
    void logText(const std::string& text);
    void logNote(const QString& text, const QString& colour = "#7b6f5a");
    void logClue(const Clue* clue);
    void logSpeech(const std::string& who, const std::string& words);
    void noteClue(Clue* clue);

    static QString q(const std::string& text);
    static QString paragraphs(const std::string& text);
    static void repolish(QWidget* widget);
};

#endif
