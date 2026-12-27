#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "MediaContent.h"
#include <vector>
#include <string>

class Playlist {
private:
    std::string name;
    std::vector<MediaContent*> tracks;

public:
    Playlist();
    explicit Playlist(const std::string& name);

    std::string getName() const;
    void setName(const std::string& name);

    bool addTrack(MediaContent* item);
    bool removeAt(int index);
    bool moveTrack(int fromIndex, int toIndex);

    MediaContent* getTrackAt(int index) const;
    int getSize() const;
    int getTotalDurationSec() const;
    const std::vector<MediaContent*>& getTracks() const;

    void display() const;
};

#endif
