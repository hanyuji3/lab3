// main.cpp : Qt 간단한 파일 편집기 (새 파일 / 열기 / 저장)
#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QFile>
#include <QTextStream>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Qt 편집기");
    window.resize(600, 400);

    QLineEdit *entry = new QLineEdit;
    entry->setPlaceholderText("파일 이름 (예: test.txt)");
    QPushButton *bnew = new QPushButton("새 파일");
    QPushButton *bopen = new QPushButton("열기");
    QPushButton *bsave = new QPushButton("저장");
    QTextEdit *edit = new QTextEdit;
    QLabel *status = new QLabel("준비");

    QHBoxLayout *top = new QHBoxLayout;
    top->addWidget(entry);
    top->addWidget(bnew);
    top->addWidget(bopen);
    top->addWidget(bsave);

    QVBoxLayout *vbox = new QVBoxLayout(&window);
    vbox->addLayout(top);
    vbox->addWidget(edit);
    vbox->addWidget(status);

    QObject::connect(bnew, &QPushButton::clicked, [=]() {
        edit->clear();
        entry->clear();
        status->setText("새 파일");
    });

    QObject::connect(bopen, &QPushButton::clicked, [=]() {
        QFile file(entry->text());
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            status->setText("열기 실패: " + file.errorString());
            return;
        }
        QTextStream in(&file);
        edit->setPlainText(in.readAll());
        status->setText("열기 완료: " + entry->text());
    });

    QObject::connect(bsave, &QPushButton::clicked, [=]() {
        if (entry->text().isEmpty()) {
            status->setText("파일 이름을 입력하세요");
            return;
        }
        QFile file(entry->text());
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            status->setText("저장 실패: " + file.errorString());
            return;
        }
        QTextStream out(&file);
        out << edit->toPlainText();
        status->setText("저장 완료: " + entry->text());
    });

    window.show();
    return app.exec();
}
