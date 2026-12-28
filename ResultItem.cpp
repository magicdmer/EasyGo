#include "ResultItem.h"
#include "ui_ResultItem.h"
#include <QDesktopWidget>
#include <QFileIconProvider>
#include "ThemeSetting.h"
#include "HelperFunc.h"

#if defined(_MSC_VER) && (_MSC_VER >= 1600)
# pragma execution_character_set("utf-8")
#endif

ResultItem::ResultItem(QWidget *parent,Result* result) :
    QWidget(parent),
    m_result(*result),
    m_statusLabel(new QLabel(this)),
    ui(new Ui::ResultItem)
{
    ui->setupUi(this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setTextFormat(Qt::PlainText);
    m_statusLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_statusLabel->hide();

	int primary = QApplication::desktop()->primaryScreen();
	int iwidth = QApplication::desktop()->screen(primary)->width();
	setGeometry(0,0,iwidth/5*2 - 20, 60);

    setTheme();

    update();
}

ResultItem::~ResultItem()
{
    delete ui;
}

void ResultItem::updateIcon(QPixmap& pixmap)
{
    ui->labelAppIcon->setPixmap(pixmap);
    ui->labelAppIcon->setScaledContents(true);
}

void ResultItem::update()
{
    ui->labelTitle->setText(m_result.title);
    ui->labelSubTitle->setText(m_result.subTitle);

    m_uuid = m_result.id;
    updateStatus();
}

void ResultItem::setTheme(QColor mainColorForImage)
{
    Theme* theme = GetThemeSetting()->getSelectTheme();
    if (!theme) return;

    QColor textColor = GetThemeSetting()->resolvedTextColor(mainColorForImage);

    // 副标题颜色比标题略淡
    QColor subTitleColor = textColor;
    subTitleColor.setAlpha(160);

    ui->labelTitle->setStyleSheet(QString("color: %1;").arg(textColor.name()));
    // 副标题使用 180/255 透明度，确保在复杂背景上也有足够对比度
    ui->labelSubTitle->setStyleSheet(QString("color: rgba(%1, %2, %3, 180);")
                                         .arg(textColor.red())
                                         .arg(textColor.green())
                                         .arg(textColor.blue()));

    ui->labelTitle->setFont(GetUiFont(theme->title_font_size, QFont::Bold));
    ui->labelSubTitle->setFont(GetUiFont(theme->subtitle_font_size, QFont::Normal));
    QFont statusFont = ui->labelSubTitle->font();
#ifdef Q_OS_WIN
    statusFont.setWeight(QFont::DemiBold);
#endif
    m_statusLabel->setFont(statusFont);
    m_darkTheme = GetThemeSetting()->isDarkTheme(mainColorForImage);
    updateStatus();
}

void ResultItem::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    layoutStatus();
}

void ResultItem::updateStatus()
{
    // EPM uses its own ExtraData values so the public Result layout stays unchanged.
    QString text;
    QColor color;
    if (m_result.id == EPM_PLUGIN_ID && m_result.action.funcName == "installPlugin")
    {
        if (m_result.extraData == "installed")
        {
            text = tr("已安装");
            color = QColor(m_darkTheme ? "#82dfbd" : "#147957");
        }
        else if (m_result.extraData == "update-available")
        {
            text = tr("有更新");
            color = QColor(m_darkTheme ? "#ffbd80" : "#974807");
        }
        else if (m_result.extraData == "not-installed")
        {
            text = tr("未安装");
            color = QColor(m_darkTheme ? "#ccd2d9" : "#555f6a");
        }
    }

    m_statusLabel->setText(text);
    if (!text.isEmpty())
    {
        m_statusLabel->setStyleSheet(QString(
            "color: %1; background-color: rgba(%2,%3,%4,24); "
            "border: 1px solid rgba(%2,%3,%4,85); border-radius: 10px;")
            .arg(color.name()).arg(color.red()).arg(color.green()).arg(color.blue()));
    }
    m_statusLabel->setVisible(!text.isEmpty());
    layoutStatus();
}

void ResultItem::layoutStatus()
{
    int textWidth = 891;
    if (!m_statusLabel->text().isEmpty())
    {
        const QFontMetrics metrics(m_statusLabel->font());
        const int badgeWidth = qMax(
            qMax(metrics.boundingRect(tr("已安装")).width(),
                 metrics.boundingRect(tr("有更新")).width()),
            metrics.boundingRect(tr("未安装")).width()) + 20;
        const int badgeHeight = qMax(22, metrics.height() + 6);
        const int badgeX = qMax(0, width() - badgeWidth - 12);
        m_statusLabel->setGeometry(badgeX, (height() - badgeHeight) / 2, badgeWidth, badgeHeight);
        textWidth = qMax(0, badgeX - ui->labelTitle->x() - 10);
    }

    ui->labelTitle->resize(textWidth, ui->labelTitle->height());
    ui->labelSubTitle->resize(textWidth, ui->labelSubTitle->height());
    if (!m_statusLabel->text().isEmpty())
    {
        ui->labelTitle->setText(ui->labelTitle->fontMetrics().elidedText(m_result.title, Qt::ElideRight, textWidth));
        ui->labelSubTitle->setText(ui->labelSubTitle->fontMetrics().elidedText(m_result.subTitle, Qt::ElideRight, textWidth));
    }
}
