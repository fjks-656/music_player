#ifndef WIDGETS_H
#define WIDGETS_H

#include <QLabel>
#include <QWidget>
#include <QSlider>
#include <QPaintEvent>
#include <QPainter>
#include <QEvent>
#include <QFileDialog>
#include <QDir>
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QMessageBox>
#include <QPixmap>
#include "adapter.h"
#include "utils.h"
// 导入ui文件
#include "ui_iewindow.h"
#include "ui_volumepopup.h"

// ==================== AlbumLabel：旋转唱片 ====================

#define ROLATION_SPEED 0.5

class AlbumLabel : public QLabel
{
    Q_OBJECT
public:
    explicit AlbumLabel(QWidget *parent=nullptr) : QLabel(parent){}

    void setImg(QPixmap i)
    {
        img = i;
    }
    void updateAngle()
    {
        if(is_run)
        {
            currentAngle+=ROLATION_SPEED;
            if(currentAngle >= 360)
            {
                currentAngle-= 360;
            }
        }
    }
    void setIsrun(bool isrun)
    {
        is_run = isrun;
    }
protected:
    void paintEvent(QPaintEvent *event) override{
        // 重写paintEvent,用于唱片旋转
        QPainter painter(this);
        //开启抗锯齿，让旋转后的图片边缘更平滑
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);

        // 将坐标系原点移动到图片旋转的中心点
        painter.translate(width() / 2.0, height() / 2.0);

        // 旋转坐标系
        painter.rotate(currentAngle);

        // 绘制图片
        // 因为原点已经移到了中心，所以绘制坐标要减去图片宽高的一半，让图片居中
        painter.drawPixmap(-img.width() / 2, -img.height() / 2, img);
    }
private:
    double currentAngle = 0; // 唱片的旋转角度
    QPixmap img;
    bool is_run = false;
};

// ==================== IEWindow：导入/编辑歌曲窗口 ====================

class IEWindow : public QWidget
{
    Q_OBJECT
public:
    explicit IEWindow(QWidget *parent = nullptr)
        : QWidget(parent)
        , ui(new Ui::IEWindow)
    {
        ui->setupUi(this);
        setWindowFlags(Qt::Tool|Qt::FramelessWindowHint);
        id = "";
        // 默认封面
        ui->CoverPreveiw->setPixmap(QPixmap(":/image/default_cover.png").scaled(ui->CoverPreveiw->size()));
    }
    ~IEWindow() override
    {
        delete ui;
    }
    void setSong(Song s)
    {
        id = s.id;
        ui->Title->setText("编辑音乐");
        ui->BtnImport->setText("编辑歌曲");
        ui->SongerEdit->setText(s.songer.c_str());
        ui->AlbumEdit->setText(s.album.c_str());
        ui->CoverPreveiw->setPixmap(getCoverByAddress(s.cover.c_str(), ui->CoverPreveiw->size()));
        ui->FileAdress->setText(s.file.c_str());
        ui->CoverAdress->setText(s.cover.c_str());
        move(700,300);
        show();
    }
    void reset()
    {
        // 重设ui
        ui->Title->setText("导入音乐");
        ui->BtnImport->setText("导入音乐");
        ui->FileAdress->clear();
        ui->CoverAdress->clear();
        ui->SongerEdit->clear();
        ui->AlbumEdit->clear();
        // 清空id
        id="";
        // 默认封面
        ui->CoverPreveiw->setPixmap(getCoverByAddress("default",ui->CoverPreveiw->size()));
        move(700,300);
        show();
    }
private slots:
    void on_BtnFile_clicked()
    {
        qDebug() << "open a filewindow";
        QString filePath = QFileDialog::getOpenFileName(
            this,
            tr("选择歌曲文件"),
            QDir::homePath(),
            tr("WAV音频 (*.wav);;所有文件 (*)")
            );
        if (!filePath.isEmpty()) {
            ui->FileAdress->setText(filePath);
            // todo 自动填充
        }
    }
    void on_BtnCover_clicked()
    {
        qDebug() << "open a coverwindow";
        QString filePath = QFileDialog::getOpenFileName(
            this,
            tr("选择封面文件"),
            QDir::homePath(),
            tr("图片 (*.png);;所有文件 (*)")
            );
        if (!filePath.isEmpty()) {
            ui->CoverAdress->setText(filePath);

            ui->CoverPreveiw->setPixmap(getCoverByAddress(filePath,ui->CoverPreveiw->size()));
        }
    }

    void on_BtnImport_clicked()
    {
        QFileInfo file(ui->FileAdress->text());
        QFileInfo cover(ui->CoverAdress->text());
        if(!QFileInfo::exists(ui->FileAdress->text()))
        {
            QMessageBox::critical(this, "错误", "歌曲文件不存在!");
            return;
        }
        if(!QFileInfo::exists(ui->CoverAdress->text()))
        {
            QMessageBox::warning(this, "警告", "封面文件不存在,已替换为默认封面!");
            cover = QFileInfo(":/image/default_cover.png");
        }
        Song s;
        s.id = id;
        s.name = file.completeBaseName().toStdString();
        s.file = file.filePath().toStdString();
        s.cover = cover.filePath().toStdString();
        s.songer = ui->SongerEdit->text().toStdString();
        s.album = ui->AlbumEdit->text().toStdString();
        s.duration = -1;
        emit songImported(s);
        close();
    }
    void on_BtnExit_clicked()
    {
        close();
    }

signals:
    // 回传歌曲信息信号
    void songImported(Song s);

private:
    Ui::IEWindow *ui;
    std::string id;
};

// ==================== VolumePopup：音量弹窗 ====================

class VolumePopup : public QWidget
{
    Q_OBJECT
public:
    explicit VolumePopup(QWidget *parent = nullptr)
        : QWidget(parent)
        , ui(new Ui::VolumePopup)
    {
        ui->setupUi(this);
        setWindowFlags(Qt::Tool | Qt::FramelessWindowHint|Qt::NoDropShadowWindowHint);
        setAttribute(Qt::WA_TranslucentBackground);
        setStyleSheet("background-color: #FFFFFF; border: 2px solid #CCCCCC; border-radius: 5px;");
    }
    ~VolumePopup() override
    {
        delete ui;
    }
    QSlider* getSlider(){
        return ui->sliderVolume;
    }
protected:
private:
    Ui::VolumePopup *ui;
};

#endif // WIDGETS_H