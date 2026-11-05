#ifndef FORMWINDOW_H
#define FORMWINDOW_H

#include <QWidget>
#include <QList>
#include "adaptivefield.h"

class QFormLayout;
class QVBoxLayout;
class QLabel;
class QComboBox;
class QCheckBox;
class QPushButton;

class FormWindow : public QWidget
{
    Q_OBJECT
public:
    explicit FormWindow(QWidget *parent = nullptr);
    ~FormWindow() override;

private slots:
    void setCompactMode();
    void setComfortableMode();

private:
    void setupUi();
    AdaptiveLineEdit m_name;
    AdaptiveLineEdit m_email;
    AdaptiveLineEdit m_age;
    QComboBox *m_country;
    AdaptiveTextEdit m_description;
    QCheckBox *m_agree;
    QVBoxLayout *m_rootLayout;
    QFormLayout *m_formLayout;
    QList<QWidget*> m_trackedFields;
    bool m_descriptionExpanding;
    bool m_ageExpanding;
};

#endif // FORMWINDOW_H