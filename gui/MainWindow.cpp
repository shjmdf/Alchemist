#include "MainWindow.hpp"

#include <QComboBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSlider>
#include <QSpinBox>
#include <QStringList>
#include <QTextEdit>
#include <QVariant>
#include <QVBoxLayout>

namespace
{
QString toQString(const std::string &value)
{
    return QString::fromStdString(value);
}

QString humorsText(const alchemist::Humors &humors)
{
    return QString("Blood %1 | Yellow %2 | Phlegm %3 | Black %4")
        .arg(humors.blood, 0, 'f', 1)
        .arg(humors.yellowBile, 0, 'f', 1)
        .arg(humors.phlegm, 0, 'f', 1)
        .arg(humors.blackBile, 0, 'f', 1);
}

QPushButton *makeButton(const QString &text)
{
    QPushButton *button = new QPushButton(text);
    button->setMinimumHeight(30);
    return button;
}
} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    buildUi();
    connectActions();
    refreshUi();
    appendStatus("Qt frontend is connected to the C++ backend.");
}

void MainWindow::buildUi()
{
    setWindowTitle("Four Humors Alchemy Workshop");
    resize(1280, 780);

    QWidget *central = new QWidget(this);
    QHBoxLayout *root = new QHBoxLayout(central);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(12);

    QVBoxLayout *leftColumn = new QVBoxLayout();
    leftColumn->setSpacing(10);

    QGroupBox *statusBox = new QGroupBox("Workshop");
    QGridLayout *statusLayout = new QGridLayout(statusBox);
    dayLabel_ = new QLabel();
    goldLabel_ = new QLabel();
    reputationLabel_ = new QLabel();
    newDayButton_ = makeButton("New Day");
    statusLayout->addWidget(dayLabel_, 0, 0);
    statusLayout->addWidget(goldLabel_, 0, 1);
    statusLayout->addWidget(reputationLabel_, 1, 0);
    statusLayout->addWidget(newDayButton_, 1, 1);

    QGroupBox *ordersBox = new QGroupBox("Orders");
    QVBoxLayout *ordersLayout = new QVBoxLayout(ordersBox);
    ordersList_ = new QListWidget();
    QHBoxLayout *orderButtons = new QHBoxLayout();
    acceptOrderButton_ = makeButton("Accept");
    rejectOrderButton_ = makeButton("Reject");
    orderButtons->addWidget(acceptOrderButton_);
    orderButtons->addWidget(rejectOrderButton_);
    ordersLayout->addWidget(ordersList_);
    ordersLayout->addLayout(orderButtons);

    QGroupBox *shopBox = new QGroupBox("Shop");
    QVBoxLayout *shopLayout = new QVBoxLayout(shopBox);
    shopList_ = new QListWidget();
    QHBoxLayout *buyLayout = new QHBoxLayout();
    quantitySpin_ = new QSpinBox();
    quantitySpin_->setRange(1, 99);
    buyButton_ = makeButton("Buy");
    buyLayout->addWidget(new QLabel("Qty"));
    buyLayout->addWidget(quantitySpin_);
    buyLayout->addWidget(buyButton_);
    shopLayout->addWidget(shopList_);
    shopLayout->addLayout(buyLayout);

    leftColumn->addWidget(statusBox);
    leftColumn->addWidget(ordersBox, 2);
    leftColumn->addWidget(shopBox, 2);

    mapWidget_ = new AlchemyMapWidget();
    mapWidget_->setGame(&game_);

    QVBoxLayout *rightColumn = new QVBoxLayout();
    rightColumn->setSpacing(10);

    QGroupBox *activeBox = new QGroupBox("Active Order");
    QVBoxLayout *activeLayout = new QVBoxLayout(activeBox);
    activeOrderLabel_ = new QLabel();
    activeOrderLabel_->setWordWrap(true);
    activeLayout->addWidget(activeOrderLabel_);

    QGroupBox *brewBox = new QGroupBox("Brewing");
    QGridLayout *brewLayout = new QGridLayout(brewBox);
    itemCombo_ = new QComboBox();
    heatSlider_ = new QSlider(Qt::Horizontal);
    heatSlider_->setRange(0, 100);
    heatSlider_->setValue(65);
    heatSlider_->setToolTip("Heat controls reaction strength and stretches the full path.");
    grindSlider_ = new QSlider(Qt::Horizontal);
    grindSlider_->setRange(0, 100);
    grindSlider_->setValue(85);
    grindSlider_->setToolTip("Grind controls how much of the full path is actually used.");
    previewButton_ = makeButton("Preview");
    applyButton_ = makeButton("Apply");
    stirStepButton_ = makeButton("Stir Step");
    stirAllButton_ = makeButton("Stir All");
    waterButton_ = makeButton("Water");
    dissolveButton_ = makeButton("Dissolve");
    settleButton_ = makeButton("Settle");
    brewLayout->addWidget(new QLabel("Material"), 0, 0);
    brewLayout->addWidget(itemCombo_, 0, 1, 1, 3);
    brewLayout->addWidget(new QLabel("Heat"), 1, 0);
    brewLayout->addWidget(heatSlider_, 1, 1, 1, 3);
    brewLayout->addWidget(new QLabel("Grind"), 2, 0);
    brewLayout->addWidget(grindSlider_, 2, 1, 1, 3);
    brewLayout->addWidget(previewButton_, 3, 0);
    brewLayout->addWidget(applyButton_, 3, 1);
    brewLayout->addWidget(stirStepButton_, 3, 2);
    brewLayout->addWidget(stirAllButton_, 3, 3);
    brewLayout->addWidget(waterButton_, 4, 0);
    brewLayout->addWidget(dissolveButton_, 4, 1);
    brewLayout->addWidget(settleButton_, 4, 2, 1, 2);

    QGroupBox *potionBox = new QGroupBox("Potion");
    QVBoxLayout *potionLayout = new QVBoxLayout(potionBox);
    potionLabel_ = new QLabel();
    potionLabel_->setWordWrap(true);
    potionLayout->addWidget(potionLabel_);

    QGroupBox *inventoryBox = new QGroupBox("Inventory");
    QVBoxLayout *inventoryLayout = new QVBoxLayout(inventoryBox);
    inventoryList_ = new QListWidget();
    inventoryLayout->addWidget(inventoryList_);

    QGroupBox *logBox = new QGroupBox("Log");
    QVBoxLayout *logLayout = new QVBoxLayout(logBox);
    logEdit_ = new QTextEdit();
    logEdit_->setReadOnly(true);
    logLayout->addWidget(logEdit_);

    rightColumn->addWidget(activeBox);
    rightColumn->addWidget(brewBox);
    rightColumn->addWidget(potionBox);
    rightColumn->addWidget(inventoryBox, 2);
    rightColumn->addWidget(logBox, 2);

    root->addLayout(leftColumn, 2);
    root->addWidget(mapWidget_, 4);
    root->addLayout(rightColumn, 2);
    setCentralWidget(central);
}

