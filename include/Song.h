#ifndef SONG_H
#define SONG_H

#include "MediaContent.h"
#include <string>

class Song : public MediaContent {
private:
    std::string artist;
    std::string album;

public:
    Song();
    Song(const std::string& id, const std::string& title, int durationSec,
         const std::string& artist, const std::string& album);

    std::string getArtist() const;
    std::string getAlbum() const;

    void setArtist(const std::string& artist);
    void setAlbum(const std::string& album);

    std::string getType() const override;
    void display() const override;
};

#endif
