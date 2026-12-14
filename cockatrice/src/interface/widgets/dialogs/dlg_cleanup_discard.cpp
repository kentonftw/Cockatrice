#include "dlg_cleanup_discard.h"

#include <QDialogButtonBox>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

DlgCleanupDiscard::DlgCleanupDiscard(const QList<QPair<int, QString>> &handCards, int _discardCount, QWidget *parent)
    : QDialog(parent), discardCount(_discardCount)
{
    setWindowTitle(tr("Cleanup: discard to hand size"));

    infoLabel = new QLabel(this);
    infoLabel->setWordWrap(true);

    cardList = new QListWidget(this);
    for (const auto &card : handCards) {
        auto *item = new QListWidgetItem(card.second, cardList);
        item->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
        item->setCheckState(Qt::Unchecked);
        item->setData(Qt::UserRole, card.first);
    }
    connect(cardList, &QListWidget::itemChanged, this, &DlgCleanupDiscard::updateSelection);

    buttonBox = new QDialogButtonBox(this);
    discardButton = buttonBox->addButton(tr("&Discard"), QDialogButtonBox::AcceptRole);
    buttonBox->addButton(tr("&Keep hand"), QDialogButtonBox::RejectRole);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(infoLabel);
    layout->addWidget(cardList);
    layout->addWidget(buttonBox);

    updateSelection();
    resize(360, 420);
}

QList<int> DlgCleanupDiscard::getSelectedCardIds() const
{
    QList<int> ids;
    for (int i = 0; i < cardList->count(); ++i) {
        const QListWidgetItem *item = cardList->item(i);
        if (item->checkState() == Qt::Checked) {
            ids.append(item->data(Qt::UserRole).toInt());
        }
    }
    return ids;
}

void DlgCleanupDiscard::updateSelection()
{
    const int selected = static_cast<int>(getSelectedCardIds().size());
    infoLabel->setText(tr("You have %1 cards in hand. Choose %2 to discard (%3 chosen).")
                           .arg(cardList->count())
                           .arg(discardCount)
                           .arg(selected));
    discardButton->setEnabled(selected == discardCount);
}