void MainWindow::connectActions()
{
    connect(newDayButton_, &QPushButton::clicked, this, [this]() {
        game_.startNewDay();
        mapWidget_->clearPreview();
        refreshUi();
        appendStatus("A new day starts. Orders and shop offers refreshed.");
    });

    connect(acceptOrderButton_, &QPushButton::clicked, this, [this]() {
        const int index = selectedOrderIndex();
        if (index < 0 || !game_.acceptOrder(static_cast<std::size_t>(index)))
        {
            QMessageBox::warning(this, "Accept Order", "Select an order first.");
            return;
        }
        mapWidget_->clearPreview();
        refreshUi();
        appendStatus("Accepted an order.");
    });

    connect(rejectOrderButton_, &QPushButton::clicked, this, [this]() {
        const int index = selectedOrderIndex();
        if (index < 0 || !game_.rejectOrder(static_cast<std::size_t>(index)))
        {
            QMessageBox::warning(this, "Reject Order", "Select an order first.");
            return;
        }
        refreshUi();
        appendStatus("Rejected an order.");
    });

    connect(buyButton_, &QPushButton::clicked, this, [this]() {
        const int itemId = selectedShopItemId();
        const int quantity = quantitySpin_->value();
        if (itemId <= 0 || !game_.buyItem(itemId, quantity))
        {
            QMessageBox::warning(this, "Buy", "The purchase could not be completed.");
            return;
        }
        refreshUi();
        appendStatus(QString("Bought %1 x%2.").arg(itemName(itemId)).arg(quantity));
    });

    connect(previewButton_, &QPushButton::clicked, this, [this]() {
        if (selectedBrewItemId() <= 0)
        {
            QMessageBox::warning(this, "Preview", "Select a material first.");
            return;
        }
        updateLivePreview();
        appendStatus(QString("Previewed %1 path.").arg(itemName(selectedBrewItemId())));
    });

    connect(heatSlider_, &QSlider::valueChanged, this, [this]() {
        updateLivePreview();
    });

    connect(grindSlider_, &QSlider::valueChanged, this, [this]() {
        updateLivePreview();
    });

    connect(itemCombo_, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, [this]() {
        updateLivePreview();
    });

    connect(applyButton_, &QPushButton::clicked, this, [this]() {
        const int itemId = selectedBrewItemId();
        if (itemId <= 0 || !game_.applyItemToPotion(itemId, heatSlider_->value(), grindSlider_->value() / 100.0))
        {
            QMessageBox::warning(this, "Apply", "The material could not be applied. Check active order and inventory.");
            return;
        }
        mapWidget_->clearPreview();
        refreshUi();
        appendStatus(QString("Applied %1.").arg(itemName(itemId)));
    });

    connect(stirStepButton_, &QPushButton::clicked, this, [this]() {
        if (!game_.stirStep())
        {
            appendStatus("There is no pending path to stir.");
        }
        refreshUi();
    });

    connect(stirAllButton_, &QPushButton::clicked, this, [this]() {
        const int steps = game_.stirAll();
        refreshUi();
        appendStatus(QString("Stirred %1 steps.").arg(steps));
    });

    connect(waterButton_, &QPushButton::clicked, this, [this]() {
        game_.addWater();
        mapWidget_->clearPreview();
        refreshUi();
        appendStatus("Added water.");
    });

    connect(dissolveButton_, &QPushButton::clicked, this, [this]() {
        if (!game_.dissolve())
        {
            appendStatus("Nothing could be dissolved backward.");
        }
        refreshUi();
    });

    connect(settleButton_, &QPushButton::clicked, this, [this]() {
        std::optional<alchemist::ScoreResult> result = game_.settlePotion();
        if (!result)
        {
            QMessageBox::warning(this, "Settle", "No active order to settle.");
            return;
        }
        mapWidget_->clearPreview();
        refreshUi();
        const QString message = QString("Grade %1 | Score %2 | Gold %3 | Reputation %4\n%5")
                                    .arg(toQString(alchemist::toString(result->grade)))
                                    .arg(result->numericScore)
                                    .arg(result->gold)
                                    .arg(result->reputationDelta)
                                    .arg(toQString(result->message));
        QMessageBox::information(this, "Settlement", message);
        appendStatus(message);
    });
}

