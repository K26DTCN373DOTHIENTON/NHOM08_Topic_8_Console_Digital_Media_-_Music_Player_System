#ifndef PODCAST_H
#define PODCAST_H

#include "MediaContent.h"
#include <string>

class Podcast : public MediaContent {
private:
    std::string host;
    int episode;

public:
    Podcast();
    Podcast(const std::string& id, const std::string& title, int durationSec,
            const std::string& host, int episode);

    std::string getHost() const;
    int getEpisode() const;

    void setHost(const std::string& host);
    void setEpisode(int episode);

    std::string getType() const override;
    void display() const override;
};

#endif

