#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H

#include <QIcon>
#include <QLineEdit>
#include <QRect>

class QFocusEvent;
class QTimer;

class MyLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyLineEdit(QWidget *parent=0);
    QString separatorText() const;
    void setInputContext(const QString &name, const QString &toolTip, const QIcon &icon);
    void setInputContextSecondary(bool secondary);
    void clearInputContext();
protected:
    void keyPressEvent(QKeyEvent *me) override;
    void mousePressEvent(QMouseEvent *e) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void focusInEvent(QFocusEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
signals:
    void clicked();
    void sigInputContextRemove();
private:
    QRect contextCloseRect() const;
    void startContextCursor();
    void updateContextLayout();
    bool isAtStartOfSeparator() const;
    bool isAtEndOfSeparator() const;
    QChar separatorChar() const;

private:
    QString m_contextName;
    QIcon m_contextIcon;
    bool m_contextSecondary;
    int m_contextChipWidth;
    int m_contextAreaWidth;
    QTimer *m_contextCursorTimer;
    bool m_contextCursorVisible;
};

#endif // MYLINEEDIT_H
