
#include <iostream>
#include <fstream>    
#include <string>
#include <cmath>      
#include <cstring>    
#include <ctime>      
#include <cstdint>    
using namespace std;

//konstanta
const int    JUMLAH_TOPIK   = 7;
const int    JUMLAH_NUTRISI = 5;      
const int    JUMLAH_MAKRO   = 3;      
const int    JUMLAH_PORSI   = 9;
const int    JUMLAH_HARI    = 3;
const int    JUMLAH_TIPS    = 5;
const double BATAS_GULA     = 50.0;   
const double BATAS_GARAM    = 5.0;    
const int    MAX_MINGGU     = 12;
const int    TARGET_GELAS   = 8;
const int    MAX_GELAS      = 20;
const int    ML_PER_GELAS   = 250;
const string FILE_RIWAYAT   = "data/riwayat.txt";   
const string FILE_AIR       = "data/gelas.txt";     

const string TOPIK[JUMLAH_TOPIK] = {
    "Karbohidrat", "Protein", "Lemak", "Vitamin", "Kalsium", "Serat", "Air"
};
const string FILE_MATERI[JUMLAH_TOPIK] = {
    "data/materi/karbohidrat.txt", "data/materi/protein.txt",
    "data/materi/lemak.txt",       "data/materi/vitamin.txt",
    "data/materi/kalsium.txt",     "data/materi/serat.txt",
    "data/materi/air.txt"
};
const string FILE_MENU[JUMLAH_HARI] = {
    "data/menu/hari1.txt", "data/menu/hari2.txt", "data/menu/hari3.txt"
};
const string NAMA_NUTRISI[JUMLAH_NUTRISI] = {
    "Karbohidrat", "Protein", "Lemak", "Gula", "Garam"
};
const string TIPS[JUMLAH_TIPS] = {
    "Minum kira-kira 8 gelas air sehari agar tubuh tetap segar.",
    "Sarapan sebelum beraktivitas membantu kamu lebih fokus.",
    "Tidur 7-8 jam membantu menjaga metabolisme dan nafsu makan.",
    "Jalan kaki 30 menit sehari baik untuk jantung dan stamina.",
    "Gula maksimal 4 sdm dan garam maksimal 1 sdt per hari!"
};

/* ---------------- STRUCT (BONUS) ---------------- */
struct Profil {
    string nama;
    double tb;         
    double bb;          
    double bmi;
    string kategori;
    int    umur;
    char   gender;      
};
struct Takaran {
    double gram[JUMLAH_NUTRISI];   
};
struct Porsi {
    string nama;                    
    double berat;                   
    double gizi[JUMLAH_NUTRISI];    
};

/* urutan gizi: karbo, protein, lemak, gula, garam */
const Porsi PORSI[JUMLAH_PORSI] = {
    {"1 piring nasi putih",          150, {60.0,  4.5,  0.5,  0.0, 0.0}},
    {"1 potong ayam goreng",          50, { 0.0, 13.0,  7.0,  0.0, 0.5}},
    {"1 butir telur rebus",           55, { 0.5,  7.0,  6.0,  0.0, 0.2}},
    {"1 potong tempe goreng",         50, { 6.0, 10.0, 10.0,  0.0, 0.3}},
    {"1 potong tahu goreng",          50, { 2.0,  5.0,  5.0,  0.0, 0.3}},
    {"1 mangkuk sayur bening",       100, { 4.0,  1.5,  0.2,  1.0, 0.8}},
    {"1 buah pisang",                100, {25.0,  1.0,  0.3, 12.0, 0.0}},
    {"1 gelas teh manis",            200, {13.0,  0.0,  0.0, 13.0, 0.0}},
    {"1 bungkus mi instan",           80, {52.0,  8.0, 15.0,  4.0, 4.0}}
};