void MainWindow::refreshUi()
{
    dayLabel_->setText(QString("Day: %1").arg(game_.day()));
    goldLabel_->setText(QString("Gold: %1").arg(game_.inventory().gold()));
    reputationLabel_->setText(QString("Reputation: %1").arg(game_.reputation()));

    refreshOrders();
    refreshShop();
    refreshInventory();
    refreshItemCombo();
    refreshPotionInfo();
    mapWidget_->update();
}

void MainWindow::updateLivePreview()
{
    const int itemId = selectedBrewItemId();
    if (itemId <= 0)
    {
        mapWidget_->clearPreview();
        return;
    }

    alchemist::PathPreview preview = game_.previewItemPath(itemId, heatSlider_->value(), grindSlider_->value() / 100.0);
    if (preview.actualPath.empty())
    {
        mapWidget_->clearPreview();
        return;
    }
    mapWidget_->setPreview(preview);
}

void MainWindow::refreshOrders()
{
    ordersList_->clear();
    const auto &orders = game_.orders().availableOrders();
    for (std::size_t i = 0; i < orders.size(); ++i)
    {
        const alchemist::Order &order = orders[i];
        QListWidgetItem *item = new QListWidgetItem(
            QString("%1 - %2 (%3 gold, %4)")
                .arg(toQString(order.customerName))
                .arg(toQString(order.potionName))
                .arg(order.basePrice)
                .arg(toQString(alchemist::toString(order.type))));
        item->setData(Qt::UserRole, static_cast<int>(i));
        item->setToolTip(toQString(order.description));
        ordersList_->addItem(item);
    }
}

