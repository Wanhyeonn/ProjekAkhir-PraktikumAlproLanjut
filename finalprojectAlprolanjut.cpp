#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cstdio>
using namespace std;

struct quest{
    string namaMatkul, namaTugas, deadline;
    int tingkatKesulitan; // 1 = mudah, 2 = sedang, 3 = sulit 
    bool status;
};

quest daftarTugas[1000];
int jumlahTugas = 0;

string stringToUpper(string s) {
    for (int i=0; i<s.length(); i++) {
        s[i] = toupper(s[i]);
    }
    return s;
}

string spaceToUnder(string s) {
    for (int i=0; i<s.length(); i++) {
        if (s[i]==' ') {
            s[i] = '_';
        }
    }
    return s;
}

string underToSpace(string s) {
    for (int i=0; i<s.length(); i++) {
        if (s[i]=='_') {
            s[i]=' ';
        }
    }
    return s;
}

bool searchTugas(quest arr[], string cari, int size) {
    bool found = false;
    for (int i=0; i<size; i++){
        if (stringToUpper(arr[i].namaTugas)==stringToUpper(cari)) {
            found = true;
            break;
        }
    }
    return found;
}

bool searchMatkul(quest arr[], string cari, int size) {
    bool found = false;
    for (int i=0; i<size; i++) {
        if (stringToUpper(arr[i].namaMatkul)==stringToUpper(cari)) {
            found = true;
            break;
        }
    }
    return found;
}

void tukar(quest *q1, quest *q2) {
    quest temp = *q1;
    *q1 = *q2;
    *q2 = temp;
}

void simpanKeFile() {
    ofstream file("quest.txt");
    for (int i=0; i<jumlahTugas; i++){
        file  << spaceToUnder(daftarTugas[i].namaMatkul) << " "
            << spaceToUnder(daftarTugas[i].namaTugas) << " "
            << daftarTugas[i].tingkatKesulitan << " "
            << spaceToUnder(daftarTugas[i].deadline) << " "
            << daftarTugas[i].status << endl;
    }
    file.close();
}

void tambahTugas() {
    cout << "==============================" << endl;
    cout << "         TAMBAH TUGAS         " << endl;
    cout << "==============================" << endl;
    cout << endl;

    if (jumlahTugas<1000){
        cin.ignore();
        cout << "Nama Matkul => "; getline(cin, daftarTugas[jumlahTugas].namaMatkul);
        do {
            cout << "Nama tugas => "; getline(cin, daftarTugas[jumlahTugas].namaTugas);
            if (searchTugas(daftarTugas, daftarTugas[jumlahTugas].namaTugas, jumlahTugas)) {
                cout << "Tugas sudah terdaftar! harap input ulang" << endl;
            } 
        } while (searchTugas(daftarTugas, daftarTugas[jumlahTugas].namaTugas, jumlahTugas));
        do {
            cout << "Tingkat Kesulitan : " << endl; 
            cout << "1. Sepele" << endl;
            cout << "2. Agak konyol tapi oke" << endl;
            cout << "3. Ampunn bangg" << endl;
            cout << "Pilih => ";
            cin >> daftarTugas[jumlahTugas].tingkatKesulitan;
            if (daftarTugas[jumlahTugas].tingkatKesulitan <1 || daftarTugas[jumlahTugas].tingkatKesulitan>3) {
                cout << "input tidak valid!" << endl;
            }
        } while (daftarTugas[jumlahTugas].tingkatKesulitan <1 || daftarTugas[jumlahTugas].tingkatKesulitan>3);
        cin.ignore();
        cout << "Deadline pengumpulan (YY-MM-DD) => "; getline(cin, daftarTugas[jumlahTugas].deadline); 
        daftarTugas[jumlahTugas].status = false;
        jumlahTugas++;
        simpanKeFile();
    }
    else {
        cout << "Memori sudah penuh!" << endl;
    }
}

