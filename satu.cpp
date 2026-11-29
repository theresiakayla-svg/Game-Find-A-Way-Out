#include <ncurses.h>
#include <string>
#include <vector>
#include <ctime>
#include "peta.hpp"
#include "status.hpp"
#include "tampilan.hpp"
using namespace std;

//Tingkat level//
void siapkanLevel(int level) {
    if (level == 0) {
        peta = PETA_1;
    } else if (level == 1) {
        peta = PETA_2;
    } else {
        peta = PETA_3;
    }  

//untuk cari posisi awal pemain dan jalan nya//
int jumlahBaris = peta.size();
    int jumlahKolom = peta[0].size();
    for (int r = 0; r < jumlahBaris; r++) {
        for (int c = 0; c < jumlahKolom; c++) {
            if (peta[r][c] == 'S') {
                pemainBaris = r;
                pemainKolom = c;
                peta[r][c] = '.';
            }
        }
    }

    punyaKunci = false;
    langkah = 0;
    pesan = "Cari kunci (K), hindari jebakan (X), lalu buka pintu (D)!";
}

int gerak(int geserBaris, int geserKolom) {
    
    int barisBaru = pemainBaris + geserBaris;
    int kolomBaru = pemainKolom + geserKolom;
    char tujuan = peta[barisBaru][kolomBaru];     

    
    if (tujuan == '#') {
        return LANJUT;
    }

    
    if (tujuan == 'D') {
        if (punyaKunci) {
            langkah++;
            return MENANG;
        }
        pesan = "Pintu terkunci! Cari kuncinya dulu.";
        return LANJUT;
    }

    
    pemainBaris = barisBaru;
    pemainKolom = kolomBaru;
    langkah++;

    if (tujuan == 'X') {        //kena jebakan langsung game over
        return KALAH_JEBAKAN;                    
    }
    if (tujuan == 'K') {
        punyaKunci = true;
        peta[barisBaru][kolomBaru] = '.';         
        pesan = "Kunci didapat! Sekarang cari pintu keluar (D).";
    } else {
        pesan = "";
    }
    return LANJUT;
}

int mainkanLevel(int level) {
    siapkanLevel(level);

    time_t mulai = time(NULL);      
    timeout(100);                   

    while (true) {
        
        waktuTerpakai = time(NULL) - mulai;
        int sisa = WAKTU_LEVEL[level] - waktuTerpakai;
        if (sisa <= 0) {
            return KALAH_WAKTU;
        }

        gambarGame(level, sisa);
        int tombol = getch();       

        
        if (tombol == 'p' || tombol == 'P') {
            time_t mulaiJeda = time(NULL);
            bool keMenu = layarJeda();
            mulai = mulai + (time(NULL) - mulaiJeda);   
            timeout(100);                               
            if (keMenu) {
                return KE_MENU;
            }
            continue;
        }

    
        int geserBaris = 0; //ngubah tombol jadi arah
        int geserKolom = 0;
        if (tombol == KEY_UP || tombol == 'w' || tombol == 'W') {
            geserBaris = -1;
        } else if (tombol == KEY_DOWN || tombol == 's' || tombol == 'S') {
            geserBaris = 1;
        } else if (tombol == KEY_LEFT || tombol == 'a' || tombol == 'A') {
            geserKolom = -1;
        } else if (tombol == KEY_RIGHT || tombol == 'd' || tombol == 'D') {
            geserKolom = 1;
        }

        if (geserBaris == 0 && geserKolom == 0) {
            continue;            
        }


        int hasil = gerak(geserBaris, geserKolom);
        if (hasil != LANJUT) {
            return hasil;         
        }
    }
}

//menu pilihan level
void jalankanLevel(int pilihan) {
    bool mainLagi = true;
    while (mainLagi) {
        int hasil = mainkanLevel(pilihan);
        if (hasil == KE_MENU) {
            return;
        }

        string pesanBuka = "";
        if (hasil == MENANG) {
            if (pilihan == JUMLAH_LEVEL - 1) {
                pesanBuka = "Selamat! Semua level sudah kamu selesaikan!";
            } else if (pilihan + 1 == levelTerbuka) {
                levelTerbuka++;     //ngebuka level berikunya
                pesanBuka = "Level " + to_string(levelTerbuka) + " terbuka!";
            }
        }
        mainLagi = layarHasil(hasil, pesanBuka);
    }
}


void menuLevel() {
    int kursor = 0;               
    string pesanMenu = "";

    while (true) {
        //level yang belum kebuka dikasihh tanda [terkunci]
        vector<string> opsi;
        for (int i = 0; i < JUMLAH_LEVEL; i++) {
            string teks = "Level " + to_string(i + 1) + " - " + NAMA_LEVEL[i];
            if (i >= levelTerbuka) {
                teks = teks + "  [TERKUNCI]";
            }
            opsi.push_back(teks);
        }
        opsi.push_back("Kembali");

        vector<string> info;
        info.push_back("Selesaikan level untuk membuka level berikutnya.");

        int pilihan = pilihMenu("PILIH LEVEL", info, opsi, pesanMenu, kursor);
        pesanMenu = "";

        if (pilihan == -1 || pilihan == JUMLAH_LEVEL) {
            return;       //tekan Q atau millih "kembali" 
        }
        kursor = pilihan;

        if (pilihan >= levelTerbuka) {
            pesanMenu = "Level terkunci! Selesaikan level sebelumnya dulu.";
        } else {
            jalankanLevel(pilihan);
        }
    }
}


//program utamaa 

int main() {
    initscr();             
    cbreak();              
    noecho();              
    curs_set(0);    // nyembunyiin kursor        
    keypad(stdscr, TRUE);  //aktifin tombol panah laptop
    siapkanWarna();

    while (true) {
        vector<string> info;
        info.push_back("Ambil kunci (K), hindari jebakan (X), lalu masuk ke pintu (D)!");
        info.push_back("Terkena jebakan atau kehabisan waktu = GAME OVER.");
        info.push_back("Gerak: panah / WASD        Jeda: P");

        vector<string> opsi;
        opsi.push_back("Mulai Game");
        opsi.push_back("Keluar");

        int pilihan = pilihMenu("F I N D   T H E   E X I T", info, opsi, "", 0);
        if (pilihan == 0) {
            menuLevel();
        } else {
            break;         //pilih "Keluar" atau nekan Q
        }
    }

    endwin();              
    return 0;
}