#include "../include/MusicPlayer.h"
#include <iostream>
#include <cstdlib>

namespace {
    std::string stateToText(PlaybackState s) {
        if (s == STATE_PLAYING) return "PLAYING";
        if (s == STATE_PAUSED)  return "PAUSED";
        return "STOPPED";
    }

    std::string repeatToText(RepeatMode r) {
        if (r == REPEAT_ONE) return "ONE";
        if (r == REPEAT_ALL) return "ALL";
        return "OFF";
    }
}

MusicPlayer::MusicPlayer(MediaLibrary& lib)
    : library(lib), activePlaylistIdx(-1), currentTrackIdx(-1),
      positionSec(0), state(STATE_STOPPED), shuffleEnabled(false), repeatMode(REPEAT_OFF) {}

void MusicPlayer::createPlaylist(const std::string& name) {
    playlists.push_back(Playlist(name));
    if (activePlaylistIdx == -1) {
        activePlaylistIdx = 0;
    }
}

std::vector<Playlist>& MusicPlayer::getPlaylists() {
    return playlists;
}

const std::vector<Playlist>& MusicPlayer::getPlaylists() const {
    return playlists;
}

Playlist* MusicPlayer::getPlaylist(int idx) {
    if (idx < 0 || idx >= static_cast<int>(playlists.size())) {
        return 0;
    }
    return &playlists[idx];
}

bool MusicPlayer::selectPlaylist(int idx) {
    if (idx < 0 || idx >= static_cast<int>(playlists.size())) {
        return false;
    }
    activePlaylistIdx = idx;
    currentTrackIdx = playlists[idx].getSize() > 0 ? 0 : -1;
    positionSec = 0;
    state = STATE_STOPPED;
    return true;
}

int MusicPlayer::pickNextIndex() const {
    if (activePlaylistIdx < 0 || activePlaylistIdx >= static_cast<int>(playlists.size())) {
        return -1;
    }
    int n = playlists[activePlaylistIdx].getSize();
    if (n == 0) {
        return -1;
    }
    if (repeatMode == REPEAT_ONE && currentTrackIdx >= 0) {
        return currentTrackIdx;
    }
    if (shuffleEnabled) {
        if (n == 1) return 0;
        int nextIdx = std::rand() % n;
        if (nextIdx == currentTrackIdx) {
            nextIdx = (nextIdx + 1) % n;
        }
        return nextIdx;
    }
    if (currentTrackIdx + 1 < n) {
        return currentTrackIdx + 1;
    }
    return (repeatMode == REPEAT_ALL) ? 0 : -1;
}

void MusicPlayer::play(int trackIdx) {
    if (activePlaylistIdx < 0 || activePlaylistIdx >= static_cast<int>(playlists.size())) {
        std::cout << "Chua chon playlist.\n";
        return;
    }
    Playlist& pl = playlists[activePlaylistIdx];
    if (pl.getSize() == 0) {
        std::cout << "Playlist trong.\n";
        return;
    }
    if (trackIdx >= 0 && trackIdx < pl.getSize()) {
        currentTrackIdx = trackIdx;
        positionSec = 0;
    } else if (currentTrackIdx < 0) {
        currentTrackIdx = 0;
        positionSec = 0;
    }
    if (state != STATE_PAUSED || (trackIdx >= 0 && trackIdx < pl.getSize())) {
        MediaContent* cur = pl.getTrackAt(currentTrackIdx);
        if (cur != 0) {
            cur->incrementPlayCount();
        }
    }
    state = STATE_PLAYING;
}

void MusicPlayer::pause() {
    if (state == STATE_PLAYING) {
        state = STATE_PAUSED;
    }
}

void MusicPlayer::stop() {
    state = STATE_STOPPED;
    positionSec = 0;
}

void MusicPlayer::next() {
    int nxt = pickNextIndex();
    if (nxt < 0) {
        stop();
        std::cout << "Het danh sach phat.\n";
        return;
    }
    currentTrackIdx = nxt;
    positionSec = 0;
    MediaContent* cur = playlists[activePlaylistIdx].getTrackAt(currentTrackIdx);
    if (cur != 0) {
        cur->incrementPlayCount();
    }
    state = STATE_PLAYING;
}

void MusicPlayer::previous() {
    if (activePlaylistIdx < 0) return;
    int n = playlists[activePlaylistIdx].getSize();
    if (n == 0) return;
    currentTrackIdx = (currentTrackIdx <= 0) ? (n - 1) : (currentTrackIdx - 1);
    positionSec = 0;
    MediaContent* cur = playlists[activePlaylistIdx].getTrackAt(currentTrackIdx);
    if (cur != 0) {
        cur->incrementPlayCount();
    }
    state = STATE_PLAYING;
}

void MusicPlayer::seek(int seconds) {
    if (activePlaylistIdx < 0 || currentTrackIdx < 0) return;
    MediaContent* cur = playlists[activePlaylistIdx].getTrackAt(currentTrackIdx);
    if (cur == 0) return;
    int dur = cur->getDurationSec();
    if (seconds < 0) seconds = 0;
    if (seconds > dur) seconds = dur;
    positionSec = seconds;
}

void MusicPlayer::toggleShuffle() {
    shuffleEnabled = !shuffleEnabled;
}

void MusicPlayer::cycleRepeatMode() {
    if (repeatMode == REPEAT_OFF) repeatMode = REPEAT_ONE;
    else if (repeatMode == REPEAT_ONE) repeatMode = REPEAT_ALL;
    else repeatMode = REPEAT_OFF;
}

void MusicPlayer::displayStatus() const {
    std::cout << "[State: " << stateToText(state)
              << " | Shuffle: " << (shuffleEnabled ? "ON" : "OFF")
              << " | Repeat: " << repeatToText(repeatMode) << "]\n";
    if (activePlaylistIdx < 0 || currentTrackIdx < 0) {
        std::cout << "Chua co bai nao dang phat.\n";
        return;
    }
    MediaContent* cur = playlists[activePlaylistIdx].getTrackAt(currentTrackIdx);
    if (cur == 0) return;

    int dur = cur->getDurationSec();
    int pos = (positionSec > dur) ? dur : positionSec;
    int width = 20;
    int filled = (dur > 0) ? (pos * width / dur) : 0;
    std::string bar(filled, '#');
    bar.append(width - filled, '-');

    std::cout << "Dang phat: " << cur->getTitle() << " (" << cur->getType() << ")\n";
    std::cout << "[" << bar << "] "
              << MediaContent::formatDuration(pos) << "/"
              << MediaContent::formatDuration(dur) << "\n";
}
