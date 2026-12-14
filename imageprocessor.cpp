#include "imageprocessor.h"
#include "ui_imageprocessor.h"
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QSlider>
#include <QVBoxLayout>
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

    mirrorHorizontalAction = new QAction(QStringLiteral("Mirror Horizontally"), this);
    connect(mirrorHorizontalAction, &QAction::triggered, this, &ImageProcessor::mirrorHorizontal);

    mirrorVerticalAction = new QAction(QStringLiteral("Mirror Vertically"), this);
    connect(mirrorVerticalAction, &QAction::triggered, this, &ImageProcessor::mirrorVertical);

    rotateClockwiseAction = new QAction(QStringLiteral("Rotate 90 Degrees Clockwise"), this);
    connect(rotateClockwiseAction, &QAction::triggered, this, &ImageProcessor::rotateClockwise);

    rotateCounterClockwiseAction = new QAction(QStringLiteral("Rotate 90 Degrees Counterclockwise"), this);
    connect(rotateCounterClockwiseAction, &QAction::triggered, this, &ImageProcessor::rotateCounterClockwise);

    rotateCustomAction = new QAction(QStringLiteral("Rotate by Custom Angle..."), this);
    connect(rotateCustomAction, &QAction::triggered, this, &ImageProcessor::rotateCustom);

};
void ImageProcessor::createMenus()
{
    fileMenu = menuBar()->addMenu(QStringLiteral("File"));
    fileMenu->addAction(openFileAction);
    fileMenu->addAction(exitAction);
    fileMenu->addAction(sizePlus);
    fileMenu->addAction(sizeMinus);

    QMenu *transformMenu = menuBar()->addMenu(QStringLiteral("Transform"));
    transformMenu->addAction(mirrorHorizontalAction);
    transformMenu->addAction(mirrorVerticalAction);
    transformMenu->addSeparator();
    transformMenu->addAction(rotateClockwiseAction);
    transformMenu->addAction(rotateCounterClockwiseAction);
    transformMenu->addAction(rotateCustomAction);
};
void ImageProcessor::createToolbars()
{
    fileTool = addToolBar("File");
    fileTool->addAction(openFileAction);
    fileTool->addAction(sizePlus);
    fileTool->addAction(sizeMinus);
    fileTool->addSeparator();
    fileTool->addAction(mirrorHorizontalAction);
    fileTool->addAction(mirrorVerticalAction);
    fileTool->addAction(rotateClockwiseAction);
    fileTool->addAction(rotateCounterClockwiseAction);
    fileTool->addAction(rotateCustomAction);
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

void ImageProcessor::setTransformedImage(const QImage &transformedImage)
{
    if (transformedImage.isNull()) return;

    original = transformedImage;
    img = original.scaled(original.size() * scaleFactor, Qt::KeepAspectRatio);
    imgWin->setPixmap(QPixmap::fromImage(img));
}

void ImageProcessor::mirrorHorizontal()
{
    if (!original.isNull()) setTransformedImage(original.mirrored(true, false));
}

void ImageProcessor::mirrorVertical()
{
    if (!original.isNull()) setTransformedImage(original.mirrored(false, true));
}

void ImageProcessor::rotateClockwise()
{
    if (original.isNull()) return;

    QTransform transform;
    transform.rotate(90);
    setTransformedImage(original.transformed(transform, Qt::SmoothTransformation));
}

void ImageProcessor::rotateCounterClockwise()
{
    if (original.isNull()) return;

    QTransform transform;
    transform.rotate(-90);
    setTransformedImage(original.transformed(transform, Qt::SmoothTransformation));
}

void ImageProcessor::rotateCustom()
{
    if (original.isNull()) return;

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Rotate Image"));

    auto *layout = new QVBoxLayout(&dialog);
    auto *angleLabel = new QLabel(QStringLiteral("Angle: 0 degrees"), &dialog);
    auto *angleSlider = new QSlider(Qt::Horizontal, &dialog);
    angleSlider->setRange(-180, 180);
    angleSlider->setValue(0);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addWidget(angleLabel);
    layout->addWidget(angleSlider);
    layout->addWidget(buttons);

    connect(angleSlider, &QSlider::valueChanged, &dialog, [this, angleLabel](int angle) {
        angleLabel->setText(QStringLiteral("Angle: %1 degrees").arg(angle));
        QTransform transform;
        transform.rotate(angle);
        const QImage preview = original.transformed(transform, Qt::SmoothTransformation);
        imgWin->setPixmap(QPixmap::fromImage(
            preview.scaled(preview.size() * scaleFactor, Qt::KeepAspectRatio)));
    });
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        imgWin->setPixmap(QPixmap::fromImage(img));
        return;
    }

    QTransform transform;
    transform.rotate(angleSlider->value());
    setTransformedImage(original.transformed(transform, Qt::SmoothTransformation));
}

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
