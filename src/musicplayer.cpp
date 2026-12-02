#include <QTimer>
#include <QCursor>
#include <QLayout>
#include <QListWidget>
#include <QMenu>
#include <string>
#include "musicplayer.h"
#include "adapter.h"
#include "widgets.h"
#include "utils.h"
#include "./ui_musicplayer.h"
#include "./ui_listitem.h"

MusicPlayer::MusicPlayer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MusicPlayer)
{
    // 初始化兼容层
    adapter = new Adapter;
    // 初始化ui
    ui->setupUi(this);
    // 初始话导入/编辑窗口
    ie_window = new IEWindow(this);
    // 初始化计时器
    mastertimer = new QTimer(this);
    connect(mastertimer, &QTimer::timeout, this, &MusicPlayer::onMasterTick);
    mastertimer->start(30); // 30ms触发一次

    // 设置page2的表头（不知道为什么写在ui里会崩溃?!）
    QTableWidgetItem *headerItem = ui->tableWidget->horizontalHeaderItem(4);
    headerItem->setIcon(QIcon(":/image/love_checked.png"));
    headerItem->setTextAlignment(Qt::AlignCenter);
    headerItem = ui->tableWidget->horizontalHeaderItem(5);
    headerItem->setIcon(QIcon(":/image/head_more.png"));
    headerItem->setTextAlignment(Qt::AlignCenter);
    // 设置歌曲列自动stretch
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);
    // 固定两个按钮列的宽度
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(4,QHeaderView::Fixed);
    ui->tableWidget->horizontalHeader()->resizeSection(4,40);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(5,QHeaderView::Fixed);
    ui->tableWidget->horizontalHeader()->resizeSection(5,40);

    // 设置搜索框放大镜
    QIcon searchIcon(":/image/search.png");
    ui->SearchEdit->addAction(searchIcon, QLineEdit::LeadingPosition);

    // 绑定信号和槽
    connect(adapter, &Adapter::songChanged,this,&MusicPlayer::updateSongInfo);                                          //换歌时更新歌曲info
    connect(adapter, &Adapter::playingChanged, this,&MusicPlayer::updatePlayingInfo);                                   //播放暂停时换图标
    connect(adapter, &Adapter::playingChanged, ui->LabelSong,&AlbumLabel::setIsrun);                                    //播放暂停时更新唱片转动情况
    connect(adapter, &Adapter::songListChanged, this, &MusicPlayer::updateSongListInfo);                                //切换歌单时刷新
    connect(adapter, &Adapter::libraryChanged, this, &MusicPlayer::updateLibraryInfo);                                  //音乐库发生单时刷新
    connect(ui->BtnNextSong, &QPushButton::clicked, adapter, &Adapter::nextMusic);                                      //下一首歌
    connect(ui->BtnLastSong, &QPushButton::clicked, adapter, &Adapter::lastMusic);                                      //上一首歌
    connect(ui->WigetSongList->model(),&QAbstractItemModel::rowsMoved,this,&MusicPlayer::saveSongList);                 //更改歌单顺序
    connect(ui->WigetSongList, &QListWidget::customContextMenuRequested, this, &MusicPlayer::onListWidgetContextMenu);  //歌单右键菜单
    connect(ie_window, &IEWindow::songImported, adapter, &Adapter::ieSong);                                             //导入/编辑歌曲窗口

    // 所有页面刷新
    adapter->adapterSetup();
}

MusicPlayer::~MusicPlayer()
{
    delete ui;
    delete adapter;
}

// 切换界面
void MusicPlayer::on_BtnMainPage_clicked()
{
    ui->WidgetPage->setCurrentIndex(0);
}
void MusicPlayer::on_BtnLibraryPage_clicked()
{
    ui->WidgetPage->setCurrentIndex(1);
}
void MusicPlayer::on_BtnSettingPage_clicked()
{
    ui->WidgetPage->setCurrentIndex(2);
}

// 播放按钮点击槽
void MusicPlayer::on_BtnPlay_clicked()
{
    adapter->setPlaying(!adapter->getIsPlaying());
}
// 进度条拖拽槽
void MusicPlayer::on_Progress_sliderReleased()
{
    adapter->setCurrentPlayingTime(ui->Progress->value());
}
// 喜欢按钮
void MusicPlayer::on_BtnLike_clicked(bool checked)
{
    adapter->setLove(adapter->getCurrentSong().id, checked);
}