void lihatTugas() {
    int tugasBelumSelesai = 0, tugasSudahSelesai = 0;
    cout << "==============================" << endl;
    cout << "      LIHAT DAFTAR TUGAS      " << endl;
    cout << "==============================" << endl;
    cout << endl;
    cout << "_____________________________________________________________________________________________________________________________________________________________________" << endl;
    cout << "|       |                                         |                                             |                   |                  |                            |" << endl;
    cout << "|  No.  |              MATA  KULIAH               |                 NAMA  TUGAS                 |     KESULITAN     |     DEADLINE     |           STATUS           |" << endl;
    cout << "|_______|_________________________________________|_____________________________________________|___________________|__________________|____________________________|" << endl;
    for (int i=0; i< jumlahTugas; i++) {
        cout << "| ";
        cout << left << setw(6) << i+1 << "| ";
        cout << left << setw(40) << daftarTugas[i].namaMatkul << "| ";
        cout << left << setw(44) << daftarTugas[i].namaTugas << "| ";

        if (daftarTugas[i].tingkatKesulitan==1) {
            cout << left << setw(18) << "MUDAH";
        }else if (daftarTugas[i].tingkatKesulitan==2) {
            cout << left << setw(18) << "SEDANG";
        } else if (daftarTugas[i].tingkatKesulitan==3) {
            cout << left << setw(18) << "SULIT";
        }
        cout<< "| ";
        cout << left << setw(17) << daftarTugas[i].deadline << "| ";

        if (daftarTugas[i].status == true) {
            cout << left << setw(27) << "SUDAH SELESAI";
            tugasSudahSelesai++;
        } else {
            cout << left << setw(27) << "BELUM SELESAI";
            tugasBelumSelesai++;
        }
        cout << '|' << endl;
    }
    cout << "|_______|_________________________________________|_____________________________________________|___________________|__________________|____________________________|" << endl;
    cout << endl;
    cout << "Jumlah tugas yang sudah diselesaikan = " << tugasSudahSelesai << endl;
    cout << "Jumlah tugas yang belum diselesaikan = " << tugasBelumSelesai << endl;
    
}

void searchingTugas() {
    string inputCari;
    cout << "==============================" << endl;
    cout << "       SEARCHING TUGAS        " << endl;
    cout << "==============================" << endl;
    cout << endl;
    cin.ignore();
    cout << "Cari mata kuliah : "; getline(cin, inputCari);
    if (searchMatkul(daftarTugas, inputCari, jumlahTugas)) {
        cout << "Matkul ditemukan!" << endl;
    } else {
        cout << "Matkul tidak ditemukan!" << endl;
        return;
    }
    cout << "Nama tugas yang dicari : "; getline(cin, inputCari);
    if (searchTugas(daftarTugas, inputCari, jumlahTugas)) {
        cout << "Tugas ditemukan!" << endl;
        for (int i=0; i<jumlahTugas; i++) {
            if (stringToUpper(daftarTugas[i].namaTugas) == stringToUpper(inputCari)) {
                cout << "Mata Kuliah : " << daftarTugas[i].namaMatkul << endl;
                cout << "Nama tugas : " << daftarTugas[i].namaTugas << endl;
                cout << "Tingkat kesulitan : ";
                if (daftarTugas[i].tingkatKesulitan==1) {
                    cout << "Mudah" << endl;
                } else if (daftarTugas[i].tingkatKesulitan==2) {
                    cout << "Sedang" << endl;
                } else if (daftarTugas[i].tingkatKesulitan==3) {
                    cout << "Sulit" << endl;
                }
                cout << "Deadline : " << daftarTugas[i].deadline << endl;
                cout << "Status : ";
                if (daftarTugas[i].status==true) {
                    cout << "SUDAH SELESAI" << endl;
                } else {
                    cout << "BELUM SELESAI" << endl;
                }
                break;
            }
        }
    } else {
        cout << "Tugas tidak ditemukan!" << endl;
    }
}

