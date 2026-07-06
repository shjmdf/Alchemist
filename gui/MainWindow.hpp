#pragma once

#include "AlchemyMapWidget.hpp"
#include "alchemist/GameController.hpp"

#include <QMainWindow>

class QLabel;
class QListWidget;
class QPushButton;
class QSlider;
class QSpinBox;
class QTextEdit;
class QComboBox;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void buildUi();
    void connectActions();
    void refreshUi();
    void refreshOrders();
    void refreshShop();
    void refreshInventory();
    void refreshItemCombo();
    void refreshPotionInfo();
    void updateLivePreview();
    void appendStatus(const QString &message);

    int selectedOrderIndex() const;
    int selectedShopItemId() const;
    int selectedInventoryItemId() const;
    int selectedBrewItemId() const;
    QString itemName(int itemId) const;

    alchemist::GameController game_;

    QLabel *dayLabel_ = nullptr;
    QLabel *goldLabel_ = nullptr;
    QLabel *reputationLabel_ = nullptr;
    QLabel *activeOrderLabel_ = nullptr;
    QLabel *potionLabel_ = nullptr;

    QListWidget *ordersList_ = nullptr;
    QListWidget *shopList_ = nullptr;
    QListWidget *inventoryList_ = nullptr;
    QTextEdit *logEdit_ = nullptr;
    QComboBox *itemCombo_ = nullptr;
    QSlider *heatSlider_ = nullptr;
    QSlider *grindSlider_ = nullptr;
    QSpinBox *quantitySpin_ = nullptr;

    QPushButton *acceptOrderButton_ = nullptr;
    QPushButton *rejectOrderButton_ = nullptr;
    QPushButton *newDayButton_ = nullptr;
    QPushButton *buyButton_ = nullptr;
    QPushButton *previewButton_ = nullptr;
    QPushButton *applyButton_ = nullptr;
    QPushButton *stirStepButton_ = nullptr;
    QPushButton *stirAllButton_ = nullptr;
    QPushButton *waterButton_ = nullptr;
    QPushButton *dissolveButton_ = nullptr;
    QPushButton *settleButton_ = nullptr;

    AlchemyMapWidget *mapWidget_ = nullptr;
};
