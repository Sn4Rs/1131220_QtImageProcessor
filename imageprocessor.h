#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QMainWindow>
#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QLabel>
#include <QImage>
#include <QPixmap>
#include <QHBoxLayout>
#include <QToolBar>

QT_BEGIN_NAMESPACE
namespace Ui {
class ImageProcessor;
}
QT_END_NAMESPACE

class ImageProcessor : public QMainWindow
{
    Q_OBJECT

public:
    ImageProcessor(QWidget *parent = nullptr);
    ~ImageProcessor();
    void createActions();
    void createMenus();
    void createToolbars();
    void loadFile(QString);
    void enlargeImg();
    void shrinkImg();
private slots:
    void showOpenFile();
private:
    Ui::ImageProcessor *ui;
    QWidget     *central;
    QMenu       *fileMenu;
    QToolBar    *fileTool;
    QImage      img;
    QImage      original;
    QAction     *openFileAction;
    QAction     *exitAction;
    QAction     *sizePlus;
    QAction     *sizeMinus;
    QLabel      *imgWin;
    QString     *fileName;
    QHBoxLayout *mainlay;
    qreal       scaleFactor;
};
#endif // IMAGEPROCESSOR_H
