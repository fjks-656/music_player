#ifndef ADAPTER_H
#define ADAPTER_H
#include <QDebug>
#include <qobject.h>
#include <QPixmap>

struct Song{
    std::string id = "";
    std::string name;
    std::string file;
    std::string songer;
    std::string album;
    // 毫秒
    int duration;
    // 路径
    std::string cover;
    // 是否喜欢
    bool love = false;
};

class Adapter : public QObject
{
    Q_OBJECT
    public:
    Adapter() = default;
    ~Adapter() = default;
    // 所有页面刷新的初始化函数
    void adapterSetup()
    {
        emit songChanged();
        emit playingChanged(false);
        emit songListChanged();
        emit libraryChanged();
    }

    // ==================== get接口 ====================
    // 获取当前播放的歌曲
    const Song &getCurrentSong() const
    {
        static Song n = {"1","song1","","songer1","album1",222000,"default",false};
        return n;
    }
    // 获取当前播放进度 返回毫秒
    int getCurrentPlayingTime() const
    {
        return current_playtime;
    }
    // 获取是否在播放音乐
    bool getIsPlaying() const
    {
        return is_playing;
    }
    // 获取当前音量
    int getVolume() const
    {
        return 50;
    }
    // 通过id获取歌曲
    const Song &getSongById(const std::string &id) const
    {
        static Song n = {id,"song" + std::to_string(1),"","songer" + std::to_string(1),"album",1 * 1000 + 180000,":/image/default_cover.png",false};
        return n;
    }
    // 获取歌单
    const std::vector<Song>& getSongList() const
    {
        static std::vector<Song> t;
        if(t.empty())
        {
            for(int i = 0;i <= 20;i++)
            {
                Song n = {std::to_string(i),"song" + std::to_string(i),"","songer" + std::to_string(i),"album",i * 1000 + 180000,":/image/default_cover.png",false};
                t.push_back(n);
            }
        }
        return t;
    }
    // 获取音乐库
    std::vector<Song> getSongLibrary(const std::string &s) const
    {
        if(s != "")
            qDebug() << "search:" << s;
        // 约定传入字符串为空则返回整个音乐库
         std::vector<Song> t;
        for(int i = 0;i <= 20;i++)
        {
            Song n = {std::to_string(i),"song" + std::to_string(i),"","songer" + std::to_string(i),"album",i * 1000 + 180000,":/image/default_cover.png",false};
            t.push_back(n);
        }
        return t;
    }

    // ==================== 增删改接口 ====================
    // 设置播放状态
    void setPlaying(bool isplaying)
    {
        if(isplaying)
        {
            qDebug() << "play music";
            playingChanged(true);
            is_playing = true;
        }
        else
        {
            qDebug() << "pause music";
            playingChanged(false);
            is_playing = false;
        }

        // todo 切换歌时get_isplaying并激活对应sginal
    }
    // 下一首歌
    void nextMusic()
    {
        qDebug() << "next music";
        emit songChanged();
    }
    // 上一首歌
    void lastMusic()
    {
        qDebug() << "last music";
        emit songChanged();
    }
    // 更改音量
    void changeVolume(int volume)
    {
        qDebug() << "change volume to " << volume;
    }
    // 设置当前播放的时间
    void setCurrentPlayingTime(int t)
    {
        current_playtime = t;
    }
    // 播放器更新
    void playerUpdate()
    {
        if(is_playing)
            current_playtime += 30*5;
    }
    // 导入/编辑歌曲
    void ieSong(Song s)
    {
        if(s.id == "")
        {
            // 导入
            // 返回的歌曲不带时长，底层模块自己读
            qDebug() << "import a new song:\nfile:" << s.file <<"\nname:" << s.name << "\nsonger:" << s.songer << "\nalbum:" << s.album;
        }
        else
        {
            // 编辑
            qDebug() << "edit a song:\nfile:" << s.file << "\nname:" << s.name << "\nsonger:" << s.songer << "\nalbum:" << s.album;
        }
        emit libraryChanged();
    }
    // 增:通过id将歌曲添加至歌单
    void addSongToList(const std::string &id)
    {
        qDebug() << "add song to playlist, id:" << id;
        emit songListChanged();
    }
    // 删:通过id删除歌曲
    void deleteSongById(const std::string &id)
    {
        qDebug() << "Delete Song, id:" << id;
        emit libraryChanged();
    }
    // 删:通过id从歌单删除歌曲
    void deleteSongFromList(const std::string &id)
    {
        qDebug() << "delete song from playlist, id:" << id;
        emit songListChanged();
    }
    // 改:通过id切换当前播放的歌
    void changeSongById(const std::string &id)
    {
        qDebug() << "switch playing song to id:" << id;
        emit songChanged();
    }
    // 改:保存歌单
    void saveSongList(std::vector<std::string> list)
    {
        qDebug() << "new song list saved:";
        for(auto &x : list)
        {
            qDebug() << x;
        }
        emit songListChanged();
    }
    // 改:设置id歌曲喜欢与否
    void setLove(const std::string& id, bool islove)
    {
        qDebug() << "set id" << id << "is_love:" << islove;
    }
signals:
    void songChanged();
    void playingChanged(bool isplaying);
    void songListChanged();
    void libraryChanged();
private:
    int current_playtime = 0;
    bool is_playing = false;
};


#endif // ADAPTER_H
