#ifndef MEDIACONTENT_H
#define MEDIACONTENT_H

#include <string>

class MediaContent {
protected:
    std::string id;
    std::string title;
    int durationSec;
    int playCount;

public:
    MediaContent();
    MediaContent(const std::string& id, const std::string& title, int durationSec);
    virtual ~MediaContent();

    std::string getId() const;
    std::string getTitle() const;
    int getDurationSec() const;
    int getPlayCount() const;

    void setTitle(const std::string& title);
    void setDurationSec(int durationSec);
    void incrementPlayCount();

    virtual std::string getType() const = 0;
    virtual void display() const = 0;

    static std::string formatDuration(int seconds);
};

#endif