// 更新歌曲信息槽
void MusicPlayer::updateSongInfo()
{
    Song n = adapter->getCurrentSong();
    // 更新封面
    QPixmap unrounded_small_cover = getCoverByAddress(n.cover.c_str(),ui->LabelSongCover->size());
    QPixmap unrounded_big_cover = getCoverByAddress(n.cover.c_str(),ui->LabelSong->size());
    ui->LabelSongCover->setPixmap(createRoundedPixmap(unrounded_small_cover,8));
    ui->LabelSong->setImg(createRoundedPixmap(unrounded_big_cover,100));
    // 更新名称
    ui->LabelSongName->setText(n.name.c_str());
    ui->LabelCenterSongName->setText(n.name.c_str());
    ui->LabelSonger->setText(n.songer.c_str());
    // 更新喜欢与否
    ui->BtnLike->setChecked(n.love);
    // 更新时长
    ui->LabelTotalTime->setText(MsToMMSS(n.duration));
    ui->LabelCurrentTme->setText(MsToMMSS(adapter->getCurrentPlayingTime()));
    ui->Progress->setRange(0, n.duration);
    ui->Progress->setValue(adapter->getCurrentPlayingTime());
}

// 更新播放暂停 更新按钮图标
void MusicPlayer::updatePlayingInfo(bool is_playing)
{
    static QIcon icon_pause = recolorStyleIcon(QStyle::SP_MediaPause, Qt::white);
    static QIcon icon_play = recolorStyleIcon(QStyle::SP_MediaPlay, Qt::white);
    if(is_playing)
    {
        ui->BtnPlay->setIcon(icon_pause);
    }
    else
    {
        ui->BtnPlay->setIcon(icon_play);
    }
}

// 更新歌单
void MusicPlayer::updateSongListInfo()
{
    // 清理之前数据
    ui->WigetSongList->clear();
    for(const auto &x:adapter->getSongList())
    {
        QWidget *item = new QWidget();
        Ui::ListItem item_ui;
        item_ui.setupUi(item);

        // 加载封面
        QPixmap cover = getCoverByAddress(x.cover.c_str(), item_ui.SongIcon->size());
        // 设置封面，圆角4px
        item_ui.SongIcon->setPixmap(createRoundedPixmap(cover,4));
        item_ui.Songname->setText(x.name.c_str());
        item_ui.Songer->setText(x.songer.c_str());
        item_ui.Druation->setText(MsToMMSS(x.duration));

        // 插入列表
        QListWidgetItem *i = new QListWidgetItem(ui->WigetSongList);
        i->setData(Qt::UserRole,x.id.c_str());        // 存储歌曲的id
        i->setSizeHint(item->size());
        ui->WigetSongList->addItem(i);
        ui->WigetSongList->setItemWidget(i,item);
    }
}
// 更新音乐库
void MusicPlayer::updateLibraryInfo()
{
    ui->tableWidget->setUpdatesEnabled(false);
    // 清理之前数据
    ui->tableWidget->setRowCount(0);
    std::string searchContent = ui->SearchEdit->text().toStdString();
    for (const auto &x: adapter->getSongLibrary(searchContent)) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(x.name.c_str()));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(x.songer.c_str()));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(x.album.c_str()));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(MsToMMSS(x.duration)));
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(QIcon(x.love?":/image/love_checked.png":":/image/love_unchecked.png"),""));
        ui->tableWidget->setItem(row, 5, new QTableWidgetItem(QIcon(":/image/item_more.png"),""));
        ui->tableWidget->item(row, 5)->setData(Qt::UserRole,x.id.c_str());
    }
    ui->tableWidget->setUpdatesEnabled(true);
}

// 每帧更新
void MusicPlayer::onMasterTick()
{
    static int ticks = 0;
    ticks++;
    // 高频更新
    {
        // 唱片旋转
        ui->LabelSong->updateAngle();
        ui->LabelSong->update();
    }

    // 中频更新
    if(ticks % 5 == 0)
    {
        // 更新播放时间
        adapter->playerUpdate();
        ui->LabelCurrentTme->setText(MsToMMSS(adapter->getCurrentPlayingTime()));
    }
    // 低频更新
    if(ticks % 30 == 0)
    {
        // 歌曲进度条更新
        if(!ui->Progress->isSliderDown())
            ui->Progress->setValue(adapter->getCurrentPlayingTime());
    }
    if(ticks > 30)
        ticks -= 30;
}

