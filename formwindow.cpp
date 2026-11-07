#include "formwindow.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDebug>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QPushButton>
#include <QResizeEvent>
#include <QSizePolicy>
#include <QVBoxLayout>

FormWindow::FormWindow(QWidget *parent)
    : QWidget(parent)
    , m_name("Имя")
    , m_email("Email")
    , m_age("Возраст")
    , m_country(nullptr)
    , m_description("Описание")
    , m_agree(nullptr)
    , m_rootLayout(nullptr)
    , m_formLayout(nullptr)
    , m_descriptionExpanding(true)
    , m_ageExpanding(false)
{
    setupUi();
    setComfortableMode();
    qDebug() << "[INIT] окно создано; растяните его и смотрите [RESIZE] в логе";
}

FormWindow::~FormWindow() { qDebug() << "[DESTROY] FormWindow"; }

void FormWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Адаптивная форма - QSizePolicy / addStretch / margins"));
    resize(560, 620);

    m_rootLayout = new QVBoxLayout(this);
    auto *title = new QLabel(QStringLiteral("<b>Анкета</b>"), this);
    m_rootLayout->addWidget(title);

    m_formLayout = new QFormLayout();
    m_formLayout->setContentsMargins(0, 0, 0, 0);
    m_formLayout->setSpacing(8);
    m_rootLayout->addLayout(m_formLayout);

    m_name.setHorizontalPolicy(QSizePolicy::Expanding);
    m_name.setVerticalPolicy(QSizePolicy::Fixed);
    m_name.setPlaceholderText("Иван Иванов");
    m_formLayout->addRow(QStringLiteral("&Имя:"), &m_name);

    m_email.setHorizontalPolicy(QSizePolicy::Expanding);
    m_email.setVerticalPolicy(QSizePolicy::Fixed);
    m_email.setPlaceholderText("ivan@example.com");
    m_formLayout->addRow(QStringLiteral("&Email:"), &m_email);

    m_age.setHorizontalPolicy(QSizePolicy::Fixed);
    m_age.setVerticalPolicy(QSizePolicy::Fixed);
    m_age.setPlaceholderText("лет");
    m_age.setValidator(new QIntValidator(0, 130, &m_age));
    auto *ageRow = new QHBoxLayout();
    ageRow->setContentsMargins(0, 0, 0, 0);
    ageRow->addWidget(&m_age);
    ageRow->addStretch();
    m_formLayout->addRow(QStringLiteral("&Возраст:"), ageRow);

    m_country = new QComboBox(this);
    m_country->addItems({"Россия", "Беларусь", "Казахстан", "Другая"});
    m_country->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_formLayout->addRow(QStringLiteral("&Страна:"), m_country);

    m_description.setHorizontalPolicy(QSizePolicy::Expanding);
    m_description.setVerticalPolicy(QSizePolicy::Expanding);
    m_description.setPlaceholderText("Расскажите о себе…");
    m_formLayout->addRow(QStringLiteral("&Описание:"), &m_description);

    m_agree = new QCheckBox(QStringLiteral("Я согласен с условиями"), this);
    m_agree->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_formLayout->addRow(QString(), m_agree);

    m_trackedFields = { &m_name, &m_email, &m_age, m_country, &m_description, m_agree };

    auto *btnLayout = new QHBoxLayout();
    auto *btnCompact = new QPushButton("Компактный", this);
    auto *btnComfort = new QPushButton("Развёрнутый", this);
    auto *btnToggleDesc = new QPushButton("Политика Описания", this);
    auto *btnToggleAge = new QPushButton("Политика Возраста", this);
    auto *btnDumpPolicy = new QPushButton("Дамп политик", this);
    auto *btnDumpSizes = new QPushButton("Дамп размеров", this);

    connect(btnCompact, &QPushButton::clicked, this, &FormWindow::setCompactMode);
    connect(btnComfort, &QPushButton::clicked, this, &FormWindow::setComfortableMode);
    connect(btnToggleDesc, &QPushButton::clicked, this, &FormWindow::toggleDescriptionPolicy);
    connect(btnToggleAge, &QPushButton::clicked, this, &FormWindow::toggleAgePolicy);
    connect(btnDumpPolicy, &QPushButton::clicked, this, &FormWindow::dumpSizePolicies);
    connect(btnDumpSizes, &QPushButton::clicked, this, &FormWindow::dumpSizes);

    btnLayout->addWidget(btnCompact);
    btnLayout->addWidget(btnComfort);
    btnLayout->addWidget(btnToggleDesc);
    btnLayout->addWidget(btnToggleAge);
    btnLayout->addWidget(btnDumpPolicy);
    btnLayout->addWidget(btnDumpSizes);
    btnLayout->addStretch();
    m_rootLayout->addLayout(btnLayout);

    auto *btnBox = new QHBoxLayout();
    auto *btnOk = new QPushButton("OK", this);
    auto *btnCancel = new QPushButton("Отмена", this);
    connect(btnOk, &QPushButton::clicked, this, &FormWindow::onAccept);
    connect(btnCancel, &QPushButton::clicked, this, &FormWindow::onReject);
    btnBox->addStretch();
    btnBox->addWidget(btnOk);
    btnBox->addWidget(btnCancel);
    m_rootLayout->addLayout(btnBox);
}

void FormWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    qDebug() << "[WINDOW RESIZE] ->" << event->size().width() << "x" << event->size().height();
}

void FormWindow::setCompactMode()
{
    m_rootLayout->setContentsMargins(4, 4, 4, 4);
    m_rootLayout->setSpacing(4);
    m_formLayout->setSpacing(4);
    qDebug() << "[MODE] Компактный";
}

void FormWindow::setComfortableMode()
{
    m_rootLayout->setContentsMargins(16, 16, 16, 16);
    m_rootLayout->setSpacing(12);
    m_formLayout->setSpacing(10);
    qDebug() << "[MODE] Развёрнутый";
}

void FormWindow::toggleDescriptionPolicy()
{
    m_descriptionExpanding = !m_descriptionExpanding;
    m_description.setVerticalPolicy(m_descriptionExpanding ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    qDebug() << "[TOGGLE] Описание vert ->" << (m_descriptionExpanding ? "Expanding" : "Fixed");
}

void FormWindow::toggleAgePolicy()
{
    m_ageExpanding = !m_ageExpanding;
    m_age.setHorizontalPolicy(m_ageExpanding ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    qDebug() << "[TOGGLE] Возраст horiz ->" << (m_ageExpanding ? "Expanding" : "Fixed");
}

void FormWindow::dumpSizePolicies()
{
    qDebug() << "--- ДАМП ПОЛИТИК ---";
    for (QWidget *w : m_trackedFields) {
        qDebug() << w->metaObject()->className()
        << "H:" << policyName(w->sizePolicy().horizontalPolicy())
        << "V:" << policyName(w->sizePolicy().verticalPolicy());
    }
}

void FormWindow::dumpSizes()
{
    qDebug() << "--- ДАМП РАЗМЕРОВ ---";
    for (QWidget *w : m_trackedFields) {
        qDebug() << w->metaObject()->className()
        << "size:" << w->width() << "x" << w->height()
        << "sizeHint:" << w->sizeHint().width() << "x" << w->sizeHint().height()
        << "minHint:" << w->minimumSizeHint().width() << "x" << w->minimumSizeHint().height();
    }
}

QString FormWindow::policyName(QSizePolicy::Policy p)
{
    switch (p) {
    case QSizePolicy::Fixed: return "Fixed";
    case QSizePolicy::Minimum: return "Minimum";
    case QSizePolicy::Maximum: return "Maximum";
    case QSizePolicy::Preferred: return "Preferred";
    case QSizePolicy::Expanding: return "Expanding";
    case QSizePolicy::MinimumExpanding: return "MinExpanding";
    case QSizePolicy::Ignored: return "Ignored";
    default: return "Unknown";
    }
}

void FormWindow::onAccept()
{
    qDebug() << "[ACCEPT] Имя:" << m_name.text()
        << "Email:" << m_email.text()
        << "Возраст:" << m_age.text()
        << "Страна:" << m_country->currentText()
        << "Согласие:" << m_agree->isChecked();
}

void FormWindow::onReject()
{
    close();
}