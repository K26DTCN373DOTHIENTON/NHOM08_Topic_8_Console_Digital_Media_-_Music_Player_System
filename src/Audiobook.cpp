#include "../include/Audiobook.h"
#include <iostream>

Audiobook::Audiobook()
    : MediaContent(), author(""), narrator("") {}

Audiobook::Audiobook(const std::string& id, const std::string& title, int durationSec,
                     const std::string& author, const std::string& narrator)
    : MediaContent(id, title, durationSec), author(author), narrator(narrator) {}

std::string Audiobook::getAuthor() const {
    return author;
}

std::string Audiobook::getNarrator() const {
    return narrator;
}

void Audiobook::setAuthor(const std::string& author) {
    if (!author.empty()) {
        this->author = author;
    }
}

void Audiobook::setNarrator(const std::string& narrator) {
    if (!narrator.empty()) {
        this->narrator = narrator;
    }
}

std::string Audiobook::getType() const {
    return "Audiobook";
}

void Audiobook::display() const {
    std::cout << "[Audiobook] " << id << " | " << title
              << " | Author: " << author
              << " | Narrator: " << narrator
              << " | Duration: " << formatDuration(durationSec)
              << " | Plays: " << playCount << std::endl;
}
