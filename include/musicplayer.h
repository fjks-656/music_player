#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include "adapter.h"
#include <QWidget>
#include <QListWidgetItem>
#include <QTableWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class MusicPlayer;
}
QT_END_NAMESPACE

class IEWindow;

class MusicPlayer : public QWidget
{
    Q_OBJECT

public:
    explicit MusicPlayer(QWidget *parent = nullptr);
    ~MusicPlayer() override;

private slots:
    void on_BtnMainPage_clicked();
    void on_BtnLibraryPage_clicked();
    void on_BtnSettingPage_clicked();

    void on_BtnPlay_clicked();
    void on_BtnVoice_clicked();

    // 换歌时更新显示在屏幕上的信息
    void updateSongInfo();

    // 播放和暂停切换时更新按钮图标
    void updatePlayingInfo(bool is_playing);

    // 歌单切换时刷新歌单
    void updateSongListInfo();

    // 歌单切换时刷新歌单
    void updateLibraryInfo();

    // 每帧刷新
    void onMasterTick();
    void on_BtnImport_clicked();

    // 搜索框慒
    void on_SearchEdit_returnPressed();

    // 歌单栏切歌慒
    void on_WigetSongList_itemDoubleClicked(QListWidgetItem *item);

    // 歌单栏拖拽慒
    void saveSongList();

    // 处理more按钮被点击的槽
    void on_tableWidget_cellClicked(int row, int column);

    // 歌单右键菜单槽
    void onListWidgetContextMenu(const QPoint &pos);

    void on_Progress_sliderReleased();

    void on_BtnLike_clicked(bool checked);

private:
    Ui::MusicPlayer *ui;
    Adapter *adapter;
    QTimer *mastertimer;    //主计时器
    IEWindow* ie_window;
};




#endif // MUSICPLAYER_H