void sortingTugas() {
    int pilihSort, metodeSort;
    cout << "==============================" << endl;
    cout << "        SORTING TUGAS         " << endl;
    cout << "==============================" << endl;
    cout << endl;
    cout << "Sorting berdasarkan : " << endl;
    cout << "1. Mata Kuliah" << endl;
    cout << "2. Nama tugas" << endl;
    cout << "3. Tingkat kesulitan" << endl;
    cout << "4. Deadline" << endl;
    cout << "5. Status" << endl;
    do {
        cout << "Pilih => "; cin >> pilihSort;
        if (pilihSort<1 || pilihSort>5) cout << "input tidak valid!" << endl;
    } while (pilihSort < 1 || pilihSort > 5);
    cout << endl;
    cout << "Metode Sorting : " << endl;
    cout << "1. Ascending" << endl;
    cout << "2. Descending" << endl;
    do{
        cout << "Pilih => "; cin >> metodeSort;
    } while (metodeSort<1 || metodeSort>2); 

    for (int i=0; i<jumlahTugas-1; i++) {
        for (int j=0; j<jumlahTugas-i-1; j++) {
            bool swapNeeded = false;
            if (metodeSort==1) {
                if (pilihSort==1) {
                    if (daftarTugas[j].namaMatkul > daftarTugas[j+1].namaMatkul) swapNeeded = true;
                } else if (pilihSort==2) {
                    if (daftarTugas[j].namaTugas > daftarTugas[j+1].namaTugas) swapNeeded = true;
                } else if (pilihSort==3) {
                    if (daftarTugas[j].tingkatKesulitan > daftarTugas[j+1].tingkatKesulitan) swapNeeded = true;
                } else if (pilihSort==4) {
                    if (daftarTugas[j].deadline > daftarTugas[j+1].deadline) swapNeeded = true;
                } else if (pilihSort==5) {
                    if (daftarTugas[j].status > daftarTugas[j+1].status) swapNeeded = true;
                }
            } else if (metodeSort==2) {
                if (pilihSort==1) {
                    if (daftarTugas[j].namaMatkul < daftarTugas[j+1].namaMatkul) swapNeeded = true;
                } else if (pilihSort==2) {
                    if (daftarTugas[j].namaTugas < daftarTugas[j+1].namaTugas) swapNeeded = true;
                } else if (pilihSort==3) {
                    if (daftarTugas[j].tingkatKesulitan < daftarTugas[j+1].tingkatKesulitan) swapNeeded = true;
                } else if (pilihSort==4) {
                    if (daftarTugas[j].deadline < daftarTugas[j+1].deadline) swapNeeded = true;
                } else if (pilihSort==5) {
                    if (daftarTugas[j].status < daftarTugas[j+1].status) swapNeeded = true;
                }
            }
            if(swapNeeded) {
                tukar(&daftarTugas[j], &daftarTugas[j+1]);
            }
        }
    }
    simpanKeFile();
    cout << "Tugas berhasil disorting, silahkan ke menu LIHAT DATA" << endl;
}

void finishTugas() {
    string cariNama;
    cout << "==============================" << endl;
    cout << "      SELESAIKAN  TUGAS       " << endl;
    cout << "==============================" << endl;
    cout << endl;
    cin.ignore();
    cout << "Cari mata kuliah => "; getline(cin, cariNama);
    if (searchMatkul(daftarTugas, cariNama, jumlahTugas)) {
        cout << "Daftar tugas mata kuliah " << cariNama << " :" << endl;
        for (int i=0; i<jumlahTugas; i++) {
            if (stringToUpper(daftarTugas[i].namaMatkul)==stringToUpper(cariNama)){
                cout << daftarTugas[i].namaTugas << ", Status : ";
                if (daftarTugas[i].status==true) cout << "SUDAH SELESAI" << endl;
                else cout << "BELUM SELESAI" << endl;
            }
        }
    } else {
        cout << "data tidak ditemukan!" << endl;
        return;
    }
    cout << "\nTugas yang ingin diselesaikan => "; getline(cin, cariNama);
    if (searchTugas(daftarTugas, cariNama, jumlahTugas)) {
        for (int i=0; i<jumlahTugas; i++) {
            if (stringToUpper(daftarTugas[i].namaTugas)==stringToUpper(cariNama)) {
                daftarTugas[i].status = true;
                cout << "Tugas berhasil diselesaikan!" << endl;
                simpanKeFile();
                break;
            }
        }
    } else {
        cout << "Tugas tidak ditemukan!" << endl;
    }
}