void MainWindow::refreshShop()
{
    shopList_->clear();
    for (const alchemist::ShopOffer &offer : game_.shop().offers())
    {
        const alchemist::Item *item = game_.itemRepository().find(offer.itemId);
        if (item == nullptr)
        {
            continue;
        }
        QListWidgetItem *row = new QListWidgetItem(
            QString("%1 x%2 | %3 gold | %4")
                .arg(toQString(item->name))
                .arg(offer.stock)
                .arg(offer.price)
                .arg(toQString(alchemist::toString(item->type))));
        row->setData(Qt::UserRole, offer.itemId);
        row->setToolTip(toQString(item->effectText));
        shopList_->addItem(row);
    }
}

void MainWindow::refreshInventory()
{
    inventoryList_->clear();
    for (const alchemist::InventoryStack &stack : game_.inventory().stacks())
    {
        QListWidgetItem *row = new QListWidgetItem(QString("%1 x%2").arg(itemName(stack.itemId)).arg(stack.count));
        row->setData(Qt::UserRole, stack.itemId);
        inventoryList_->addItem(row);
    }
}

void MainWindow::refreshItemCombo()
{
    const int currentId = selectedBrewItemId();
    itemCombo_->clear();
    for (const alchemist::InventoryStack &stack : game_.inventory().stacks())
    {
        itemCombo_->addItem(QString("%1 x%2").arg(itemName(stack.itemId)).arg(stack.count), stack.itemId);
    }

    const int index = itemCombo_->findData(currentId);
    if (index >= 0)
    {
        itemCombo_->setCurrentIndex(index);
    }
}

void MainWindow::refreshPotionInfo()
{
    if (game_.activeOrder())
    {
        const alchemist::Order &order = *game_.activeOrder();
        activeOrderLabel_->setText(QString("%1 for %2\nTarget: (%3, %4)\n%5")
                                       .arg(toQString(order.potionName))
                                       .arg(toQString(order.customerName))
                                       .arg(order.targetPosition.x, 0, 'f', 1)
                                       .arg(order.targetPosition.y, 0, 'f', 1)
                                       .arg(toQString(order.description)));
    }
    else
    {
        activeOrderLabel_->setText("No active order.");
    }

    const alchemist::PotionState &potion = game_.potion();
    QStringList touchedNodes;
    for (const std::string &nodeId : potion.visitedPotionNodes)
    {
        for (const alchemist::PotionNode &node : game_.map().potionNodes())
        {
            if (node.id == nodeId)
            {
                touchedNodes << toQString(node.name);
                break;
            }
        }
    }

    potionLabel_->setText(QString("Position: (%1, %2)\nStability: %3 | Purity: %4\nPending path: %5\n%6\nTouched: %7")
                              .arg(potion.currentPosition.x, 0, 'f', 1)
                              .arg(potion.currentPosition.y, 0, 'f', 1)
                              .arg(potion.stability)
                              .arg(potion.purity)
                              .arg(potion.pendingPath.size())
                              .arg(humorsText(potion.humors))
                              .arg(touchedNodes.isEmpty() ? "None" : touchedNodes.join(", ")));
}

void MainWindow::appendStatus(const QString &message)
{
    logEdit_->append(message);
}

int MainWindow::selectedOrderIndex() const
{
    QListWidgetItem *item = ordersList_->currentItem();
    return item == nullptr ? -1 : item->data(Qt::UserRole).toInt();
}

int MainWindow::selectedShopItemId() const
{
    QListWidgetItem *item = shopList_->currentItem();
    return item == nullptr ? -1 : item->data(Qt::UserRole).toInt();
}

int MainWindow::selectedInventoryItemId() const
{
    QListWidgetItem *item = inventoryList_->currentItem();
    return item == nullptr ? -1 : item->data(Qt::UserRole).toInt();
}

int MainWindow::selectedBrewItemId() const
{
    return itemCombo_->currentData().toInt();
}

QString MainWindow::itemName(int itemId) const
{
    const alchemist::Item *item = game_.itemRepository().find(itemId);
    if (item == nullptr)
    {
        return QString("Item %1").arg(itemId);
    }
    return toQString(item->name);
}
