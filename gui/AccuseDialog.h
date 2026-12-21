#ifndef ACCUSEDIALOG_H
#define ACCUSEDIALOG_H

#include <QDialog>
#include <QStringList>

namespace Ui { class AccuseDialog; }

// Lets the player pick a suspect and the clue that proves it.
// When 'forced' is true (time has run out) the player cannot back out.
class AccuseDialog : public QDialog {
    Q_OBJECT

public:
    AccuseDialog(const QStringList& suspects, const QStringList& clueNames,
                 const QStringList& clueDetails, bool forced, QWidget* parent = nullptr);
    ~AccuseDialog();

    int chosenSuspect() const;
    int chosenClue() const;

public slots:
    void reject() override;

private slots:
    void showClueDetail(int index);

private:
    Ui::AccuseDialog* ui;
    QStringList details;
    bool forced;
};

#endif
