#ifndef RESULTITEM_H
#define RESULTITEM_H

#include <QWidget>
#include "Plugin.h"

class QLabel;

namespace Ui {
class ResultItem;
}

class ResultItem : public QWidget
{
    Q_OBJECT

public:
    explicit ResultItem(QWidget *parent = 0,Result* result = 0);
    ~ResultItem();
public:
    void update();
    void updateIcon(QPixmap& pixmap);
    void setTheme(QColor mainColorForImage = QColor());
public:
    QString m_uuid;
    Result m_result;
protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateStatus();
    void layoutStatus();
    QLabel *m_statusLabel;
    bool m_darkTheme = false;
    Ui::ResultItem *ui;
};

#endif // RESULTITEM_H