//prototipe
void     garis();
void     judulTengah(const string &teks, int lebar);
void     kepala(const string &judul);
string   to_string_char(int angka);
string   teksAngka(double x, int desimal);
string   padKanan(string s, int lebar);
string   padKiri (string s, int lebar);
double   inputRentang(const string &label, double minimal, double maksimal);
int      inputBulat(const string &label, int minimal, int maksimal);
string   inputTeks(const string &label);
char     inputGender();
void     jedaEnter();
uint32_t angkaAcak(uint32_t &seed);
void     tipsHarian();
void     bacaFile(const string &namaFile);
double   hitungBMI(double tbCm, double bbKg);
string   kategoriBMI(double bmi);
double   bbUntukBMI(double tbCm, double bmi);
double   hitungBMR(char gender, double bbKg, double tbCm, int umur);
double   faktorAktivitas(int aktivitas);
double   totalAsupan(const double* g, int n);                        
void     rencanaBB(double berat, double target, int m, int arah);    
void     isiProfil(Profil* p);                                       
void     pilihPorsi(double* total);                                  
void     ketahuiGizi();
void     takarGizi();
void     cekTBIdeal();
void     cekBMR();
void     trackerAir(int* gelas);                                     
void     menuDiet();
void     konversiPorsi();
string   tanggalHariIni();
void     simpanData(const string &menu, const string &isi);
void     simpanGelas(int jumlah);
int      muatGelas();
void     lihatRiwayat();

//ut.tampilan
void garis() { for (int i = 0; i < 52; i++) cout << "="; cout << "\n"; }

void judulTengah(const string &teks, int lebar) {       
    int kiri = (lebar - (int) strlen(teks.c_str())) / 2;
    for (int i = 0; i < kiri; i++) cout << " ";
    cout << teks << "\n";
}
void kepala(const string &judul) {
    cout << "\n"; garis();
    judulTengah(judul, 52);
    garis();
}

/* ubah int -> string dengan loop + char('0' + digit) */
string to_string_char(int angka) {
    if (angka == 0) return "0";
    bool neg = (angka < 0);
    if (neg) angka = -angka;
    string hasil = "";
    while (angka > 0) {
        int digit = angka % 10;                  
        hasil = char('0' + digit) + hasil;       
        angka /= 10;                             
    }
    if (neg) hasil = "-" + hasil;
    return hasil;
}

/* ubah double -> string dengan N desimal, TANPA iomanip */
string teksAngka(double x, int desimal) {
    bool neg = (x < 0); if (neg) x = -x;
    double p = 1.0;
    for (int i = 0; i < desimal; i++) p *= 10.0;
    long long n = (long long) floor(x * p + 0.5);
    string hasil = "";
    if (n == 0) hasil = "0";
    while (n > 0) { hasil = (char)('0' + n % 10) + hasil; n /= 10; }
    if (desimal > 0) {
        while ((int) hasil.size() <= desimal) hasil = "0" + hasil;
        hasil.insert(hasil.size() - desimal, ".");
    }
    if (neg) hasil = "-" + hasil;
    return hasil;
}
string padKanan(string s, int lebar) { while ((int) s.size() < lebar) s += " "; return s; }
string padKiri (string s, int lebar) { while ((int) s.size() < lebar) s = " " + s; return s; }

