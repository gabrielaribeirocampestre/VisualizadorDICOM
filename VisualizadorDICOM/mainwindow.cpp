#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QImage>

// DCMTK
#include <dcmtk/dcmimgle/dcmimage.h>
#include <dcmtk/dcmdata/dctk.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Selecionar DICOM",
        "",
        "DICOM Files (*.dcm);;All Files (*.*)"
        );

    if (fileName.isEmpty())
        return;

    DicomImage image(fileName.toStdString().c_str());

    if (image.getStatus() != EIS_Normal) {
        QMessageBox::critical(this, "Erro", "Arquivo DICOM inválido ou corrompido.");
        return;
    }

    // Ajuste automático de Window Level (Brilho/Contraste)
    image.setMinMaxWindow();

    // Pega pixels em escala de cinza 8-bit
    const auto *pixelData = reinterpret_cast<const uint8_t*>(image.getOutputData(8));
    if (!pixelData) {
        QMessageBox::critical(this, "Erro", "Não foi possível obter os pixels da imagem (8-bit).");
        return;
    }

    QImage imgQt(
        pixelData,
        (int)image.getWidth(),
        (int)image.getHeight(),
        QImage::Format_Grayscale8
        );

    // IMPORTANTE: copia os dados para não depender do buffer interno do DCMTK
    imgQt = imgQt.copy();

    ui->label->setPixmap(
        QPixmap::fromImage(imgQt).scaled(
            ui->label->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );
    ui->label->setText("");
}
