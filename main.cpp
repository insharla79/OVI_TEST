#include <QtWidgets/QApplication>
#include "src/main/OVIWidget.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("OVI");
    a.setApplicationVersion("Ver5.20260210");

    // Gray theme stylesheet
    // 배경색 팔레트:
    //   #2b2b2b : 메인 배경 (어두운 회색)
    //   #3c3c3c : 위젯/패널 배경 (중간 회색)
    //   #505050 : 테두리/강조 (밝은 회색)
    //   #1e1e1e : 타이틀바 배경 (매우 어두운 회색)
    //   #00b4d8 : 액센트 (시안, 유지)
    a.setStyleSheet(
        "QWidget { background-color: #2b2b2b; color: #e0e0e0; font-family: 'Segoe UI'; font-size: 12px; }"
        "QWidget[class='panel'] { background-color: #3c3c3c; }"
        "QPushButton { background-color: #3c3c3c; color: #e0e0e0; border: 1px solid #505050;"
        "              border-radius: 4px; padding: 4px 12px; min-height: 28px; }"
        "QPushButton:hover { background-color: #505050; border-color: #00b4d8; }"
        "QPushButton:pressed { background-color: #00b4d8; color: #2b2b2b; }"
        "QPushButton:checked { background-color: #505050; border-color: #00b4d8; color: #00b4d8; }"
        "QPushButton:disabled { color: #888888; border-color: #4a4a4a; }"
        "QLabel { color: #e0e0e0; }"
        "QFrame { border: 1px solid #505050; }"
        "QTableWidget { background-color: #3c3c3c; alternate-background-color: #444444;"
        "               gridline-color: #505050; border: 1px solid #505050; }"
        "QTableWidget::item { padding: 4px; color: #e0e0e0; }"
        "QTableWidget::item:selected { background-color: #505050; color: #00b4d8; }"
        "QHeaderView::section { background-color: #505050; color: #e0e0e0;"
        "                       padding: 4px 8px; border: 1px solid #444444; }"
        "QLineEdit { background-color: #3c3c3c; color: #e0e0e0; border: 1px solid #505050;"
        "            border-radius: 4px; padding: 4px 8px; }"
        "QLineEdit:focus { border-color: #00b4d8; }"
        "QComboBox { background-color: #3c3c3c; color: #e0e0e0; border: 1px solid #505050;"
        "            border-radius: 4px; padding: 4px 8px; }"
        "QComboBox::drop-down { border-left: 1px solid #505050; }"
        "QComboBox QAbstractItemView { background-color: #3c3c3c; color: #e0e0e0;"
        "                              selection-background-color: #505050; }"
        "QScrollBar:vertical { background-color: #2b2b2b; width: 8px; border: none; }"
        "QScrollBar::handle:vertical { background-color: #505050; border-radius: 4px; min-height: 20px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
        "QScrollBar:horizontal { background-color: #2b2b2b; height: 8px; border: none; }"
        "QScrollBar::handle:horizontal { background-color: #505050; border-radius: 4px; min-width: 20px; }"
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; }"
        "QTabWidget::pane { border: 1px solid #505050; background-color: #2b2b2b; }"
        "QTabBar::tab { background-color: #3c3c3c; color: #a0a0a0; padding: 6px 16px;"
        "               border: 1px solid #505050; border-bottom: none; margin-right: 2px; }"
        "QTabBar::tab:selected { background-color: #505050; color: #00b4d8; }"
        "QTabBar::tab:hover:!selected { background-color: #484848; color: #c0c0c0; }"
        "QSplitter::handle { background-color: #505050; }"
        "QSplitter::handle:horizontal { width: 3px; }"
        "QSplitter::handle:vertical { height: 3px; }"
        "QProgressBar { background-color: #3c3c3c; border: 1px solid #505050;"
        "               border-radius: 4px; text-align: center; color: #e0e0e0; }"
        "QProgressBar::chunk { background-color: #00b4d8; border-radius: 3px; }"
        "QGroupBox { border: 1px solid #505050; border-radius: 4px;"
        "            margin-top: 12px; padding-top: 8px; color: #00b4d8; }"
        "QGroupBox::title { color: #00b4d8; subcontrol-origin: margin; left: 8px; padding: 0 4px; }"
        "QSpinBox, QDoubleSpinBox { background-color: #3c3c3c; color: #e0e0e0;"
        "                           border: 1px solid #505050; border-radius: 4px; padding: 2px 4px; }"
        "QCheckBox { color: #e0e0e0; spacing: 6px; }"
        "QCheckBox::indicator { background-color: #3c3c3c; border: 1px solid #505050; width: 14px; height: 14px; border-radius: 2px; }"
        "QCheckBox::indicator:checked { background-color: #00b4d8; border-color: #00b4d8; }"
        "QRadioButton { color: #e0e0e0; spacing: 6px; }"
        "QRadioButton::indicator { background-color: #3c3c3c; border: 1px solid #505050;"
        "                          width: 14px; height: 14px; border-radius: 7px; }"
        "QRadioButton::indicator:checked { background-color: #00b4d8; border-color: #00b4d8; }"
        "QDialog { background-color: #2b2b2b; }"
        "QToolTip { background-color: #505050; color: #e0e0e0; border: 1px solid #00b4d8; padding: 4px; }"
    );

    OVIWidget w;
    w.show();
    return a.exec();
}