/* ================== INPUT (validasi = kondisional + perulangan) ================== */
double inputRentang(const string &label, double minimal, double maksimal) {
    double x = 0;
    while (true) {
        cout << label;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            if (x >= minimal && x <= maksimal) return x;
            cout << "  [!] Masukkan angka " << teksAngka(minimal, 0)
                 << " sampai " << teksAngka(maksimal, 0) << ".\n";
        } else {
            if (cin.eof()) return minimal;      
            cout << "  [!] Input harus angka, coba lagi.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}
int inputBulat(const string &label, int minimal, int maksimal) {
    return (int) inputRentang(label, minimal, maksimal);
}
string inputTeks(const string &label) {
    string s;
    cout << label;
    getline(cin, s);
    if (s.empty()) s = "Sahabat Sehat";
    return s;
}
char inputGender() {
    string s;
    while (true) {
        cout << "  Gender (L/P): ";
        if (!getline(cin, s)) return 'L';
        if (s == "L" || s == "l") return 'L';
        if (s == "P" || s == "p") return 'P';
        cout << "  [!] Ketik L atau P.\n";
    }
}
void jedaEnter() {
    cout << "  (Tekan ENTER untuk lanjut) ";
    string s; getline(cin, s);
}

//angka acak manual
uint32_t angkaAcak(uint32_t &seed) {        
    seed = seed * 1664525u + 1013904223u;
    return seed;
}
void tipsHarian() {
    uint32_t seed = (uint32_t) time(0);
    int i = (int) ((angkaAcak(seed) >> 16) % JUMLAH_TIPS);  
    cout << "  Tips hari ini : " << TIPS[i] << "\n";
}

//file baca materi
void bacaFile(const string &namaFile) {
    ifstream file(namaFile.c_str());
    if (!file.is_open()) {
        cout << "  [!] File '" << namaFile << "' tidak ditemukan.\n";
        cout << "      Pastikan folder data ada di sebelah program.\n";
        return;
    }
    string baris;
    while (getline(file, baris)) cout << baris << "\n";
    file.close();
}

//simpan dan baca data
string tanggalHariIni() {                        
    time_t sekarang = time(0);
    char teks[11];
    strftime(teks, sizeof(teks), "%Y-%m-%d", localtime(&sekarang));
    return teks;
}
void simpanData(const string &menu, const string &isi) {
    ofstream file(FILE_RIWAYAT.c_str(), ios::app);   
    file << tanggalHariIni() << " | " << menu << " | " << isi << "\n";
    file.close();
    if (file.fail()) cout << "\n  [!] Gagal menyimpan. Cek folder data.\n";
    else             cout << "\n  [v] Data tersimpan.\n";
}
void simpanGelas(int jumlah) {
    ofstream file(FILE_AIR.c_str());                 
    file << tanggalHariIni() << "\n" << jumlah << "\n";
    file.close();
    if (file.fail()) cout << "  [!] Gagal menyimpan jumlah gelas.\n";
}
int muatGelas() {                                
    ifstream file(FILE_AIR.c_str());
    string tanggal;
    int jumlah = 0;
    if (getline(file, tanggal) && tanggal == tanggalHariIni() && file >> jumlah
        && jumlah >= 0 && jumlah <= MAX_GELAS)
        return jumlah;
    return 0;
}
void lihatRiwayat() {
    kepala("RIWAYAT DATA TERSIMPAN");
    ifstream file(FILE_RIWAYAT.c_str());
    string baris;
    int jumlah = 0;
    while (getline(file, baris)) { cout << "  " << baris << "\n"; jumlah++; }
    if (jumlah == 0) cout << "  Belum ada data tersimpan.\n";
    else             cout << "\n  Total catatan: " << to_string_char(jumlah) << "\n";
    jedaEnter();
}

//rumus
double hitungBMI(double tbCm, double bbKg) { return bbKg / pow(tbCm / 100.0, 2); }
double bbUntukBMI(double tbCm, double bmi) { return bmi * pow(tbCm / 100.0, 2); }

string kategoriBMI(double bmi) {
    if      (bmi < 18.5) return "Si Ringan - berat badan kurang";
    else if (bmi < 25.0) return "Si Seimbang - berat badan ideal";
    else if (bmi < 27.0) return "Si Berisi - berat badan berlebih";
    else                 return "Perlu Perhatian Ekstra - obesitas";
}

/* BMR rumus Mifflin-St Jeor (orang dewasa) */
double hitungBMR(char gender, double bbKg, double tbCm, int umur) {
    double dasar = 10.0 * bbKg + 6.25 * tbCm - 5.0 * umur;
    return (gender == 'L') ? dasar + 5.0 : dasar - 161.0;
}
double faktorAktivitas(int aktivitas) {
    switch (aktivitas) {
        case 1:  return 1.375;   
        case 3:  return 1.725;   
        default: return 1.55;    
    }
}

//rekursif dan pointer
double totalAsupan(const double* g, int n) {
    if (n == 0) return 0.0;                                  
    return *(g + (n - 1)) + totalAsupan(g, n - 1);           
}
void rencanaBB(double berat, double target, int minggu, int arah) {
    bool selesai = (arah < 0) ? (berat <= target) : (berat >= target);
    if (selesai) {
        cout << "   - Minggu " << minggu << " : TARGET TERCAPAI ("
             << teksAngka(target, 1) << " kg)!\n";
        return;
    }
    if (minggu > MAX_MINGGU) {
        cout << "   - ... lanjutkan pola yang sama sampai "
             << teksAngka(target, 1) << " kg\n";
        return;
    }
    cout << "   - Minggu " << minggu << " : " << teksAngka(berat, 1) << " kg\n";
    rencanaBB(berat + 0.5 * arah, target, minggu + 1, arah); 
}

//data diri
void isiProfil(Profil* p) {
    p->nama     = inputTeks("  Nama kamu   : ");
    p->gender   = inputGender();
    p->umur     = inputBulat("  Umur (18-78): ", 18, 78);
    p->tb       = inputRentang("  Tinggi (cm) : ", 100, 250);
    p->bb       = inputRentang("  Berat (kg)  : ", 30, 300);
    p->bmi      = hitungBMI(p->tb, p->bb);
    p->kategori = kategoriBMI(p->bmi);
}

//pilihan makanan dan takaran
void pilihPorsi(double* total) {
    double beratTotal = 0;
    for (int i = 0; i < JUMLAH_NUTRISI; i++) total[i] = 0;

    cout << "\n  Daftar porsi rumahan (perkiraan):\n";
    for (int i = 0; i < JUMLAH_PORSI; i++)
        cout << "   " << (i + 1) << ". " << padKanan(PORSI[i].nama, 26)
             << "= " << teksAngka(PORSI[i].berat, 0) << " g\n";
    cout << "   0. Selesai\n";

    while (true) {
        int pilih = inputBulat("  Makanan nomor (0 = selesai): ", 0, JUMLAH_PORSI);
        if (pilih == 0) break;
        double jumlah = inputRentang("  Berapa porsi? ", 0, 20);
        const Porsi* p = &PORSI[pilih - 1];
        beratTotal += p->berat * jumlah;
        for (int i = 0; i < JUMLAH_NUTRISI; i++) total[i] += p->gizi[i] * jumlah;
        cout << "   + " << p->nama << " x " << teksAngka(jumlah, 1)
             << " = " << teksAngka(p->berat * jumlah, 0) << " g\n";
    }

    cout << "\n  Total berat makanan : " << teksAngka(beratTotal, 0) << " g\n";
    cout << "  Perkiraan kandungan gizinya:\n";
    for (int i = 0; i < JUMLAH_NUTRISI; i++)
        cout << "   - " << padKanan(NAMA_NUTRISI[i], 12) << ": "
             << teksAngka(total[i], 1) << " g\n";
}

// ketahui tentang gizi
void ketahuiGizi() {
    int pilih;
    do {
        kepala("AYO KETAHUI APA ITU GIZI!");
        bacaFile("data/materi/pengantar.txt");
        for (int i = 0; i < JUMLAH_TOPIK; i++)
            cout << "  " << (i + 1) << ". Apa itu " << TOPIK[i] << "?\n";
        cout << "  0. Kembali ke beranda\n";
        pilih = inputBulat("  Pilih materi (0-" + to_string_char(JUMLAH_TOPIK) + "): ",
                           0, JUMLAH_TOPIK);
        if (pilih != 0) {
            kepala("APA ITU " + TOPIK[pilih - 1] + "?");
            bacaFile(FILE_MATERI[pilih - 1]);
            cout << "\n";
            jedaEnter();
        }
    } while (pilih != 0);
}

//takar gizi
void takarGizi() {
    kepala("TAKAR GIZI MU UNTUK LEBIH SEHAT & FIT");

    Profil pr;                       
    isiProfil(&pr);                  

    cout << "\n  --> BMI kamu : " << teksAngka(pr.bmi, 1)
         << "  (" << pr.kategori << ")\n";

    int aktivitas = inputBulat("  Aktivitas harian (1=ringan 2=sedang 3=berat): ", 1, 3);

    /* di luar rentang normal -> acuan kalori pakai BB ideal (BMI 22) */
    bool pakaiIdeal = (pr.bmi < 18.5 || pr.bmi >= 27.0);
    double bbAcuan  = pakaiIdeal ? bbUntukBMI(pr.tb, 22.0) : pr.bb;
    double kalori   = hitungBMR(pr.gender, bbAcuan, pr.tb, pr.umur)
                      * faktorAktivitas(aktivitas);
    cout << "\n  Kebutuhan kalori harianmu ~ " << teksAngka(kalori, 0) << " kkal\n";
    if (pakaiIdeal) cout << "  (dihitung dari BB IDEAL)\n";

    cout << "\n  Cara mengisi asupan hari ini:\n";
    cout << "   1. Pilih porsi rumahan (mudah)\n";
    cout << "   2. Isi gram nutrisi sendiri\n";
    int cara = inputBulat("  Pilih (1-2): ", 1, 2);

    Takaran t;
    double* p = t.gram;              
    if (cara == 1) {
        pilihPorsi(p);
    } else {
        for (int i = 0; i < JUMLAH_NUTRISI; i++)
            *(p + i) = inputRentang("   - " + NAMA_NUTRISI[i] + " (g): ", 0, 2000);
    }

    double totalG = totalAsupan(p, JUMLAH_MAKRO);             
    double kkalIn = p[0] * 4.0 + p[1] * 4.0 + p[2] * 9.0;

    /* karbo 60%, protein 15%, lemak 25% dari kalori */
    double ideal[JUMLAH_NUTRISI];
    ideal[0] = kalori * 0.60 / 4.0;
    ideal[1] = kalori * 0.15 / 4.0;
    ideal[2] = kalori * 0.25 / 9.0;
    ideal[3] = BATAS_GULA;
    ideal[4] = BATAS_GARAM;

    kepala("HASIL ANALISIS - " + pr.nama);
    cout << "  " << padKanan("Nutrisi", 12) << "| " << padKiri("Asupan", 9)
         << " | " << padKiri("Ideal", 9) << " | Status\n";
    cout << "  ----------------------------------------------------------\n";

    int jumlahTepat = 0;
    for (int i = 0; i < JUMLAH_NUTRISI; i++) {
        string status;
        double selisih = fabs(t.gram[i] - ideal[i]);
        if (i < JUMLAH_MAKRO) {                               
            if (selisih <= ideal[i] * 0.1) { status = "PAS!"; jumlahTepat++; }
            else if (t.gram[i] > ideal[i]) status = "kelebihan " + teksAngka(selisih, 1) + " g";
            else                           status = "kurang "    + teksAngka(selisih, 1) + " g";
        } else {                                              
            if (t.gram[i] <= ideal[i]) { status = "AMAN"; jumlahTepat++; }
            else status = "kelebihan " + teksAngka(selisih, 1) + " g";
        }
        cout << "  " << padKanan(NAMA_NUTRISI[i], 12)
             << "| " << padKiri(teksAngka(t.gram[i], 1) + " g", 9)
             << " | " << padKiri(teksAngka(ideal[i], 1) + " g", 9)
             << " | " << status << "\n";
    }
    cout << "  ----------------------------------------------------------\n";
    cout << "  Total makro : " << teksAngka(totalG, 1) << " g  =  "
         << teksAngka(kkalIn, 0) << " kkal (kebutuhan " << teksAngka(kalori, 0) << " kkal)\n";

    if (t.gram[3] > BATAS_GULA)  cout << "  [!] Gula berlebih. Kurangi minuman manis ya.\n";
    if (t.gram[4] > BATAS_GARAM) cout << "  [!] Garam berlebih. Waspada tekanan darah tinggi.\n";

    if (jumlahTepat == JUMLAH_NUTRISI)
        cout << "\n  >> Proporsi nutrisi harianmu SUDAH TEPAT! Pertahankan!\n";
    else
        cout << "\n  >> Takaran nutrisimu masih bisa diperbaiki. Semangat!\n";

    if (pr.bmi >= 27.0) {
        cout << "\n  RENCANA MENUJU BB IDEAL (turun 0.5 kg/minggu):\n";
        rencanaBB(pr.bb, bbUntukBMI(pr.tb, 22.0), 0, -1);
    } else if (pr.bmi < 18.5) {
        cout << "\n  RENCANA MENAMBAH BB (naik 0.5 kg/minggu):\n";
        rencanaBB(pr.bb, bbUntukBMI(pr.tb, 22.0), 0, +1);
    }

    string isi = pr.nama + " | " + (pr.gender == 'L' ? "L" : "P")
               + " | umur " + to_string_char(pr.umur)
               + " | TB " + teksAngka(pr.tb, 1) + " | BB " + teksAngka(pr.bb, 1)
               + " | BMI " + teksAngka(pr.bmi, 1)
               + " | butuh " + teksAngka(kalori, 0) + " kkal";
    for (int i = 0; i < JUMLAH_NUTRISI; i++)
        isi += " | " + NAMA_NUTRISI[i] + " " + teksAngka(t.gram[i], 1) + " g";
    simpanData("Takar Gizi", isi);
    jedaEnter();
}

// bb dan tb
void cekTBIdeal() {
    kepala("CEK TB & BB IDEAL");
    double tb  = inputRentang("  Tinggi badan (cm) : ", 100, 250);
    double bb  = inputRentang("  Berat badan (kg)  : ", 30, 300);
    double bmi = hitungBMI(tb, bb);

    cout << "\n  BMI kamu         : " << teksAngka(bmi, 1) << "\n";
    cout << "  Kategori         : " << kategoriBMI(bmi) << "\n";
    cout << "  Rentang BB ideal : " << teksAngka(bbUntukBMI(tb, 18.5), 1) << " - "
         << teksAngka(bbUntukBMI(tb, 25.0), 1) << " kg\n";
    cout << "  Rumus Broca      : " << teksAngka((tb - 100.0) * 0.9, 1) << " kg\n";

    if      (bmi < 18.5) cout << "  >> Yuk tambah porsi bergizi sedikit demi sedikit.\n";
    else if (bmi < 25.0) cout << "  >> BB kamu sudah IDEAL. Mantap, jaga terus!\n";
    else                 cout << "  >> Sedikit di atas rentang ideal. Coba menu Takar Gizi ya!\n";
    simpanData("Cek BB Ideal", "TB " + teksAngka(tb, 1) + " | BB " + teksAngka(bb, 1)
                               + " | BMI " + teksAngka(bmi, 1));
    jedaEnter();
}

// untuk BMR iki
void cekBMR() {
    kepala("HITUNG BMR (ENERGI SAAT ISTIRAHAT)");
    char   gender = inputGender();
    int    umur   = inputBulat("  Umur (18-78): ", 18, 78);
    double tb     = inputRentang("  Tinggi (cm) : ", 100, 250);
    double bb     = inputRentang("  Berat (kg)  : ", 30, 300);
    double bmr    = hitungBMR(gender, bb, tb, umur);

    const string LEVEL[3] = {"Ringan", "Sedang", "Berat"};
    cout << "\n  BMR kamu ~ " << teksAngka(bmr, 0) << " kkal/hari\n";
    cout << "  Perkiraan kebutuhan total menurut aktivitas:\n";
    for (int i = 0; i < 3; i++)
        cout << "   - " << padKanan(LEVEL[i], 8) << ": "
             << teksAngka(bmr * faktorAktivitas(i + 1), 0) << " kkal\n";
    simpanData("BMR", string(gender == 'L' ? "L" : "P") + " | umur " + to_string_char(umur)
                      + " | TB " + teksAngka(tb, 1) + " | BB " + teksAngka(bb, 1)
                      + " | BMR " + teksAngka(bmr, 0) + " kkal");
    jedaEnter();
}

//penghitung gelas air yo
void trackerAir(int* gelas) {
    int pilih;
    do {
        kepala("TRACKER GELAS AIR");
        cout << "  [";
        for (int i = 0; i < TARGET_GELAS; i++) cout << (i < *gelas ? "#" : "-");
        cout << "] " << to_string_char(*gelas) << "/" << to_string_char(TARGET_GELAS)
             << " gelas (" << to_string_char(*gelas * ML_PER_GELAS) << " ml)\n";
        if (*gelas >= TARGET_GELAS)
            cout << "  Target hari ini tercapai, keren!\n";
        else
            cout << "  Kurang " << to_string_char(TARGET_GELAS - *gelas) << " gelas lagi.\n";

        cout << "\n   1. Tambah 1 gelas\n   2. Kurangi 1 gelas\n   3. Reset\n   0. Kembali\n";
        pilih = inputBulat("  Pilih (0-3): ", 0, 3);
        switch (pilih) {
            case 1: if (*gelas < MAX_GELAS) (*gelas)++; break;
            case 2: if (*gelas > 0) (*gelas)--;         break;
            case 3: *gelas = 0;                         break;
        }
        if (pilih != 0) simpanGelas(*gelas);
    } while (pilih != 0);
}

// menu makan MBG
void menuDiet() {
    int pilih;
    do {
        kepala("CONTOH MENU SEIMBANG 3 HARI");
        for (int i = 0; i < JUMLAH_HARI; i++)
            cout << "   " << (i + 1) << ". Hari ke-" << (i + 1) << "\n";
        cout << "   0. Kembali\n";
        pilih = inputBulat("  Pilih hari (0-3): ", 0, JUMLAH_HARI);
        if (pilih != 0) {
            cout << "\n";
            bacaFile(FILE_MENU[pilih - 1]);
            cout << "\n";
            jedaEnter();
        }
    } while (pilih != 0);
}

//porsi(gram)
void konversiPorsi() {
    kepala("KONVERSI PORSI RUMAHAN -> GRAM");
    double total[JUMLAH_NUTRISI];
    pilihPorsi(total);
    string isi = NAMA_NUTRISI[0] + " " + teksAngka(total[0], 1) + " g";
    for (int i = 1; i < JUMLAH_NUTRISI; i++)
        isi += " | " + NAMA_NUTRISI[i] + " " + teksAngka(total[i], 1) + " g";
    simpanData("Porsi", isi);
    jedaEnter();
}

//dashboard
int main() {
    int gelasHariIni = muatGelas();  
    int pilih;
    do {
        kepala("SISTEM APLIKASI HIDUP SEHAT");
        tipsHarian();
        cout << "\n  -------- Pilihan Menu --------\n";
        cout << "   1. Ketahui Tentang Gizi\n";
        cout << "   2. Takar Gizi\n";
        cout << "   3. TB dan BB Ideal\n";
        cout << "   4. Hitung BMR\n";
        cout << "   5. Tracker Gelas Air\n";
        cout << "   6. Menu Makan 3 Hari\n";
        cout << "   7. Porsi Rumahan ke Gram\n";
        cout << "   8. Lihat Riwayat Data\n";
        cout << "   0. Keluar\n";
        pilih = inputBulat("  Pilih menu (0-8): ", 0, 8);
        switch (pilih) {
            case 1: ketahuiGizi();            break;
            case 2: takarGizi();              break;
            case 3: cekTBIdeal();             break;
            case 4: cekBMR();                 break;
            case 5: trackerAir(&gelasHariIni); break;
            case 6: menuDiet();               break;
            case 7: konversiPorsi();          break;
            case 8: lihatRiwayat();           break;
            case 0: cout << "\n  Terima kasih! Jaga pola makan & tetap semangat olahraga!\n";
                    break;
        }
    } while (pilih != 0);
    return 0;
}