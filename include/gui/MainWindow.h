#pragma once
#include "core/CampusGraph.h"
#include "core/CampusRepository.h"
#include "core/EmergencyManager.h"
#include "core/ShuttleManager.h"
#include "dsa/DoublyLinkedList.h"
#include "dsa/LinkedStack.h"
#include "gui/CampusMapWidget.h"
#include <QMainWindow>
#include <QComboBox>
#include <QLabel>
#include <QTableWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QTabWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QGraphicsView>
#include <QMessageBox>
#include <QString>
#include <vector>

class MainWindow : public QMainWindow {
    campusroute::CampusGraph graph_;
    campusroute::EmergencyManager emergencies_;
    campusroute::ShuttleManager shuttle_;
    campusroute::dsa::DoublyLinkedList<QString> routeHistory_;
    campusroute::dsa::LinkedStack<std::vector<int>> routeUndo_;
    QString dataDirectory_;
    QTabWidget* tabs_{};
    CampusMapWidget* map_{};
    QComboBox *startCombo_{},*endCombo_{},*algorithmCombo_{};
    QLabel* routeSummary_{};
    QTextEdit* routeDetails_{};
    QTableWidget *locationTable_{},*pathTable_{},*emergencyTable_{};
    QLineEdit* directorySearch_{};
    QLabel* directoryResult_{};
    QComboBox *emergencyLocation_{},*emergencySeverity_{};
    QLineEdit* emergencyDescription_{};
    QLabel* shuttleCurrent_{};
    QTableWidget* historyTable_{};

    void buildUi();
    QWidget* buildNavigationTab();
    QWidget* buildLocationsTab();
    QWidget* buildConnectionsTab();
    QWidget* buildDirectoryTab();
    QWidget* buildEmergencyTab();
    QWidget* buildShuttleTab();
    QWidget* buildHistoryTab();
    QWidget* buildAnalyticsTab();
    void refreshAll();
    void refreshLocationSelectors();
    void refreshLocationTable();
    void refreshPathTable();
    void refreshEmergencyTable();
    void refreshHistoryTable();
    void findRoute();
    void addLocation();
    void addPath();
    void searchDirectory();
    void addEmergency();
    void dispatchEmergency();
    void advanceShuttle();
    void undoRoute();
    void saveData();
    int selectedId(const QComboBox* combo) const;

public:
    explicit MainWindow(QWidget* parent=nullptr);
};
