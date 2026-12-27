#include "../include/MediaLibrary.h"
#include <iostream>
#include <algorithm>
#include <cctype>

namespace {
    std::string toLowerCopy(const std::string& s) {
        std::string res = s;
        for (size_t i = 0; i < res.size(); ++i) {
            res[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(res[i])));
        }
        return res;
    }
}

MediaLibrary::MediaLibrary() {}

MediaLibrary::~MediaLibrary() {
    clearItems();
}

void MediaLibrary::clearItems() {
    for (size_t i = 0; i < items.size(); ++i) {
        delete items[i];
    }
    items.clear();
}

bool MediaLibrary::addItem(MediaContent* item) {
    if (item == 0) {
        return false;
    }
    if (findById(item->getId()) != 0) {
        return false;
    }
    items.push_back(item);
    return true;
}

bool MediaLibrary::removeById(const std::string& id) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i] != 0 && items[i]->getId() == id) {
            delete items[i];
            items.erase(items.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

MediaContent* MediaLibrary::findById(const std::string& id) const {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i] != 0 && items[i]->getId() == id) {
            return items[i];
        }
    }
    return 0;
}

std::vector<MediaContent*> MediaLibrary::searchByTitle(const std::string& keyword) const {
    std::vector<MediaContent*> result;
    std::string keyLower = toLowerCopy(keyword);
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i] != 0) {
            std::string titleLower = toLowerCopy(items[i]->getTitle());
            if (titleLower.find(keyLower) != std::string::npos) {
                result.push_back(items[i]);
            }
        }
    }
    return result;
}

std::vector<MediaContent*> MediaLibrary::filterByType(const std::string& type) const {
    std::vector<MediaContent*> result;
    std::string typeLower = toLowerCopy(type);
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i] != 0 && toLowerCopy(items[i]->getType()) == typeLower) {
            result.push_back(items[i]);
        }
    }
    return result;
}

void MediaLibrary::displayAll() const {
    if (items.empty()) {
        std::cout << "Thu vien dang trong.\n";
        return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i] != 0) {
            items[i]->display();
        }
    }
}

void MediaLibrary::displayMostPlayed(int topN) const {
    if (items.empty() || topN <= 0) {
        std::cout << "Khong co du lieu thong ke.\n";
        return;
    }
    std::vector<MediaContent*> sorted = items;
    for (size_t i = 0; i < sorted.size(); ++i) {
        for (size_t j = i + 1; j < sorted.size(); ++j) {
            if (sorted[j]->getPlayCount() > sorted[i]->getPlayCount()) {
                MediaContent* tmp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = tmp;
            }
        }
    }
    int limit = static_cast<int>(sorted.size());
    if (topN < limit) {
        limit = topN;
    }
    for (int i = 0; i < limit; ++i) {
        std::cout << (i + 1) << ". ";
        sorted[i]->display();
    }
}

int MediaLibrary::getTotalCount() const {
    return static_cast<int>(items.size());
}

const std::vector<MediaContent*>& MediaLibrary::getItems() const {
    return items;
}
