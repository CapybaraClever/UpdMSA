#include "presentation/AddSongDialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

AddSongDialog::AddSongDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Добавить песню"));

    m_titleEdit = new QLineEdit(this);
    m_titleEdit->setPlaceholderText(tr("Введите название"));

    m_authorEdit = new QLineEdit(this);
    m_authorEdit->setPlaceholderText(tr("Введите автора"));

    m_yearSpinBox = new QSpinBox(this);
    m_yearSpinBox->setRange(1000, 2100);
    m_yearSpinBox->setValue(2000);

    auto *formLayout = new QFormLayout;
    formLayout->addRow(tr("Название:"), m_titleEdit);
    formLayout->addRow(tr("Автор:"), m_authorEdit);
    formLayout->addRow(tr("Год:"), m_yearSpinBox);

    auto *buttonBox = new QHBoxLayout;
    auto *okButton = new QPushButton(tr("ОК"), this);
    auto *cancelButton = new QPushButton(tr("Отмена"), this);
    buttonBox->addStretch();
    buttonBox->addWidget(okButton);
    buttonBox->addWidget(cancelButton);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonBox);

    connect(okButton, &QPushButton::clicked, this, &AddSongDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &AddSongDialog::reject);

    m_titleEdit->setFocus();
}

QString AddSongDialog::title() const
{
    return m_titleEdit->text().trimmed();
}

QString AddSongDialog::author() const
{
    return m_authorEdit->text().trimmed();
}

int AddSongDialog::year() const
{
    return m_yearSpinBox->value();
}

void AddSongDialog::accept()
{
    if (title().isEmpty() || author().isEmpty()) {
        QMessageBox::warning(
            this,
            tr("Ошибка ввода"),
            tr("Поля «Название» и «Автор» не должны быть пустыми."));
        return;
    }

    QDialog::accept();
}
