#pragma once

#include <QDialog>

class QLineEdit;
class QSpinBox;

//процесс добавления новой песни
class AddSongDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddSongDialog(QWidget *parent = nullptr);

    QString title() const;
    QString author() const;
    int year() const;

private slots:
    void accept() override;

private:
    QLineEdit *m_titleEdit = nullptr;
    QLineEdit *m_authorEdit = nullptr;
    QSpinBox *m_yearSpinBox = nullptr;
};
