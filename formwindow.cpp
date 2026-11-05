#include "formwindow.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDebug>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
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
}

FormWindow::~FormWindow() {}

void FormWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Адаптивная форма"));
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
    m_formLayout->addRow(QStringLiteral("&Имя:"), &m_name);

    m_email.setHorizontalPolicy(QSizePolicy::Expanding);
    m_email.setVerticalPolicy(QSizePolicy::Fixed);
    m_formLayout->addRow(QStringLiteral("&Email:"), &m_email);

    m_age.setHorizontalPolicy(QSizePolicy::Fixed);
    m_age.setVerticalPolicy(QSizePolicy::Fixed);
    auto *ageRow = new QHBoxLayout();
    ageRow->addWidget(&m_age);
    ageRow->addStretch();
    m_formLayout->addRow(QStringLiteral("&Возраст:"), ageRow);

    m_country = new QComboBox(this);
    m_country->addItems({"Россия", "Беларусь", "Казахстан", "Другая"});
    m_formLayout->addRow(QStringLiteral("&Страна:"), m_country);

    m_description.setHorizontalPolicy(QSizePolicy::Expanding);
    m_description.setVerticalPolicy(QSizePolicy::Expanding);
    m_formLayout->addRow(QStringLiteral("&Описание:"), &m_description);

    m_agree = new QCheckBox(QStringLiteral("Я согласен"), this);
    m_formLayout->addRow(QString(), m_agree);

    m_trackedFields = { &m_name, &m_email, &m_age, m_country, &m_description, m_agree };
}

void FormWindow::setCompactMode()
{
    m_rootLayout->setContentsMargins(4, 4, 4, 4);
    m_rootLayout->setSpacing(4);
}

void FormWindow::setComfortableMode()
{
    m_rootLayout->setContentsMargins(16, 16, 16, 16);
    m_rootLayout->setSpacing(12);
}