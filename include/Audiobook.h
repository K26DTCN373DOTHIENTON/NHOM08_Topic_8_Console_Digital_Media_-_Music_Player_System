#ifndef AUDIOBOOK_H
#define AUDIOBOOK_H

#include "MediaContent.h"
#include <string>

class Audiobook : public MediaContent {
private:
    std::string author;
    std::string narrator;

public:
    Audiobook();
    Audiobook(const std::string& id, const std::string& title, int durationSec,
              const std::string& author, const std::string& narrator);

    std::string getAuthor() const;
    std::string getNarrator() const;

    void setAuthor(const std::string& author);
    void setNarrator(const std::string& narrator);

    std::string getType() const override;
    void display() const override;
};

#endif
