#include "AccuseDialog.h"
#include "ui_AccuseDialog.h"
#include <QStyle>

AccuseDialog::AccuseDialog(const QStringList& suspects, const QStringList& clueNames,
                           const QStringList& clueDetails, bool forced, QWidget* parent)
    : QDialog(parent), ui(new Ui::AccuseDialog), details(clueDetails), forced(forced) {
    ui->setupUi(this);
    // Re-apply the inherited stylesheet so variant/role properties take effect
    for (QWidget* child : findChildren<QWidget*>()) {
        child->style()->unpolish(child);
        child->style()->polish(child);
    }

    ui->suspectCombo->addItems(suspects);
    ui->clueCombo->addItems(clueNames);
    connect(ui->clueCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AccuseDialog::showClueDetail);
    showClueDetail(ui->clueCombo->currentIndex());

    if (forced) {
        setWindowTitle("Time is up");
        ui->introLabel->setText("The police want an answer now. Name the culprit and present your proof.");
        ui->cancelButton->hide();
        setWindowFlag(Qt::WindowCloseButtonHint, false);
    }
}

AccuseDialog::~AccuseDialog() { delete ui; }

int AccuseDialog::chosenSuspect() const { return ui->suspectCombo->currentIndex(); }
int AccuseDialog::chosenClue() const { return ui->clueCombo->currentIndex(); }

// Escape or the close button: ignored when the accusation is forced
void AccuseDialog::reject() {
    if (forced) return;
    QDialog::reject();
}

void AccuseDialog::showClueDetail(int index) {
    if (index >= 0 && index < details.size()) ui->clueDetailLabel->setText(details[index]);
    else ui->clueDetailLabel->clear();
}
