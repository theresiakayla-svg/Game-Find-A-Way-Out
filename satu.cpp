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
        
