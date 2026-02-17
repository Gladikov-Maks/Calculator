#include <QApplication>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <cmath>

class Calculator : public QWidget {
    Q_OBJECT

public:
    Calculator(QWidget *parent = nullptr) : QWidget(parent) {
        QVBoxLayout *layout = new QVBoxLayout(this);

        num1Input = new QLineEdit(this);
        num2Input = new QLineEdit(this);
        resultLabel = new QLabel("Результат: ", this);

        QPushButton *addButton = new QPushButton("Сложить", this);
        QPushButton *subtractButton = new QPushButton("Вычесть", this);
        QPushButton *multiplyButton = new QPushButton("Умножить", this);
        QPushButton *divideButton = new QPushButton("Разделить", this);

        layout->addWidget(num1Input);
        layout->addWidget(num2Input);
        layout->addWidget(addButton);
        layout->addWidget(subtractButton);
        layout->addWidget(multiplyButton);
        layout->addWidget(divideButton);
        layout->addWidget(resultLabel);

        connect(addButton, &QPushButton::clicked, this, &Calculator::add);
        connect(subtractButton, &QPushButton::clicked, this, &Calculator::subtract);
        connect(multiplyButton, &QPushButton::clicked, this, &Calculator::multiply);
        connect(divideButton, &QPushButton::clicked, this, &Calculator::divide);
    }

private slots:
    void add() {
        performOperation([](double a, double b) { return a + b; });
    }

    void subtract() {
        performOperation([](double a, double b) { return a - b; });
    }

    void multiply() {
        performOperation([](double a, double b) { return a * b; });
    }

    void divide() {
        performOperation([](double a, double b) { return a / b; });
    }

private:
    QLineEdit *num1Input;
    QLineEdit *num2Input;
    QLabel *resultLabel;

    void performOperation(const std::function<double(double, double)> &operation) {
        bool ok1, ok2;
        double num1 = num1Input->text().toDouble(&ok1);
        double num2 = num2Input->text().toDouble(&ok2);

        if (!ok1 || !ok2) {
            QMessageBox::warning(this, "Ошибка", "Пожалуйста, введите корректные числа.");
            return;
        }


        double result = operation(num1, num2);
        if (isinf(result)) {
            QMessageBox::warning(this, "Ошибка", "Действие не определено!");
            return;
        }
        resultLabel->setText("Результат: " + QString::number(result));
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    Calculator calculator;
    calculator.setWindowTitle("Калькулятор");
    calculator.resize(300, 200);
    calculator.show();
    return app.exec();
}

#include "main.moc"