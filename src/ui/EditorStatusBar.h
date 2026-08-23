#pragma once

#include <QWidget>

class QLabel;

class EditorStatusBar : public QWidget {
    Q_OBJECT

public:
    explicit EditorStatusBar(QWidget* parent = nullptr);

    void setCursorPosition(int line, int column);
    void setTabWidth(int spaces);
    void setEncoding(const QString& encoding);
    void setLanguage(const QString& language);
    void setIdle();

private:
    QLabel* m_position;
    QLabel* m_indent;
    QLabel* m_encoding;
    QLabel* m_language;
};
