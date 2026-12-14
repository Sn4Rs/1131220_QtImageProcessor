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
#include <QTransform>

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
    void mirrorHorizontal();
    void mirrorVertical();
    void rotateClockwise();
    void rotateCounterClockwise();
    void rotateCustom();
private:
    void setTransformedImage(const QImage &transformedImage);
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
    QAction     *mirrorHorizontalAction;
    QAction     *mirrorVerticalAction;
    QAction     *rotateClockwiseAction;
    QAction     *rotateCounterClockwiseAction;
    QAction     *rotateCustomAction;
    QLabel      *imgWin;
    QString     *fileName;
    QHBoxLayout *mainlay;
    qreal       scaleFactor;
};
#endif // IMAGEPROCESSOR_H