void editTugas() {
    string cariNama;
    cout << "==============================" << endl;
    cout << "         EDIT  TUGAS          " << endl;
    cout << "==============================" << endl;
    cout << endl;
    cin.ignore();
    cout << "Cari mata kuliah => "; getline(cin, cariNama);
    if (searchMatkul(daftarTugas, cariNama, jumlahTugas)) {
        cout << "Daftar tugas mata kuliah " << cariNama << " :" << endl;
        for (int i=0; i<jumlahTugas; i++) {
            if (stringToUpper(daftarTugas[i].namaMatkul)==stringToUpper(cariNama)){
                cout << daftarTugas[i].namaTugas << endl;
            }
        }
    } else {
        cout << "Data tidak ditemukan!" << endl;
        return;
    }
    cout << "\nTugas yang ingin diedit => "; getline(cin, cariNama);
    if (searchTugas(daftarTugas, cariNama, jumlahTugas)) {
        cout << "Data ditemukan!" << endl;
        for (int i=0; i<jumlahTugas; i++) {
            if (stringToUpper(daftarTugas[i].namaTugas) == stringToUpper(cariNama)) {
                cout << "Mata kuliah : " << daftarTugas[i].namaMatkul << endl;
                cout << "Nama tugas : " << daftarTugas[i].namaTugas << endl;
                cout << "Tingkat kesulitan : ";
                if (daftarTugas[i].tingkatKesulitan==1) {
                    cout << "Mudah" << endl;
                } else if (daftarTugas[i].tingkatKesulitan==2) {
                    cout << "Sedang" << endl;
                } else if (daftarTugas[i].tingkatKesulitan==3) {
                    cout << "Sulit" << endl;
                }
                cout << "Deadline : " << daftarTugas[i].deadline << endl;
                cout << "Status : ";
                if (daftarTugas[i].status==true) {
                    cout << "SUDAH SELESAI" << endl;
                } else {
                    cout << "BELUM SELESAI" << endl;
                }

                cout << "\nDiedit menjadi : " << endl;
                string namaBaru;
                cout << "Nama Matkul => "; getline(cin, daftarTugas[i].namaMatkul);
                bool duplicate;
                do {
                    duplicate = false;
                    cout << "Nama tugas => "; getline(cin, namaBaru);
                    for (int j=0; j<jumlahTugas; j++) {
                        if (i!=j && stringToUpper(daftarTugas[j].namaTugas)==stringToUpper(namaBaru)) {
                            duplicate=true;
                            cout << "Tugas sudah terdaftar! Gunakan nama lain!" << endl;
                            break;
                        }
                    }
                } while (duplicate);
                daftarTugas[i].namaTugas = namaBaru;
                do {
                    cout << "Tingkat Kesulitan : " << endl; 
                    cout << "1. Mudah" << endl;
                    cout << "2. Sedang" << endl;
                    cout << "3. Sulit" << endl;
                    cout << "Pilih => ";
                    cin >> daftarTugas[i].tingkatKesulitan;
                    if (daftarTugas[i].tingkatKesulitan <1 || daftarTugas[i].tingkatKesulitan>3) {
                        cout << "input tidak valid!" << endl;
                    }
                } while (daftarTugas[i].tingkatKesulitan <1 || daftarTugas[i].tingkatKesulitan>3);
                cin.ignore();
                cout << "Deadline pengumpulan (YY-MM-DD) => "; getline(cin, daftarTugas[i].deadline); 
                simpanKeFile();
                break;
            }
        }
        cout << "Data berhasil diedit!" << endl;
    } else {
        cout << "Tugas tidak ditemukan!" << endl;
    }
}

