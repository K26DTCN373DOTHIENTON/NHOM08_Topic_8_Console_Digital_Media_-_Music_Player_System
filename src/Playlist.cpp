#include "../include/Playlist.h"
#include <iostream>

Playlist::Playlist() : name("Untitled") {}

Playlist::Playlist(const std::string& name)
    : name(name.empty() ? "Untitled" : name) {}

std::string Playlist::getName() const {
    return name;
}

void Playlist::setName(const std::string& name) {
    if (!name.empty()) {
        this->name = name;
    }
}

bool Playlist::addTrack(MediaContent* item) {
    if (item == 0) {
        return false;
    }
    tracks.push_back(item);
    return true;
}

bool Playlist::removeAt(int index) {
    if (index < 0 || index >= static_cast<int>(tracks.size())) {
        return false;
    }
    tracks.erase(tracks.begin() + index);
    return true;
}

bool Playlist::moveTrack(int fromIndex, int toIndex) {
    int n = static_cast<int>(tracks.size());
    if (fromIndex < 0 || fromIndex >= n || toIndex < 0 || toIndex >= n) {
        return false;
    }
    if (fromIndex == toIndex) {
        return true;
    }
    MediaContent* tmp = tracks[fromIndex];
    tracks.erase(tracks.begin() + fromIndex);
    tracks.insert(tracks.begin() + toIndex, tmp);
    return true;
}

MediaContent* Playlist::getTrackAt(int index) const {
    if (index < 0 || index >= static_cast<int>(tracks.size())) {
        return 0;
    }
    return tracks[index];
}

int Playlist::getSize() const {
    return static_cast<int>(tracks.size());
}

int Playlist::getTotalDurationSec() const {
    int total = 0;
    for (size_t i = 0; i < tracks.size(); ++i) {
        if (tracks[i] != 0) {
            total += tracks[i]->getDurationSec();
        }
    }
    return total;
}

const std::vector<MediaContent*>& Playlist::getTracks() const {
    return tracks;
}

void Playlist::display() const {
    std::cout << "=== Playlist: " << name
              << " (" << tracks.size() << " bai, tong "
              << MediaContent::formatDuration(getTotalDurationSec()) << ") ===\n";
    if (tracks.empty()) {
        std::cout << "  (Trong)\n";
        return;
    }
    for (size_t i = 0; i < tracks.size(); ++i) {
        std::cout << "  [" << i << "] ";
        if (tracks[i] != 0) {
            tracks[i]->display();
        }
    }
}
