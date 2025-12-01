#include "imageprocessor.h"
#include "ui_imageprocessor.h"
#include <QFileDialog>
#include <Qdebug>

ImageProcessor::ImageProcessor(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ImageProcessor)
    , scaleFactor(1.0)
{
    ui->setupUi(this);
    setWindowTitle(QStringLiteral("IMGProcessor"));
    central = new QWidget();
    mainlay = new QHBoxLayout(central);
    imgWin = new QLabel();
    QPixmap *initPixmap = new QPixmap(300,200);
    initPixmap->fill(QColor(255,225,225));
    imgWin->resize(300,200);
    imgWin->setPixmap(*initPixmap);
    imgWin->setScaledContents(true);

    mainlay->addWidget(imgWin);
    setCentralWidget(central);
    createActions();
    createMenus();
    createToolbars();

}

ImageProcessor::~ImageProcessor()
{
    delete ui;
}

void ImageProcessor::createActions()
{
    openFileAction = new QAction(QStringLiteral("Open"));
    openFileAction->setShortcut(tr("ctrl+O"));
    openFileAction->setStatusTip(QStringLiteral("Opens img file"));
    connect(openFileAction,SIGNAL(triggered(bool)),this,SLOT(showOpenFile()));

    exitAction = new QAction(QStringLiteral("Close"));
    exitAction->setShortcut(tr("ctrl+Q"));
    exitAction->setStatusTip(QStringLiteral("Exit App"));
    connect(exitAction,SIGNAL(triggered(bool)),this,SLOT(close()));

    sizePlus = new QAction(QStringLiteral("Size+ (ctrl+ ']' )"));
    sizePlus->setStatusTip(QStringLiteral("Increase Size by 0.5x, creates new window"));
    sizePlus->setShortcut(tr("ctrl+]"));
    connect(sizePlus,&QAction::triggered,this,&ImageProcessor::enlargeImg);

    sizeMinus = new QAction(QStringLiteral("Size- (ctrl+ '[' )"));
    sizeMinus->setStatusTip(QStringLiteral("Decrease Size by 0.5x, crates new window"));
    sizeMinus->setShortcut(tr("ctrl+["));
    connect(sizeMinus,&QAction::triggered,this,&ImageProcessor::shrinkImg);


};
void ImageProcessor::createMenus()
{
    fileMenu = menuBar()->addMenu(QStringLiteral("File"));
    fileMenu->addAction(openFileAction);
    fileMenu->addAction(exitAction);
    fileMenu->addAction(sizePlus);
    fileMenu->addAction(sizeMinus);
};
void ImageProcessor::createToolbars()
{
    fileTool = addToolBar("File");
    fileTool->addAction(openFileAction);
    fileTool->addAction(sizePlus);
    fileTool->addAction(sizeMinus);
};
void ImageProcessor::loadFile(QString filename)
{
    qDebug()<<QString("file name %1").arg(filename);
    QByteArray ba=filename.toLatin1();
    printf("FN: %s\n",(char*)ba.data());
    if(original.load(filename)){
        img = original;
        scaleFactor=1.0;
        imgWin->setPixmap(QPixmap::fromImage(img));
    }
};
void ImageProcessor::showOpenFile()
{
    qDebug()<<"Opening File";
    QString filename=QFileDialog::getOpenFileName(this,
                                QStringLiteral("Open File"),tr(".")
                                ,"All Files(*.*);;jpg(*.jpg);;png(*.png);;bmp(*.bmp)");
    if(!filename.isEmpty())
    {
        if (img.isNull()) loadFile(filename);
        else{
            ImageProcessor *newImg = new ImageProcessor();
            newImg->show();
            newImg->loadFile(filename);
        }
    }

};

void ImageProcessor::enlargeImg()
{
    qDebug()<<"Enlarging Image";
    if(scaleFactor < 50)scaleFactor +=0.5;
    qDebug() << "Scale Factor: " << scaleFactor;
    img = original.scaled(original.size() * scaleFactor,Qt::KeepAspectRatio);
    ImageProcessor *newImg = new ImageProcessor();
    newImg->show();
    newImg->imgWin->setPixmap(QPixmap::fromImage(img));

}
void ImageProcessor::shrinkImg()
{
    qDebug() << "Shrinking Image";
    if(!original.isNull())
    {
        if(scaleFactor > 0.5) scaleFactor -=0.5;
        qDebug() << "Scale Factor: " << scaleFactor;
        img = original.scaled(original.size() * scaleFactor,Qt::KeepAspectRatio);
        ImageProcessor *newImg = new ImageProcessor();
        newImg->show();
        newImg->imgWin->setPixmap(QPixmap::fromImage(img));

        /*int newH = img.height();
        int newW = img.width();
        this->resize(newW,newH);
        qDebug() << "New Height: " << newH << "New Width: " << newW;*/
    }
    else qDebug() << "No Image Loaded";
}
