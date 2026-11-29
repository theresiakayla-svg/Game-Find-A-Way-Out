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
 tulisTengah(0, "Level " + to_string(level + 1) + ": " + NAMA_LEVEL[level],
                COLOR_PAIR(6) | A_BOLD);
    string kunci = punyaKunci ? "SUDAH" : "belum";
    tulisTengah(1, "Langkah: " + to_string(langkah) + "   Kunci: " + kunci);
    tulisTengah(2, "Sisa waktu: " + to_string(sisa) + " detik");

    int geser = (lebar - jumlahKolom) / 2;     
    for (int r = 0; r < jumlahBaris; r++) {
        for (int c = 0; c < jumlahKolom; c++) {
            int y = r + 4;
            int x = c + geser;
            char huruf = peta[r][c];

            if (r == pemainBaris && c == pemainKolom) {
                gambarHuruf(y, x, '@', 2);             
            } else if (huruf == '#') {
                if (has_colors()) {
                    attron(COLOR_PAIR(1));
                    mvaddch(y, x, ' ');               
                    attroff(COLOR_PAIR(1));
                } else {
                    mvaddch(y, x, '#');                
                }
            } else if (huruf == 'K') {
                gambarHuruf(y, x, 'K', 3);
            } else if (huruf == 'D') {
                gambarHuruf(y, x, 'D', 4);
            } else if (huruf == 'X') {
                gambarHuruf(y, x, 'X', 5);
            } else {
                mvaddch(y, x, ' ');                   
            }
        }
    }

    tulisTengah(jumlahBaris + 5, pesan, COLOR_PAIR(3) | A_BOLD);
    tulisTengah(jumlahBaris + 6, "Gerak: panah / WASD   |   P: jeda");
    refresh();
}

bool layarJeda() {
    timeout(-1);
    erase();
    tulisTengah(5, "=== JEDA ===", COLOR_PAIR(6) | A_BOLD);
    tulisTengah(7, "Waktu dihentikan.");
    tulisTengah(9, "P: lanjutkan   |   M: kembali ke menu level");
    refresh();

    while (true) {
        int tombol = getch();
        if (tombol == 'p' || tombol == 'P') return false;
        if (tombol == 'm' || tombol == 'M') return true;
    }
}

bool layarHasil(int hasil, string pesanTambahan) {
    timeout(-1);
    erase();

    if (hasil == MENANG) {
        tulisTengah(4, "LEVEL SELESAI!", COLOR_PAIR(3) | A_BOLD);
    } else if (hasil == KALAH_JEBAKAN) {
        tulisTengah(4, "GAME OVER - KAMU TERKENA JEBAKAN!", COLOR_PAIR(4) | A_BOLD);
    } else {
        tulisTengah(4, "GAME OVER - WAKTU HABIS!", COLOR_PAIR(4) | A_BOLD);
    }

    tulisTengah(6, "Langkah : " + to_string(langkah));
    tulisTengah(7, "Waktu   : " + to_string(waktuTerpakai) + " detik");
    tulisTengah(9, pesanTambahan, COLOR_PAIR(3) | A_BOLD);
    tulisTengah(11, "R: main lagi   |   Enter: kembali ke menu level");
    refresh();

    while (true) {
        int tombol = getch();
        if (tombol == 'r' || tombol == 'R') return true;
        if (tombolEnter(tombol)) return false;
    }
}