// 弹出音量更新窗口
void MusicPlayer::on_BtnVoice_clicked()
{
    static QSlider *volumeController;
    if(!volumeController)
    {
        volumeController = new QSlider(this);
        volumeController->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint|Qt::NoDropShadowWindowHint);
        volumeController->setAttribute(Qt::WA_TranslucentBackground);
        volumeController->setStyleSheet("background-color: rgb(226, 216, 208); border: 3px solid #CCCCCC; border-radius: 5px;");
        volumeController->setValue(adapter->getVolume());
        connect(volumeController, &QSlider::valueChanged, adapter, &Adapter::changeVolume);
        qDebug() << "create a window";
    }
    if(!volumeController->isVisible())
    {
        QPoint BtnPoint = ui->BtnVoice->mapToGlobal(QPoint(0,0));
        int x = BtnPoint.x() + 10;
        int y = BtnPoint.y() - 100;
        volumeController->move(x,y);
        volumeController->show();
    }
    else
    {
        volumeController->close();
    }
    // static VolumePopup* volumeController;
    // if(!volumeController)
    // {
    //     volumeController = new VolumePopup(this);
    //     volumeController->getSlider()->setValue(adapter->getVolume());
    //     connect(volumeController->getSlider(), &QSlider::valueChanged, adapter, &Adapter::changeVolume);
    //     qDebug() << "create a window";
    // }
    // if(!volumeController->isVisible())
    // {
    //     QPoint BtnPoint = ui->BtnVoice->mapToGlobal(QPoint(0,0));
    //     int x = BtnPoint.x() + 10;
    //     int y = BtnPoint.y() - 170;
    //     volumeController->move(x,y);
    //     volumeController->show();
    // }
    // else
    // {
    //     volumeController->close();
    // }
}
// 弹出导入歌曲窗口
void MusicPlayer::on_BtnImport_clicked()
{
    // importwindow
    ie_window->reset();
}

void MusicPlayer::on_SearchEdit_returnPressed()
{
    emit adapter->libraryChanged();
}

void MusicPlayer::on_WigetSongList_itemDoubleClicked(QListWidgetItem *item)
{
    adapter->changeSongById(item->data(Qt::UserRole).toString().toStdString());
}

void MusicPlayer::saveSongList()
{

    std::vector<std::string> id_list;
    for(int i = 0;i < ui->WigetSongList->count(); i++)
    {
        id_list.push_back(ui->WigetSongList->item(i)->data(Qt::UserRole).toString().toStdString());
    }
    adapter->saveSongList(id_list);
}

void MusicPlayer::on_tableWidget_cellClicked(int row, int column)
{
    std::string id = ui->tableWidget->item(row,5)->data(Qt::UserRole).toString().toStdString();
    if(column == 5)
    {
        QMenu menu(this);
        QAction *actAdd  = menu.addAction("添加至歌单");
        QAction *actEdit = menu.addAction("编辑信息");
        QAction *actDel  = menu.addAction("删除歌曲");
        QAction *chosen = menu.exec(QCursor::pos());

        if(chosen == actAdd)
        {
            adapter->addSongToList(id);
        }
        else if(chosen == actEdit)
        {
            ie_window->setSong(adapter->getSongById(id));
        }
        else if(chosen == actDel)
        {
            adapter->deleteSongById(id);
        }
    }
    else if(column == 4)
    {
        adapter->setLove(id,!adapter->getSongById(id).love);
    }
}

void MusicPlayer::onListWidgetContextMenu(const QPoint &pos)
{
    QListWidgetItem *item = ui->WigetSongList->itemAt(pos);
    if(!item)
        return;   // 空白处右键不弹菜单

    QMenu menu(this);
    QAction *actRemove = menu.addAction("从歌单中移除");
    if(menu.exec(ui->WigetSongList->mapToGlobal(pos)) == actRemove)
    {
        adapter->deleteSongFromList(item->data(Qt::UserRole).toString().toStdString());
    }
}