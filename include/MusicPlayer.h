#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include "MediaLibrary.h"
#include "Playlist.h"
#include <vector>
#include <string>

enum PlaybackState {
    STATE_STOPPED = 0,
    STATE_PLAYING = 1,
    STATE_PAUSED  = 2
};

enum RepeatMode {
    REPEAT_OFF = 0,
    REPEAT_ONE = 1,
    REPEAT_ALL = 2
};

class MusicPlayer {
private:
    MediaLibrary& library;
    std::vector<Playlist> playlists;
    int activePlaylistIdx;
    int currentTrackIdx;
    int positionSec;
    PlaybackState state;
    bool shuffleEnabled;
    RepeatMode repeatMode;

    int pickNextIndex() const;

public:
    explicit MusicPlayer(MediaLibrary& lib);

    void createPlaylist(const std::string& name);
    std::vector<Playlist>& getPlaylists();
    const std::vector<Playlist>& getPlaylists() const;
    Playlist* getPlaylist(int idx);

    bool selectPlaylist(int idx);
    void play(int trackIdx = -1);
    void pause();
    void stop();
    void next();
    void previous();
    void seek(int seconds);
    void toggleShuffle();
    void cycleRepeatMode();

    void displayStatus() const;
};

#endif
