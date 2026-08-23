#pragma once

#include <QWidget>

class QLineEdit;
class QLabel;
class QToolButton;
class QCheckBox;

class FindReplaceBar : public QWidget {
    Q_OBJECT

public:
    explicit FindReplaceBar(QWidget* parent = nullptr);

    void openFind();
    void openReplace();
    void closeBar();
    bool isOpen() const;
    QString findText() const;
    QString replaceText() const;
    bool caseSensitive() const;
    void setMatchStatus(int currentIndex, int total);

Q_SIGNALS:
    void findRequested(const QString& text, bool caseSensitive);
    void findNextRequested();
    void findPreviousRequested();
    void replaceRequested();
    void replaceAllRequested();
    void closed();

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    void setReplaceVisible(bool visible);

    QLineEdit* m_findEdit;
    QLineEdit* m_replaceEdit;
    QLabel* m_status;
    QCheckBox* m_caseBox;
    QWidget* m_replaceRow;
};
