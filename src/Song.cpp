#include "../include/Song.h"
#include <iostream>

Song::Song()
    : MediaContent(), artist(""), album("") {}

Song::Song(const std::string& id, const std::string& title, int durationSec,
           const std::string& artist, const std::string& album)
    : MediaContent(id, title, durationSec), artist(artist), album(album) {}

std::string Song::getArtist() const {
    return artist;
}

std::string Song::getAlbum() const {
    return album;
}

void Song::setArtist(const std::string& artist) {
    if (!artist.empty()) {
        this->artist = artist;
    }
}

void Song::setAlbum(const std::string& album) {
    if (!album.empty()) {
        this->album = album;
    }
}

std::string Song::getType() const {
    return "Song";
}

void Song::display() const {
    std::cout << "[Song] " << id << " | " << title
              << " | Artist: " << artist
              << " | Album: " << album
              << " | Duration: " << formatDuration(durationSec)
              << " | Plays: " << playCount << std::endl;
}
