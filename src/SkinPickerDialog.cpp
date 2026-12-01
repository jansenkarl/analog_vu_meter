#include "SkinPickerDialog.h"

#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QVBoxLayout>

namespace {

constexpr int kMaxVisibleRows = 14;
const QString kDefaultSkinId = QStringLiteral("__default__");

}  // namespace

SkinPickerDialog::SkinPickerDialog(const QString& activeSkinId,
                                   const QList<SkinManager::SkinInfo>& skins,
                                   QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(tr("Skins"));

    edit_ = new QLineEdit(this);
    edit_->setPlaceholderText(tr("Search skins..."));
    edit_->setClearButtonEnabled(true);

    list_ = new QListWidget(this);
    list_->setSelectionMode(QListWidget::SingleSelection);

    auto* defaultItem = new QListWidgetItem(tr("Default (no skin)"), list_);
    defaultItem->setData(Qt::UserRole, kDefaultSkinId);

    for (const SkinManager::SkinInfo& s : skins) {
        auto* item = new QListWidgetItem(s.name, list_);
        item->setData(Qt::UserRole, s.id);
        item->setToolTip(s.id);
    }

    // Bounded height: at most kMaxVisibleRows, then scroll — the dialog
    // stays compact no matter how many skins are installed.
    const int rowHeight = list_->sizeHintForRow(0);
    if (rowHeight > 0) {
        list_->setMaximumHeight(rowHeight * qMin(list_->count(), kMaxVisibleRows) +
                                2 * list_->frameWidth());
    }

    auto* hint = new QLabel(tr("Enter select · Esc close"), this);
    hint->setAlignment(Qt::AlignCenter);
    hint->setStyleSheet(QStringLiteral("color: gray; font-size: 11px;"));

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(edit_);
    layout->addWidget(list_);
    layout->addWidget(hint);

    // Preselect the active skin; otherwise the first entry.
    for (int i = 0; i < list_->count(); ++i) {
        if (list_->item(i)->data(Qt::UserRole).toString() == activeSkinId) {
            list_->setCurrentRow(i);
            break;
        }
    }
    if (!list_->currentItem())
        list_->setCurrentRow(0);

    connect(edit_, &QLineEdit::textChanged, this, &SkinPickerDialog::refilter);
    connect(edit_, &QLineEdit::returnPressed, this, [this]() {
        QListWidgetItem* current = list_->currentItem();
        activateItem(current && !current->isHidden() ? current : firstVisibleItem());
    });
    // Single click activates (launcher behavior); Enter in the list fires
    // itemActivated through the same path.
    connect(list_, &QListWidget::itemClicked, this, &SkinPickerDialog::activateItem);
    connect(list_, &QListWidget::itemActivated, this, &SkinPickerDialog::activateItem);

    edit_->installEventFilter(this);  // Down arrow jumps into the list
    edit_->setFocus();
}

// Keeps only the rows whose name contains `text` (case-insensitive).
void SkinPickerDialog::refilter(const QString& text) {
    const QString needle = text.trimmed();
    for (int i = 0; i < list_->count(); ++i) {
        QListWidgetItem* item = list_->item(i);
        item->setHidden(!needle.isEmpty() && !item->text().contains(needle, Qt::CaseInsensitive));
    }

    QListWidgetItem* current = list_->currentItem();
    if (!current || current->isHidden())
        list_->setCurrentRow(list_->row(firstVisibleItem()));
}

void SkinPickerDialog::activateItem(QListWidgetItem* item) {
    if (!item || item->isHidden())
        return;
    selectedId_ = item->data(Qt::UserRole).toString();
    accept();
}

QListWidgetItem* SkinPickerDialog::firstVisibleItem() const {
    for (int i = 0; i < list_->count(); ++i) {
        if (!list_->item(i)->isHidden())
            return list_->item(i);
    }
    return nullptr;
}

bool SkinPickerDialog::eventFilter(QObject* watched, QEvent* event) {
    if (watched == edit_ && event->type() == QEvent::KeyPress) {
        const auto* key = static_cast<QKeyEvent*>(event);
        if (key->key() == Qt::Key_Down) {
            if (!list_->currentItem() || list_->currentItem()->isHidden())
                list_->setCurrentRow(list_->row(firstVisibleItem()));
            list_->setFocus();
            return true;
        }
    }
    return QDialog::eventFilter(watched, event);
}
