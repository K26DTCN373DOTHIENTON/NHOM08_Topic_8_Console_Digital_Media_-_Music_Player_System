#include "../include/MediaLibrary.h"
#include "../include/Song.h"
#include "../include/Podcast.h"
#include "../include/Audiobook.h"
#include "../include/MusicPlayer.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

namespace {
    void clearInput() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int readInt(const std::string& prompt) {
        int value = 0;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                clearInput();
                return value;
            }
            std::cout << "Nhap sai dinh dang so, thu lai.\n";
            clearInput();
        }
    }

    std::string readLine(const std::string& prompt) {
        std::string s;
        std::cout << prompt;
        std::getline(std::cin, s);
        return s;
    }

    void seedSampleData(MediaLibrary& lib, MusicPlayer& player) {
        lib.addItem(new Song("S01", "Lac Troi", 240, "Son Tung M-TP", "M-TP"));
        lib.addItem(new Song("S02", "Buoc Qua Mua Co Don", 265, "Thai Vu", "Vu."));
        lib.addItem(new Podcast("P01", "Ky Nguyen AI", 1800, "Minh Khoa", 12));
        lib.addItem(new Audiobook("A01", "Dac Nhan Tam", 3600, "Dale Carnegie", "Thanh Mai"));

        player.createPlaylist("Favorites");
        Playlist* pl = player.getPlaylist(0);
        if (pl != 0) {
            pl->addTrack(lib.findById("S01"));
            pl->addTrack(lib.findById("P01"));
            pl->addTrack(lib.findById("A01"));
        }
        player.selectPlaylist(0);
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(0)));

    MediaLibrary library;
    MusicPlayer player(library);
    seedSampleData(library, player);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n================ MUSIC PLAYER ================\n";
        std::cout << "1. Xem tat ca noi dung trong thu vien\n";
        std::cout << "2. Them bai hat (Song)\n";
        std::cout << "3. Them Podcast\n";
        std::cout << "4. Them Audiobook\n";
        std::cout << "5. Tim kiem theo ten\n";
        std::cout << "6. Loc theo loai (Song/Podcast/Audiobook)\n";
        std::cout << "7. Xoa noi dung theo ID\n";
        std::cout << "8. Xem playlist hien tai\n";
        std::cout << "9. Them ID vao playlist hien tai\n";
        std::cout << "10. Play / Pause / Stop / Next / Prev\n";
        std::cout << "11. Tua (Seek) & doi Shuffle / Repeat\n";
        std::cout << "12. Thong ke nghe nhieu nhat\n";
        std::cout << "0. Thoat\n";
        choice = readInt("Chon chuc nang: ");

        if (choice == 1) {
            library.displayAll();
        } else if (choice == 2) {
            std::string id = readLine("ID: ");
            std::string title = readLine("Ten bai: ");
            int dur = readInt("Thoi luong (giay): ");
            std::string artist = readLine("Ca si: ");
            std::string album = readLine("Album: ");
            if (!library.addItem(new Song(id, title, dur, artist, album))) {
                std::cout << "Khong them duoc (co the trung ID).\n";
            }
        } else if (choice == 3) {
            std::string id = readLine("ID: ");
            std::string title = readLine("Ten podcast: ");
            int dur = readInt("Thoi luong (giay): ");
            std::string host = readLine("Host: ");
            int ep = readInt("So tap: ");
            if (!library.addItem(new Podcast(id, title, dur, host, ep))) {
                std::cout << "Khong them duoc (co the trung ID).\n";
            }
        } else if (choice == 4) {
            std::string id = readLine("ID: ");
            std::string title = readLine("Ten sach: ");
            int dur = readInt("Thoi luong (giay): ");
            std::string author = readLine("Tac gia: ");
            std::string narrator = readLine("Nguoi doc: ");
            if (!library.addItem(new Audiobook(id, title, dur, author, narrator))) {
                std::cout << "Khong them duoc (co the trung ID).\n";
            }
        } else if (choice == 5) {
            std::string kw = readLine("Tu khoa ten: ");
            std::vector<MediaContent*> res = library.searchByTitle(kw);
            for (size_t i = 0; i < res.size(); ++i) res[i]->display();
        } else if (choice == 6) {
            std::string tp = readLine("Loai (Song/Podcast/Audiobook): ");
            std::vector<MediaContent*> res = library.filterByType(tp);
            for (size_t i = 0; i < res.size(); ++i) res[i]->display();
        } else if (choice == 7) {
            std::string id = readLine("Nhap ID can xoa: ");
            std::cout << (library.removeById(id) ? "Da xoa.\n" : "Khong tim thay ID.\n");
        } else if (choice == 8) {
            Playlist* pl = player.getPlaylist(0);
            if (pl != 0) pl->display();
        } else if (choice == 9) {
            std::string id = readLine("Nhap ID can them vao playlist: ");
            MediaContent* m = library.findById(id);
            Playlist* pl = player.getPlaylist(0);
            if (m != 0 && pl != 0 && pl->addTrack(m)) {
                std::cout << "Da them vao playlist.\n";
            } else {
                std::cout << "Them that bai.\n";
            }
        } else if (choice == 10) {
            std::cout << "a. Play | b. Pause | c. Stop | d. Next | e. Prev\n";
            std::string act = readLine("Chon: ");
            if (act == "a") player.play();
            else if (act == "b") player.pause();
            else if (act == "c") player.stop();
            else if (act == "d") player.next();
            else if (act == "e") player.previous();
            player.displayStatus();
        } else if (choice == 11) {
            int sec = readInt("Tua toi giay: ");
            player.seek(sec);
            player.toggleShuffle();
            player.cycleRepeatMode();
            player.displayStatus();
        } else if (choice == 12) {
            int topN = readInt("Top bao nhieu: ");
            library.displayMostPlayed(topN);
        }
    }
    return 0;
}
