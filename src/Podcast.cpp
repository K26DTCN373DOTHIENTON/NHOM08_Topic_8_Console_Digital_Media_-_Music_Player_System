#include "../include/Podcast.h"
#include <iostream>

Podcast::Podcast()
    : MediaContent(), host(""), episode(1) {}

Podcast::Podcast(const std::string& id, const std::string& title, int durationSec,
                 const std::string& host, int episode)
    : MediaContent(id, title, durationSec), host(host), episode(episode > 0 ? episode : 1) {}

std::string Podcast::getHost() const {
    return host;
}

int Podcast::getEpisode() const {
    return episode;
}

void Podcast::setHost(const std::string& host) {
    if (!host.empty()) {
        this->host = host;
    }
}

void Podcast::setEpisode(int episode) {
    if (episode > 0) {
        this->episode = episode;
    }
}

std::string Podcast::getType() const {
    return "Podcast";
}

void Podcast::display() const {
    std::cout << "[Podcast] " << id << " | " << title
              << " | Host: " << host
              << " | Ep: " << episode
              << " | Duration: " << formatDuration(durationSec)
              << " | Plays: " << playCount << std::endl;
}
