#pragma once

#include <QDialog>

#include "SkinManager.h"

class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;

// Spotlight-style skin chooser: search box on top, one bounded scrolling
// list below (never taller than ~14 rows), keyboard-first — Enter selects,
// Esc closes, arrow keys move between search and list.
class SkinPickerDialog final : public QDialog {
    Q_OBJECT

  public:
    SkinPickerDialog(const QString& activeSkinId,
                     const QList<SkinManager::SkinInfo>& skins,
                     QWidget* parent = nullptr);

    QString selectedSkinId() const { return selectedId_; }

  protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

  private:
    void refilter(const QString& text);
    void activateItem(QListWidgetItem* item);
    QListWidgetItem* firstVisibleItem() const;

    QLineEdit* edit_ = nullptr;
    QListWidget* list_ = nullptr;
    QString selectedId_;
};