void hapusTugas() {
    string cariNama;
    cout << "==============================" << endl;
    cout << "         HAPUS TUGAS          " << endl;
    cout << "==============================" << endl;
    cout << endl;
    cin.ignore();
    cout << "Cari mata kuliah => "; getline(cin, cariNama);
    if (searchMatkul(daftarTugas, cariNama, jumlahTugas)) {
        cout << "Daftar tugas mata kuliah " << cariNama << " :" << endl;
        for (int i=0; i<jumlahTugas; i++) {
            if (stringToUpper(daftarTugas[i].namaMatkul)==stringToUpper(cariNama)) {
                cout << daftarTugas[i].namaTugas << endl;
            }
        }
    } else {
        cout << "Data tidak ditemukan!" << endl;
        return;
    }
    cout << "\nTugas yang ingin dihapus => "; getline(cin, cariNama);
    if (searchTugas(daftarTugas, cariNama, jumlahTugas)) {
        cout << "Tugas ditemukan!" << endl;
        int indexDihapus = -1;
        for (int i=0; i<jumlahTugas; i++) {
            if (stringToUpper(daftarTugas[i].namaTugas)==stringToUpper(cariNama)){
                indexDihapus = i;
                break;

            }
        }
        for (int i=indexDihapus; i<jumlahTugas-1; i++) {
            daftarTugas[i] = daftarTugas[i+1];
        }
        cout << "Tugas berhasil dihapus!" << endl;
        jumlahTugas--;
        simpanKeFile();
    } else {
        cout << "Tugas tidak ditemukan!" << endl;
    }
}

void exitProgram() {
    cout << "$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$" << endl;
    cout << "$$                                 $$" << endl;
    cout << "$$   SELAMAT BERJUANG, SUKSESS!!   $$" << endl;
    cout << "$$           THANK   YOU           $$" << endl;
    cout << "$$                                 $$" << endl;
    cout << "$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$" << endl;
}

int main () {
    string tempNama1, tempNama2, temp3; 
    ifstream file ("quest.txt");
    if (file.is_open()){
        while (jumlahTugas < 1000 && file >> tempNama1 >> tempNama2 >> daftarTugas[jumlahTugas].tingkatKesulitan >> temp3 >> daftarTugas[jumlahTugas].status) {
            daftarTugas[jumlahTugas].namaMatkul = underToSpace(tempNama1);
            daftarTugas[jumlahTugas].namaTugas = underToSpace(tempNama2);
            daftarTugas[jumlahTugas].deadline = underToSpace(temp3);
            jumlahTugas++;
        }
    }
    file.close();
   
    int pilihMenu;
    cout << endl;
    char kembali;
    do {
        system("cls");
        cout << setfill(' ') << setw(50) << "SISTEM PENCATATAN TUGAS"  << endl;
        cout << setfill('-') << setw(50) << '-' << endl;
        cout << setfill(' ');
        cout << endl;
        cout << "||====================================||" << endl;
        cout << "||             MAIN  MENU             ||" << endl;
        cout << "||====================================||" << endl;
        cout << endl;
        cout << "1. Tambah Tugas" << endl;
        cout << "2. Lihat Tugas" << endl;
        cout << "3. Searching Tugas" << endl;
        cout << "4. Sorting Tugas" << endl;
        cout << "5. Selesaikan Tugas" << endl;
        cout << "6. Edit Tugas" << endl;
        cout << "7. Hapus Tugas" << endl;
        cout << "0. Exit" << endl;
        cout << endl;
        cout << "Pilih Menu => "; cin >>pilihMenu;
        system("cls");

        switch (pilihMenu) {
            case 1 : tambahTugas();
                break;
            case 2 : lihatTugas();
                break;
            case 3 : searchingTugas();
                break;
            case 4 : sortingTugas();
                break;
            case 5 : finishTugas();
                break;
            case 6 : editTugas();
                break;
            case 7 : hapusTugas();
                break;
            case 0 : exitProgram(); return 0;
                break;
            default : cout << "Menu tidak tersedia!" << endl;
                break;
        }
        cout << "\nKembali ke menu? (Y/N) => "; cin >> kembali;
    } while (kembali=='Y' || kembali=='y');
    system("cls");
    exitProgram();
    return 0;
}

