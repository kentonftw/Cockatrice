#ifndef DLG_CLEANUP_DISCARD_H
#define DLG_CLEANUP_DISCARD_H

#include <QDialog>
#include <QList>
#include <QPair>
#include <QString>

class QDialogButtonBox;
class QLabel;
class QListWidget;
class QPushButton;

/**
 * @brief Asks the player which cards to discard in the cleanup step.
 *
 * Shows the cards in hand with checkboxes and enables Discard once exactly
 * the required number is ticked. "Keep hand" closes without discarding, for
 * when an effect such as "no maximum hand size" applies.
 */
class DlgCleanupDiscard : public QDialog
{
    Q_OBJECT
public:
    /**
     * @param handCards (card id, card name) for every card in hand.
     * @param discardCount How many cards must be discarded.
     */
    DlgCleanupDiscard(const QList<QPair<int, QString>> &handCards, int discardCount, QWidget *parent = nullptr);

    /** @brief Ids of the ticked cards. Valid after the dialog is accepted. */
    [[nodiscard]] QList<int> getSelectedCardIds() const;

private slots:
    void updateSelection();

private:
    int discardCount;
    QLabel *infoLabel;
    QListWidget *cardList;
    QDialogButtonBox *buttonBox;
    QPushButton *discardButton;
};

#endif // DLG_CLEANUP_DISCARD_H
