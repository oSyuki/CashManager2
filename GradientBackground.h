#ifndef GRADIENTBACKGROUND_H
#define GRADIENTBACKGROUND_H

#include <QWidget>

class GradientBackground : public QWidget {
    Q_OBJECT

public:
    explicit GradientBackground(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif