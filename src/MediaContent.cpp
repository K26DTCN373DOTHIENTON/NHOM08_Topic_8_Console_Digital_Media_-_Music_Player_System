#include "../include/MediaContent.h"
#include <iomanip>
#include <sstream>

MediaContent::MediaContent()
    : id(""), title(""), durationSec(0), playCount(0) {}

MediaContent::MediaContent(const std::string& id, const std::string& title, int durationSec)
    : id(id), title(title), durationSec(durationSec > 0 ? durationSec : 0), playCount(0) {}

MediaContent::~MediaContent() {}

std::string MediaContent::getId() const {
    return id;
}

std::string MediaContent::getTitle() const {
    return title;
}

int MediaContent::getDurationSec() const {
    return durationSec;
}

int MediaContent::getPlayCount() const {
    return playCount;
}

void MediaContent::setTitle(const std::string& title) {
    if (!title.empty()) {
        this->title = title;
    }
}

void MediaContent::setDurationSec(int durationSec) {
    this->durationSec = (durationSec > 0) ? durationSec : 0;
}

void MediaContent::incrementPlayCount() {
    playCount++;
}

std::string MediaContent::formatDuration(int seconds) {
    if (seconds < 0) {
        seconds = 0;
    }
    int mins = seconds / 60;
    int secs = seconds % 60;
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << mins << ":"
        << std::setfill('0') << std::setw(2) << secs;
    return oss.str();
}
