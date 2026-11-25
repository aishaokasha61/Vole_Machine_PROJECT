#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QApplication> // Required for processEvents()
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
    updateUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // --- Top Section: Tables ---
    QHBoxLayout *tablesLayout = new QHBoxLayout();

    memoryTable = new QTableWidget(16, 16);
    memoryTable->setHorizontalHeaderLabels({"0","1","2","3","4","5","6","7","8","9","A","B","C","D","E","F"});
    memoryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    registerTable = new QTableWidget(16, 2);
    registerTable->setHorizontalHeaderLabels({"Reg", "Value"});
    registerTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    for (int i = 0; i < 16; ++i) {
        registerTable->setItem(i, 0, new QTableWidgetItem(QString::number(i, 16).toUpper()));
    }

    tablesLayout->addWidget(memoryTable);
    tablesLayout->addWidget(registerTable);
    mainLayout->addLayout(tablesLayout);

    // --- Middle Section: Screen Output ---
    outputDisplay = new QTextEdit();
    outputDisplay->setReadOnly(true);
    outputDisplay->setPlaceholderText("Screen Output will appear here...");
    mainLayout->addWidget(outputDisplay);

    // --- Bottom Section: Controls ---
    QHBoxLayout *controlsLayout = new QHBoxLayout();

    loadBtn = new QPushButton("Load Program");
    stepBtn = new QPushButton("Step");
    runBtn = new QPushButton("Run All");

    addressInput = new QLineEdit();
    addressInput->setPlaceholderText("Addr (Hex, e.g., 00)");
    addressInput->setMaxLength(2);

    valueInput = new QLineEdit();
    valueInput->setPlaceholderText("Val (Hex, e.g., FF)");
    valueInput->setMaxLength(2);

    editBtn = new QPushButton("Edit Mem");

    controlsLayout->addWidget(loadBtn);
    controlsLayout->addWidget(stepBtn);
    controlsLayout->addWidget(runBtn);
    controlsLayout->addStretch();
    controlsLayout->addWidget(addressInput);
    controlsLayout->addWidget(valueInput);
    controlsLayout->addWidget(editBtn);

    mainLayout->addLayout(controlsLayout);

    // Connect buttons to slots
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::onLoadProgramClicked);
    connect(stepBtn, &QPushButton::clicked, this, &MainWindow::onStepClicked);
    connect(runBtn, &QPushButton::clicked, this, &MainWindow::onRunClicked);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditMemoryClicked);
}

void MainWindow::onLoadProgramClicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open Program File", "", "Text Files (*.txt)");
    if (fileName.isEmpty()) return;

    // Ask user for start address (Decimal 0-254 for easier validation)
    bool ok;
    int startAddr = QInputDialog::getInt(this, "Start Address", "Enter start address (Decimal 0-254):", 0, 0, 254, 1, &ok);
    if (!ok) return; // User canceled

    // Validate even address
    if (startAddr % 2 != 0) {
        QMessageBox::warning(this, "Error", "Start address must be an even number (e.g., 0, 2, 4).");
        return;
    }

    // Note: Ensure your VoleSimulator has a method like: bool loadProgramFromFile(const std::string&, int)
    bool success = simulator.loadProgramFromFile(fileName.toStdString(), startAddr);

    if (success) {
        simulator.getCPU().reset(startAddr); // Reset PC to the chosen start address
        outputDisplay->clear(); // Clear old screen output
        outputDisplay->append("Loaded: " + fileName + " at address: " + QString::number(startAddr, 16).toUpper());
        updateUI();
    } else {
        QMessageBox::critical(this, "Load Error", "Failed to load program. Check file format or address bounds.");
    }
}

void MainWindow::onStepClicked() {
    // Note: Ensure your VoleSimulator or CPU has a step() or executeOneStep() method
    simulator.getCPU().step(simulator.getMemory(), simulator.getScreen());
    updateUI();
}

void MainWindow::onRunClicked() {
    if (simulator.getCPU().isHalted()) {
        simulator.getCPU().reset(0); // Wake it up if it was halted
    }
    while(!simulator.getCPU().isHalted()) {
        simulator.executeOneStep(); // Use the simulator's step method
        updateUI();
        QApplication::processEvents();
    }
    updateUI();
    outputDisplay->append("\n[HALTED]");
}

void MainWindow::onEditMemoryClicked() {
    bool okAddr, okVal;
    // Parse inputs as Hexadecimal (base 16)
    int addr = addressInput->text().toInt(&okAddr, 16);
    int val = valueInput->text().toInt(&okVal, 16);

    if (okAddr && okVal && addr >= 0 && addr < 256) {
        simulator.getMemory().setCell(addr, val);
        addressInput->clear();
        valueInput->clear();
        updateUI();
    } else {
        QMessageBox::warning(this, "Error", "Invalid Hex Address or Value (Must be 00-FF).");
    }
}

void MainWindow::updateUI() {
    // 1. Update Memory Table
    for(int i = 0; i < 256; i++) {
        uint8_t val = simulator.getMemory().readCell(i);
        QString hexVal = QString::number(val, 16).toUpper().rightJustified(2, '0');
        int row = i / 16;
        int col = i % 16;

        if (!memoryTable->item(row, col)) {
            memoryTable->setItem(row, col, new QTableWidgetItem(hexVal));
        } else {
            memoryTable->item(row, col)->setText(hexVal);
        }
    }

    // 2. Update Registers
    for(int i = 0; i < 16; i++) {
        uint8_t val = simulator.getCPU().getRegister(i);
        QString hexVal = QString::number(val, 16).toUpper().rightJustified(2, '0');

        if (!registerTable->item(i, 1)) {
            registerTable->setItem(i, 1, new QTableWidgetItem(hexVal));
        } else {
            registerTable->item(i, 1)->setText(hexVal);
        }
    }

    // 3. Update Screen Output (READ FROM SCREEN OBJECT, NOT MEMORY!)
    QString screenText = QString::fromStdString(simulator.getScreen().getOutput());
    if (!screenText.isEmpty()) {
        outputDisplay->setPlainText(screenText);
    }

}