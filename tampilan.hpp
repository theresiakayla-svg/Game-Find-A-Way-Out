#pragma once
#include <ncurses.h>   
#include <string>
#include <vector>
#include "peta.hpp"     
#include "status.hpp"   
using namespace std;

void siapkanWarna() {
    if (has_colors()) {
        start_color();
        use_default_colors();                     
        init_pair(1, COLOR_WHITE,   COLOR_WHITE);  
        init_pair(2, COLOR_GREEN,   -1);           
        init_pair(3, COLOR_YELLOW,  -1);          
        init_pair(4, COLOR_RED,     -1); 
        init_pair(5, COLOR_MAGENTA, -1);
        init_pair(6, COLOR_CYAN,    -1);          
    }
}

void tulisTengah(int y, string teks, int atribut = 0) {
    int lebar = getmaxx(stdscr);         
    int panjang = teks.size();           
    int x = (lebar - panjang) / 2;       
    if (x < 0) x = 0;
    attron(atribut);
    mvprintw(y, x, "%s", teks.c_str());
    attroff(atribut);
}

bool tombolEnter(int tombol) {
    return tombol == '\n' || tombol == '\r' || tombol == KEY_ENTER;
}

void gambarHuruf(int y, int x, char huruf, int nomorWarna) {
    attron(COLOR_PAIR(nomorWarna) | A_BOLD);
    mvaddch(y, x, huruf);
    attroff(COLOR_PAIR(nomorWarna) | A_BOLD);
}

int pilihMenu(string judul, vector<string> info, vector<string> opsi,
              string pesanMenu, int pilihan) {
    timeout(-1);                     
    int jumlahInfo = info.size();
    int jumlahOpsi = opsi.size();

while (true) {
        erase();                      
        int y = 3;
        tulisTengah(y, judul, COLOR_PAIR(6) | A_BOLD);
        y = y + 2;

        for (int i = 0; i < jumlahInfo; i++) {  
            tulisTengah(y, info[i]);
            y++;
        }
        y++;

 for (int i = 0; i < jumlahOpsi; i++) {  
            if (i == pilihan) {
                tulisTengah(y, "> " + opsi[i] + " <", A_REVERSE);  
            } else {
                tulisTengah(y, "  " + opsi[i] + "  ");
            }
            y++;
        }

        y++;
        tulisTengah(y, pesanMenu, COLOR_PAIR(3) | A_BOLD);
        tulisTengah(y + 1, "Panah atau W/S: pilih   Enter: oke   Q: kembali");
        refresh();                    

        int tombol = getch();        
        if (tombol == KEY_UP || tombol == 'w' || tombol == 'W') {
            pilihan--;
            if (pilihan < 0) pilihan = jumlahOpsi - 1;    
        } else if (tombol == KEY_DOWN || tombol == 's' || tombol == 'S') {
            pilihan++;
            if (pilihan >= jumlahOpsi) pilihan = 0;        
        } else if (tombolEnter(tombol)) {
            return pilihan;
        } else if (tombol == 'q' || tombol == 'Q') {
            return -1;
        }
    }
}

void gambarGame(int level, int sisa) {
    erase();

    int tinggi, lebar;
    getmaxyx(stdscr, tinggi, lebar);          
    int jumlahBaris = peta.size();
    int jumlahKolom = peta[0].size();

    if (tinggi < jumlahBaris + 7 || lebar < 46) {
        mvprintw(0, 0, "Terminal terlalu kecil, perbesar dulu.");
        refresh();
        return;
    }
