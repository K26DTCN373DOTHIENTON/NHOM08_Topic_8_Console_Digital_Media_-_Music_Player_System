#ifndef MEDIALIBRARY_H
#define MEDIALIBRARY_H

#include "MediaContent.h"
#include <vector>
#include <string>

class MediaLibrary {
private:
    std::vector<MediaContent*> items;

    void clearItems();

public:
    MediaLibrary();
    ~MediaLibrary();

    bool addItem(MediaContent* item);
    bool removeById(const std::string& id);
    MediaContent* findById(const std::string& id) const;

    std::vector<MediaContent*> searchByTitle(const std::string& keyword) const;
    std::vector<MediaContent*> filterByType(const std::string& type) const;

    void displayAll() const;
    void displayMostPlayed(int topN) const;
    int getTotalCount() const;
    const std::vector<MediaContent*>& getItems() const;
};

#endif
