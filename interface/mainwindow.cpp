#include "mainwindow.h"
#include <cmath>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
    updateCarList();
}

MainWindow::~MainWindow() { }

void MainWindow::setupUI() {
    setWindowTitle("Car Collection Manager");
    setMinimumSize(800, 600);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    QGroupBox *carListGroup = new QGroupBox("Car List", this);
    QVBoxLayout *carListLayout = new QVBoxLayout(carListGroup);

    carListWidget = new QListWidget(this);
    carListLayout->addWidget(carListWidget);

    QGroupBox *carManagementGroup = new QGroupBox("Car Management", this);
    QVBoxLayout *carManagementLayout = new QVBoxLayout(carManagementGroup);

    carNameEdit = new QLineEdit(this);
    carNameEdit->setPlaceholderText("Enter car name");
    carManagementLayout->addWidget(carNameEdit);

    QHBoxLayout *carButtonsLayout = new QHBoxLayout();
    addCarButton = new QPushButton("Add Car", this);
    removeCarButton = new QPushButton("Remove Car", this);
    carButtonsLayout->addWidget(addCarButton);
    carButtonsLayout->addWidget(removeCarButton);
    carManagementLayout->addLayout(carButtonsLayout);

    carListLayout->addWidget(carManagementGroup);

    QWidget *rightPanel = new QWidget(this);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);

    QGroupBox *carDetailsGroup = new QGroupBox("Car Details", this);
    QVBoxLayout *carDetailsLayout = new QVBoxLayout(carDetailsGroup);

    carDetailsText = new QTextEdit(this);
    carDetailsText->setReadOnly(true);
    carDetailsLayout->addWidget(carDetailsText);

    QGroupBox *commandGroup = new QGroupBox("Add Command", this);
    QGridLayout *commandLayout = new QGridLayout(commandGroup);

    commandLayout->addWidget(new QLabel("Type:", this), 0, 0);
    commandTypeCombo = new QComboBox(this);
    commandTypeCombo->addItems({"Accelerate", "Brake", "Turn"});
    commandLayout->addWidget(commandTypeCombo, 0, 1);

    commandLayout->addWidget(new QLabel("Value:", this), 1, 0);
    commandValueSpin = new QDoubleSpinBox(this);
    commandValueSpin->setRange(-100000000.0, 100000000.0);
    commandValueSpin->setDecimals(5);
    commandValueSpin->setLocale(QLocale(QLocale::C));
    commandValueSpin->setGroupSeparatorShown(false);
    commandLayout->addWidget(commandValueSpin, 1, 1);

    commandLayout->addWidget(new QLabel("Time:", this), 2, 0);
    commandTimeSpin = new QSpinBox(this);
    commandTimeSpin->setRange(0, 1000000);
    commandLayout->addWidget(commandTimeSpin, 2, 1);

    addCommandButton = new QPushButton("Add Command", this);
    commandLayout->addWidget(addCommandButton, 3, 0, 1, 2);

    QGroupBox *positionGroup = new QGroupBox("Calculate Position", this);
    QHBoxLayout *positionLayout = new QHBoxLayout(positionGroup);

    positionLayout->addWidget(new QLabel("Time:", this));
    positionTimeSpin = new QSpinBox(this);
    positionTimeSpin->setRange(0, 1000000);
    positionLayout->addWidget(positionTimeSpin);

    calculatePositionButton = new QPushButton("Calculate", this);
    positionLayout->addWidget(calculatePositionButton);

    positionResultText = new QTextEdit(this);
    positionResultText->setReadOnly(true);
    positionResultText->setMaximumHeight(100);
    positionLayout->addWidget(positionResultText);

    QGroupBox *managementGroup = new QGroupBox("Management", this);
    QVBoxLayout *managementLayout = new QVBoxLayout(managementGroup);

    clearCommandQueueButton = new QPushButton("Clear Command Queue", this);
    clearCarListButton = new QPushButton("Clear All Cars", this);
    saveButton = new QPushButton("Save to File", this);
    loadButton = new QPushButton("Load from File", this);

    managementLayout->addWidget(clearCommandQueueButton);
    managementLayout->addWidget(clearCarListButton);
    managementLayout->addWidget(saveButton);
    managementLayout->addWidget(loadButton);

    rightLayout->addWidget(carDetailsGroup);
    rightLayout->addWidget(commandGroup);
    rightLayout->addWidget(positionGroup);
    rightLayout->addWidget(managementGroup);
    rightLayout->addStretch();

    mainLayout->addWidget(carListGroup, 1);
    mainLayout->addWidget(rightPanel, 2);

    connect(addCarButton, &QPushButton::clicked, this, &MainWindow::onAddCar);
    connect(removeCarButton, &QPushButton::clicked, this, &MainWindow::onRemoveCar);
    connect(carListWidget, &QListWidget::itemSelectionChanged, this, &MainWindow::onCarSelectionChanged);
    connect(addCommandButton, &QPushButton::clicked, this, &MainWindow::onAddCommand);
    connect(calculatePositionButton, &QPushButton::clicked, this, &MainWindow::onCalculatePosition);
    connect(clearCarListButton, &QPushButton::clicked, this, &MainWindow::onClearCarList);
    connect(clearCommandQueueButton, &QPushButton::clicked, this, &MainWindow::onClearCommandQueue);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onLoadFromFile);

}

std::string MainWindow::QstringToSTD(const QString& str) {
    return str.toStdString();
}

QString MainWindow::STDToQstring(const std::string& str) {
    return QString::fromStdString(str);
}

void MainWindow::updateCarList() {
    carListWidget->clear();
    auto lst = carCollection.carList();
    for (size_t i = 0; i < lst.size(); i++) {
        carListWidget->addItem(STDToQstring(lst[i]));
    }
}

void MainWindow::showCarDetails(const QString& carName) {
    std::string carN = QstringToSTD(carName);
    if (carCollection.find(carN)) {
        auto car = carCollection[carN];

        std::stringstream s;
        car->writeQueue(s);

        QString info = QString("%1:\n%2").arg(carName).arg(STDToQstring(s.str()));

        carDetailsText->setText(info);
    }
}

void MainWindow::onAddCar() {
    QString carName = carNameEdit->text().trimmed();
    if (carName.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter a car name");
        return;
    }

    std::string carN = QstringToSTD(carName);

    if (carCollection.find(carN)) {
        QMessageBox::warning(this, "Error", "Car with such name is already exists");
        return;
    }

    auto car = std::make_shared<RCCar>();
    carCollection.insert(carN, car);
    updateCarList();
    carNameEdit->clear();
}

void MainWindow::onRemoveCar() {
    QList<QListWidgetItem*> selectedItems = carListWidget->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select a car to remove");
        return;
    }

    std::string carName = QstringToSTD(selectedItems.first()->text());

    if (carCollection.find(carName)) {
        carCollection.remove(carName);
        updateCarList();
        carDetailsText->clear();
    } else {
        QMessageBox::warning(this, "Error", "No such car in collection");
    }
}

void MainWindow::onCarSelectionChanged() {
    QList<QListWidgetItem*> selectedItems = carListWidget->selectedItems();
    if (!selectedItems.isEmpty()) {
        QString carName = selectedItems.first()->text();
        showCarDetails(carName);
    }
}

void MainWindow::onAddCommand() {
    QList<QListWidgetItem*> selectedItems = carListWidget->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select a car first");
        return;
    }

    QString carName = selectedItems.first()->text();
    std::string carN = QstringToSTD(carName);

    if (!carCollection.find(carN)) {
         QMessageBox::warning(this, "Error", "No such car in collection");
         return;
    }

    auto car = carCollection[carN];
    int commandType = commandTypeCombo->currentIndex();
    float value = commandValueSpin->value();
    int time = commandTimeSpin->value();

    QString commandN;
    switch (commandType) {
    case 0:
        commandN = "accelerating";
        value = std::fabs(value);
        break;
    case 1:
        commandN = "braking";
        value = std::fabs(value) * (-1);
        break;
    case 2:
        commandN = "turning";
        break;
    }

    car->add_command(QstringToSTD(commandN), time, value);
    showCarDetails(carName);
}

void MainWindow::onCalculatePosition() {
    QList<QListWidgetItem*> selectedItems = carListWidget->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select a car first");
        return;
    }

    QString carName = selectedItems.first()->text();
    std::string carN = QstringToSTD(carName);

    if (!carCollection.find(carN)) {
        QMessageBox::warning(this, "Error", "No such car in collection");
        return;
    }

    auto car = carCollection[carN];
    int time = positionTimeSpin->value();

    auto position = car->calculate_position(time);

    float x = position.first;
    float y = position.second;

    QString result = QString("Position at time %1:\nX: %2\nY: %3").arg(time).arg(x).arg(y);

    positionResultText->setText(result);
}

void MainWindow::onClearCarList() {
    if (carListWidget->count() == 0) {
        QMessageBox::information(this, "Info", "Collection is already empty");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmation", "You are about to clear collection. Are you sure?", QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        carCollection.clear();
        carListWidget->clear();
        carDetailsText->clear();
    }
}

void MainWindow::onClearCommandQueue() {
    QList<QListWidgetItem*> selectedItems = carListWidget->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select a car first");
        return;
    }

    QString carName = selectedItems.first()->text();
    std::string carN = QstringToSTD(carName);

    if (!carCollection.find(carN)) {
        QMessageBox::warning(this, "Error", "No such car in collection");
        return;
    }

    auto car = carCollection[carN];
    car->clear_queue();
    showCarDetails(carName);

    QMessageBox::information(this, "Success", QString("Command queue of car is empty now"));
}

void MainWindow::onSaveToFile() {
    QString filePath = QFileDialog::getSaveFileName(this, "Save Collection", "", "Text Files (*.txt)", nullptr, QFileDialog::DontConfirmOverwrite);
    if (filePath.isEmpty()) {
        return;
    }

    std::string encodedFilePath = filePath.toLocal8Bit().constData();

    if (carCollection.saveToFile(encodedFilePath)) {
        QMessageBox::information(this, "Success", "Collection was saved successfully");
    } else {
        QMessageBox::warning(this, "Error", "Error occured during saving process");
    }
}

void MainWindow::onLoadFromFile() {
    if (carListWidget->count() > 0) {
        QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmation",
        QString("1. The format for each car(example): CarName [\"turning\", 13, 13.15] [\"braking\", 10, 9.134]\n"
        "You should write name of the car firstly, then commands in [] separating them with space\n"
        "Each command consit of: command name in \" \", integer value - time, float value - value for command\n"
        "2. After downloading collection from file your current collection would be replaced with it. Are you sure?"),
        QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::No) {
            return;
        }
    }

    QString filePath = QFileDialog::getOpenFileName(this, "Load Collection", "", "Text Files (*.txt)");
    if (filePath.isEmpty()) {
        return;
    }

    std::string encodedFilePath = filePath.toLocal8Bit().constData();

    if (carCollection.loadFromFile(encodedFilePath)) {
        updateCarList();
        carDetailsText->clear();
    } else {
        QMessageBox::warning(this, "Error", "Error occurred during loading collection from file");
    }
}
