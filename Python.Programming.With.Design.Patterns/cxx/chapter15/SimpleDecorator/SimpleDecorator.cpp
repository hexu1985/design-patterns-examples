// Decorator demo using Qt widgets
// Hovering over top two buttons converts them from
// flat to raised until the mouse exits
#include <QApplication>
#include <QPushButton>
#include <QWidget>
#include <QVBoxLayout>



// Derived QPushButton intercepts mouse entry and changes
// the decoration of the button from flat to raised
class Decorator : public QPushButton
{
public:
    explicit Decorator(QWidget *master, const QString &text = QString())
        : QPushButton(text, master)
    {
        setFlat(true);
    }

protected:
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    void enterEvent(QEnterEvent *evt) override
#else
    void enterEvent(QEvent *evt) override
#endif
    {
        Q_UNUSED(evt);
        on_enter();
    }

    void leaveEvent(QEvent *evt) override
    {
        Q_UNUSED(evt);
        on_leave();
    }

private:
    void on_enter()
    {
        setFlat(false);
    }

    void on_leave()
    {
        setFlat(true);
    }
};

class CButton : public Decorator
{
public:
    explicit CButton(QWidget *master)
        : Decorator(master, "C Button")
    {
    }
};

class DButton : public Decorator
{
public:
    explicit DButton(QWidget *master)
        : Decorator(master, "D Button")
    {
    }
};

// creates the user interface
class Builder
{
public:
    void build()
    {
        root = new QWidget();
        root->resize(200, 100);
        root->setWindowTitle("Qt buttons");

        // create two decorated buttons and one normal one
        cbut = new CButton(root);
        dbut = new DButton(root);
        qbut = new QPushButton("Quit", root);

        QObject::connect(qbut, &QPushButton::clicked, &QApplication::quit);

        auto *layout = new QVBoxLayout(root);
        layout->addWidget(cbut, 0, Qt::AlignHCenter);
        layout->addWidget(dbut, 0, Qt::AlignHCenter);
        layout->addWidget(qbut, 0, Qt::AlignHCenter);
        // pady=3 equivalent
        layout->setContentsMargins(9, 9, 9, 9);
        layout->setSpacing(6);

        root->show();
    }

    QWidget *root = nullptr;
    CButton *cbut = nullptr;
    DButton *dbut = nullptr;
    QPushButton *qbut = nullptr;
};

//----------------------------------
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Builder().build();
    return app.exec();
}
