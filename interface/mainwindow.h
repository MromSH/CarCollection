#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include "../realisation/CarCollection.h"
#include "../realisation/RCCar.h"
#include "qcombobox.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddCar();
    void onRemoveCar();
    void onCarSelectionChanged();
    void onAddCommand();
    void onCalculatePosition();
    void onClearCarList();
    void onClearCommandQueue();
    void onSaveToFile();
    void onLoadFromFile();

private:
    void setupUI();
    void updateCarList();
    void showCarDetails(const QString& carName);

    CarCollection<std::string, std::shared_ptr<RCCar>> carCollection;

    QListWidget *carListWidget;
    QLineEdit *carNameEdit;
    QTextEdit *carDetailsText;
    QTextEdit *positionResultText;

    std::string QstringToSTD(const QString& str);
    QString STDToQstring(const std::string& str);

    QComboBox *commandTypeCombo;
    QDoubleSpinBox *commandValueSpin;
    QSpinBox *commandTimeSpin;

    QSpinBox *positionTimeSpin;

    QPushButton *addCarButton;
    QPushButton *removeCarButton;
    QPushButton *addCommandButton;
    QPushButton *calculatePositionButton;
    QPushButton *clearCarListButton;
    QPushButton *clearCommandQueueButton;
    QPushButton *saveButton;
    QPushButton *loadButton;
};

#endif
