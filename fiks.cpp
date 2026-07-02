#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class SlotParkir{
public:
    string plat;
    string jenis;
    int tglMasuk;
    int blnMasuk;
    int thnMasuk;
    int jamMasuk;
    int menitMasuk;
    bool terisi;

    SlotParkir(){
        plat="";
        jenis="";
        tglMasuk=0;
        blnMasuk=0;
        thnMasuk=0;
        jamMasuk=0;
        menitMasuk=0;
        terisi=false;
    }
};

class Riwayat{
public:
    string plat;
    string jenis;
    string keterangan; // "Parkir Biasa" atau "Parkir Inap"
    int biaya;
};

// ==========================================
// FUNGSI BANTU: MENGHITUNG TOTAL HARI SEJAK TAHUN 1
// (dipakai untuk menghitung selisih waktu parkir
//  yang bisa melewati bulan/tahun)
// ==========================================
long hitungTotalHari(int tgl,int bln,int thn){

    static int hariNormal[]={31,28,31,30,31,30,31,31,30,31,30,31};
    static int hariKabisat[]={31,29,31,30,31,30,31,31,30,31,30,31};

    long totalHari=0;

    for(int y=1;y<thn;y++){

        if((y%4==0 && y%100!=0) || (y%400==0))
            totalHari+=366;
        else
            totalHari+=365;
    }

    bool isKabisat=((thn%4==0 && thn%100!=0) || (thn%400==0));
    int *bulanArr=isKabisat?hariKabisat:hariNormal;

    for(int m=0;m<bln-1 && m<12;m++)
        totalHari+=bulanArr[m];

    totalHari+=tgl;

    return totalHari;
}

class Struk{
public:
    string transaksi;
    string jenis;
    string plat;
    int tglMasuk,blnMasuk,thnMasuk;
    int jamMasuk,menitMasuk;
    int tglKeluar,blnKeluar,thnKeluar;
    int jamKeluar,menitKeluar;
    int jam,menit;
    int biaya;
    string operatorParkir;
    string shift;
    string keterangan="Parkir Biasa";
    bool ada=false;
    bool inap=false;
    int hariInap=0;
    int sisaJam=0;
    int tarifInapPerHari=0;
    int biayaFlat=0;
    int biayaLebih=0;

    void tampilkan(){

        cout<<"\n";
        cout<<"=====================================\n";
        cout<<"         STRUK PARKIR \n";
        cout<<"=====================================\n";
        cout<<"Jenis Transaksi : "<<transaksi<<endl;
        cout<<"Jenis Kendaraan : "<<jenis<<endl;
        cout<<"Plat Nomor      : "<<plat<<endl;
        cout<<"Tgl/Jam Masuk   : ";

        if(tglMasuk<10) cout<<"0";
        cout<<tglMasuk<<"/";
        if(blnMasuk<10) cout<<"0";
        cout<<blnMasuk<<"/"<<thnMasuk<<" ";
        if(jamMasuk<10) cout<<"0";
        cout<<jamMasuk<<":";
        if(menitMasuk<10) cout<<"0";
        cout<<menitMasuk<<endl;

        cout<<"Tgl/Jam Keluar  : ";
        if(tglKeluar<10) cout<<"0";
        cout<<tglKeluar<<"/";
        if(blnKeluar<10) cout<<"0";
        cout<<blnKeluar<<"/"<<thnKeluar<<" ";
        if(jamKeluar<10) cout<<"0";
        cout<<jamKeluar<<":";
        if(menitKeluar<10) cout<<"0";
        cout<<menitKeluar<<endl;

        cout<<"Lama Parkir     : "<<jam<<" Jam "<<menit<<" Menit"<<endl;
        cout<<"Keterangan      : "<<keterangan<<endl;

        if(inap){
            cout<<"Hari Penuh      : "<<hariInap<<" Hari x Rp "
                <<tarifInapPerHari<<" = Rp "<<biayaFlat<<endl;

            if(sisaJam>0){
                cout<<"Sisa Jam        : "<<sisaJam
                    <<" Jam = Rp "<<biayaLebih<<endl;
            }
        }

        cout<<"Biaya           : Rp "<<biaya<<endl;
        cout<<"-------------------------------------\n";
        cout<<"Operator        : "<<operatorParkir<<endl;
        cout<<"Shift           : "<<shift<<endl;
        cout<<"-------------------------------------\n";
        cout<<"Tarif parkir sudah termasuk pajak\n";
        cout<<"Hati-hati di jalan\n";
        cout<<"Terima kasih\n";
        cout<<"=====================================\n";
    }

    void simpan(){

        ofstream struk("struk.txt",ios::app);

        struk<<"=====================================\n";
        struk<<"         STRUK PARKIR \n";
        struk<<"=====================================\n";
        struk<<"Jenis Transaksi : "<<transaksi<<endl;
        struk<<"Jenis Kendaraan : "<<jenis<<endl;
        struk<<"Plat Nomor      : "<<plat<<endl;
        struk<<"Tgl/Jam Masuk   : "
             <<tglMasuk<<"/"<<blnMasuk<<"/"<<thnMasuk<<" "
             <<jamMasuk<<":"
             <<menitMasuk<<endl;
        struk<<"Tgl/Jam Keluar  : "
             <<tglKeluar<<"/"<<blnKeluar<<"/"<<thnKeluar<<" "
             <<jamKeluar<<":"
             <<menitKeluar<<endl;
        struk<<"Lama Parkir     : "
             <<jam<<" Jam "<<menit<<" Menit"<<endl;
        struk<<"Keterangan      : "<<keterangan<<endl;

        if(inap){
            struk<<"Hari Penuh      : "<<hariInap<<" Hari x Rp "
                 <<tarifInapPerHari<<" = Rp "<<biayaFlat<<endl;

            if(sisaJam>0){
                struk<<"Sisa Jam        : "<<sisaJam
                     <<" Jam = Rp "<<biayaLebih<<endl;
            }
        }

        struk<<"Biaya           : Rp "<<biaya<<endl;
        struk<<"Operator        : "<<operatorParkir<<endl;
        struk<<"Shift           : "<<shift<<endl;
        struk<<"=====================================\n\n";

        struk.close();
    }

    void cetak(){
        tampilkan();
        simpan();
    }
};

class Petugas;

class Admin{
public:

    bool loginAdmin(){

        string user,pass;

        cout<<"\n===== LOGIN ADMIN =====\n";

        cout<<"Username : ";
        cin>>user;

        cout<<"Password : ";
        cin>>pass;

        return(user=="admin" && pass=="123");
    }

    void laporan(Petugas &p);
};

class DataPetugas{
public:
    string idPetugas;
    string username;
    string password;
    string shift;
};

class Petugas{

public:

    SlotParkir parkir[3][40];
    Riwayat dataRiwayat[100];
    Struk strukTerakhir;
    DataPetugas listPetugas[100];

    int jumlahRiwayat=0;
    int totalMasuk=0;
    int totalMotor=0;
    int totalMobil=0;
    int totalPendapatan=0;
    int jumlahPetugas=0;

    string petugasLoginAktif="";
    string shiftLoginAktif="";

    // ==========================================
    // MEMUAT DATA PETUGAS DARI FILE petugas.txt
    // ==========================================
    void loadPetugas(){

        jumlahPetugas=0;

        ifstream file("petugas.txt");

        if(!file) return;

        while(jumlahPetugas<100 &&
              getline(file,listPetugas[jumlahPetugas].idPetugas)){

            if(listPetugas[jumlahPetugas].idPetugas=="") continue;

            getline(file,listPetugas[jumlahPetugas].username);
            getline(file,listPetugas[jumlahPetugas].password);
            getline(file,listPetugas[jumlahPetugas].shift);

            jumlahPetugas++;
        }

        file.close();
    }

    // ==========================================
    // MENYIMPAN ULANG SELURUH DATA PETUGAS KE FILE
    // ==========================================
    void simpanPetugasFile(){

        ofstream file("petugas.txt");

        for(int i=0;i<jumlahPetugas;i++){

            file<<listPetugas[i].idPetugas<<endl;
            file<<listPetugas[i].username<<endl;
            file<<listPetugas[i].password<<endl;
            file<<listPetugas[i].shift<<endl;
        }

        file.close();
    }

    // ==========================================
    // ADMIN: TAMBAH PETUGAS
    // ==========================================
    void tambahPetugas(){

        loadPetugas();

        if(jumlahPetugas>=100){
            cout<<"\nData petugas penuh!\n";
            return;
        }

        cin.ignore(1000,'\n');

        DataPetugas baru;

        cout<<"\n===== TAMBAH PETUGAS =====\n";

        cout<<"ID Petugas : ";
        getline(cin,baru.idPetugas);

        for(int i=0;i<jumlahPetugas;i++){
            if(listPetugas[i].idPetugas==baru.idPetugas){
                cout<<"ID Petugas sudah digunakan!\n";
                return;
            }
        }

        cout<<"Username   : ";
        getline(cin,baru.username);

        for(int i=0;i<jumlahPetugas;i++){
            if(listPetugas[i].username==baru.username){
                cout<<"Username sudah digunakan!\n";
                return;
            }
        }

        cout<<"Password   : ";
        getline(cin,baru.password);

        int pilihShift;

        cout<<"Pilih Shift Kerja :\n";
        cout<<"1. Pagi\n";
        cout<<"2. Siang\n";
        cout<<"3. Malam\n";
        cout<<"Pilih : ";
        cin>>pilihShift;

        if(pilihShift==1)
            baru.shift="Pagi";
        else if(pilihShift==2)
            baru.shift="Siang";
        else if(pilihShift==3)
            baru.shift="Malam";
        else
            baru.shift="Belum ditentukan";

        listPetugas[jumlahPetugas]=baru;
        jumlahPetugas++;

        simpanPetugasFile();

        cout<<"\nPetugas berhasil ditambahkan.\n";
    }

    // ==========================================
    // ADMIN: HAPUS PETUGAS
    // ==========================================
    void hapusPetugas(){

        loadPetugas();

        if(jumlahPetugas==0){
            cout<<"\nBelum ada data petugas.\n";
            return;
        }

        cout<<"\n===== DAFTAR PETUGAS =====\n";

        for(int i=0;i<jumlahPetugas;i++){

            cout<<i+1<<". ID: "<<listPetugas[i].idPetugas
                <<" | Username: "<<listPetugas[i].username
                <<" | Shift: "<<listPetugas[i].shift<<endl;
        }

        cin.ignore(1000,'\n');

        string cariId;

        cout<<"\nMasukkan ID Petugas yang akan dihapus : ";
        getline(cin,cariId);

        bool ditemukan=false;

        for(int i=0;i<jumlahPetugas;i++){

            if(listPetugas[i].idPetugas==cariId){

                ditemukan=true;

                for(int j=i;j<jumlahPetugas-1;j++){
                    listPetugas[j]=listPetugas[j+1];
                }

                jumlahPetugas--;

                simpanPetugasFile();

                cout<<"\nPetugas dengan ID "<<cariId
                    <<" berhasil dihapus.\n";

                break;
            }
        }

        if(!ditemukan)
            cout<<"\nID Petugas tidak ditemukan.\n";
    }

    bool loginPetugas(){

        string user,pass;

        cout<<"\n===== LOGIN PETUGAS =====\n";

        cout<<"Username : ";
        cin>>user;

        cout<<"Password : ";
        cin>>pass;

        loadPetugas();

        for(int i=0;i<jumlahPetugas;i++){

            if(listPetugas[i].username==user &&
               listPetugas[i].password==pass){

                petugasLoginAktif=listPetugas[i].idPetugas;
                shiftLoginAktif=listPetugas[i].shift;

                cout<<"\nLogin berhasil. Selamat bekerja, ID "
                    <<petugasLoginAktif<<" (Shift "
                    <<shiftLoginAktif<<")\n";

                return true;
            }
        }

        return false;
    }

    void tampilDenah(){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|                    DENAH PARKIR                      |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int terisiLantai=0;

            for(int j=0;j<40;j++){
                if(parkir[i][j].terisi) terisiLantai++;
            }

            cout<<"\n  LANTAI "<<i+1
                <<"   [Terisi: "<<terisiLantai<<"/40"
                <<" | Kosong: "<<(40-terisiLantai)<<"/40]\n";
            cout<<"  ---------------------------------------------------\n";

            for(int j=0;j<40;j++){

                cout<<" [";

                if(j+1<10) cout<<"0";
                cout<<j+1;

                if(parkir[i][j].terisi)
                    cout<<"-X]";
                else
                    cout<<"-K]";

                if((j+1)%8==0)
                    cout<<"\n";
            }

            cout<<"\n";
        }

        cout<<"\n  Keterangan : [K] = Kosong    [X] = Terisi\n";
        cout<<"+=====================================================+\n";
    }

       void kendaraanMasuk(){

    string plat;
    string jenis;

    int lantai;
    int slot;

    cin.ignore(1000,'\n');

    cout<<"\n===== KENDARAAN MASUK =====\n";

    cout<<"Plat Nomor : ";
    getline(cin,plat);

    do{
        cout<<"Jenis Kendaraan (motor/mobil) : ";
        cin>>jenis;

        if(jenis!="motor" && jenis!="mobil"){
            cout<<"Jenis kendaraan tidak valid! Hanya menerima 'motor' atau 'mobil'.\n";
        }

    }while(jenis!="motor" && jenis!="mobil");

    tampilDenah();

    cout<<"Pilih Lantai (1-3) : ";
    cin>>lantai;

    cout<<"Pilih Slot (1-40) : ";
    cin>>slot;

    if(lantai<1 || lantai>3 || slot<1 || slot>40){

        cout<<"Slot tidak valid!\n";
        return;
    }

    lantai--;
    slot--;

    if(parkir[lantai][slot].terisi){

        cout<<"Slot sudah terisi!\n";
        return;
    }

    cout<<"Tanggal Masuk (tgl) : ";
    cin>>parkir[lantai][slot].tglMasuk;

    cout<<"Bulan Masuk (1-12) : ";
    cin>>parkir[lantai][slot].blnMasuk;

    cout<<"Tahun Masuk (mis. 2026) : ";
    cin>>parkir[lantai][slot].thnMasuk;

    cout<<"Jam Masuk : ";
    cin>>parkir[lantai][slot].jamMasuk;

    cout<<"Menit Masuk : ";
    cin>>parkir[lantai][slot].menitMasuk;

    parkir[lantai][slot].plat=plat;
    parkir[lantai][slot].jenis=jenis;
    parkir[lantai][slot].terisi=true;

    totalMasuk++;

    if(jenis=="motor")
        totalMotor++;
    else
        totalMobil++;

    cout<<"\nKendaraan berhasil masuk.\n";
    simpanParkir();
}


   void kendaraanKeluar(){

    string cari;

    cin.ignore(1000,'\n');

    cout<<"\nPlat Kendaraan : ";
    getline(cin,cari);

    bool ditemukan=false;

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(parkir[i][j].terisi &&
               parkir[i][j].plat==cari){

                ditemukan=true;

                int tglKeluar,blnKeluar,thnKeluar;
                int jamKeluar,menitKeluar;
                string transaksi;
                string operatorParkir;
                string shift;

                cout<<"Tanggal Keluar (tgl) : ";
                cin>>tglKeluar;

                cout<<"Bulan Keluar (1-12) : ";
                cin>>blnKeluar;

                cout<<"Tahun Keluar (mis. 2026) : ";
                cin>>thnKeluar;

                cout<<"Jam Keluar : ";
                cin>>jamKeluar;

                cout<<"Menit Keluar : ";
                cin>>menitKeluar;

                cin.ignore(1000,'\n');

                do{
                    cout<<"Jenis Transaksi (cash/card) : ";
                    getline(cin,transaksi);

                    if(transaksi!="cash" && transaksi!="card"){
                        cout<<"Jenis transaksi tidak valid! Hanya menerima 'cash' atau 'card'.\n";
                    }

                }while(transaksi!="cash" && transaksi!="card");

                // Operator & Shift otomatis diambil dari akun
                // petugas yang sedang login, tidak diinput manual
                operatorParkir=petugasLoginAktif;
                shift=shiftLoginAktif;

                long hariMasukAbs=hitungTotalHari(
                    parkir[i][j].tglMasuk,
                    parkir[i][j].blnMasuk,
                    parkir[i][j].thnMasuk);

                long hariKeluarAbs=hitungTotalHari(
                    tglKeluar,blnKeluar,thnKeluar);

                long totalMenitMasuk=
                hariMasukAbs*1440+
                parkir[i][j].jamMasuk*60+
                parkir[i][j].menitMasuk;

                long totalMenitKeluar=
                hariKeluarAbs*1440+
                jamKeluar*60+
                menitKeluar;

                long selisih=totalMenitKeluar-totalMenitMasuk;

                // Jaga-jaga bila data tanggal/jam keluar salah input
                if(selisih<0)
                    selisih=0;

                int jam=selisih/60;
                int menit=selisih%60;

                int totalJam=jam;

                if(menit>0)
                    totalJam++;

                // ==========================================
                // DETEKSI OTOMATIS PARKIR INAP (24 JAM ATAU LEBIH)
                // ==========================================
                bool parkirInap=(totalJam>=24);
                int hariInap=0;
                int sisaJam=0;
                int biayaFlat=0;
                int biayaLebih=0;
                string keterangan="Parkir Biasa";

                int biaya;

                if(!parkirInap){

                    // ===== TARIF NORMAL PER JAM (<24 JAM) =====
                    if(parkir[i][j].jenis=="motor"){

                        if(totalJam<=1)
                            biaya=2000;
                        else
                            biaya=2000+((totalJam-1)*1000);
                    }
                    else{

                        if(totalJam<=1)
                            biaya=3000;
                        else
                            biaya=3000+((totalJam-1)*2000);
                    }
                }
                else{

                    // ===== PARKIR INAP (>=24 JAM) =====
                    // Setiap kelipatan 24 jam penuh dikenakan tarif
                    // flat harian. Sisa jam (kurang dari 24 jam)
                    // dihitung terpisah memakai tarif normal per jam
                    // (mulai dari tarif jam pertama lagi), lalu
                    // dijumlahkan ke biaya flat harian.
                    hariInap=totalJam/24;
                    sisaJam=totalJam%24;

                    int flatRate=(parkir[i][j].jenis=="motor")?15000:25000;
                    biayaFlat=hariInap*flatRate;

                    if(sisaJam>0){

                        if(parkir[i][j].jenis=="motor"){

                            if(sisaJam<=1)
                                biayaLebih=2000;
                            else
                                biayaLebih=2000+((sisaJam-1)*1000);
                        }
                        else{

                            if(sisaJam<=1)
                                biayaLebih=3000;
                            else
                                biayaLebih=3000+((sisaJam-1)*2000);
                        }
                    }

                    biaya=biayaFlat+biayaLebih;

                    keterangan="Parkir Inap";

                    cout<<"\n*** Kendaraan ini terdeteksi PARKIR INAP ("
                        <<hariInap<<" hari";
                    if(sisaJam>0)
                        cout<<" + "<<sisaJam<<" jam";
                    cout<<") ***\n";
                    cout<<"*** Biaya flat harian : "<<hariInap<<" x Rp "
                        <<((parkir[i][j].jenis=="motor")?15000:25000)
                        <<" = Rp "<<biayaFlat<<" ***\n";
                    if(sisaJam>0)
                        cout<<"*** Biaya sisa jam ("<<sisaJam
                            <<" jam) : Rp "<<biayaLebih<<" ***\n";
                    cout<<"*** Total biaya : Rp "<<biaya<<" ***\n";
                }

                cout<<"\nTotal biaya yang harus dibayar : Rp "<<biaya<<endl;

                string konfirmasi;

                do{
                    cout<<"Konfirmasi Pembayaran (ya/tidak) : ";
                    cin>>konfirmasi;

                    if(konfirmasi!="ya" && konfirmasi!="tidak"){
                        cout<<"Input tidak valid! Ketik 'ya' atau 'tidak'.\n";
                    }
                    else if(konfirmasi=="tidak"){
                        cout<<"Pembayaran belum dikonfirmasi, silakan konfirmasi ulang.\n";
                    }

                }while(konfirmasi!="ya");

                cout<<"\nPembayaran dikonfirmasi. Transaksi berhasil.\n";

                totalPendapatan+=biaya;

                dataRiwayat[jumlahRiwayat].plat=
                parkir[i][j].plat;

                dataRiwayat[jumlahRiwayat].jenis=
                parkir[i][j].jenis;

                dataRiwayat[jumlahRiwayat].keterangan=
                keterangan;

                dataRiwayat[jumlahRiwayat].biaya=
                biaya;

                jumlahRiwayat++;

                // ===========================
                // BUAT & CETAK STRUK (class Struk)
                // ===========================

                Struk struk;

                struk.transaksi=transaksi;
                struk.jenis=parkir[i][j].jenis;
                struk.plat=parkir[i][j].plat;
                struk.tglMasuk=parkir[i][j].tglMasuk;
                struk.blnMasuk=parkir[i][j].blnMasuk;
                struk.thnMasuk=parkir[i][j].thnMasuk;
                struk.jamMasuk=parkir[i][j].jamMasuk;
                struk.menitMasuk=parkir[i][j].menitMasuk;
                struk.tglKeluar=tglKeluar;
                struk.blnKeluar=blnKeluar;
                struk.thnKeluar=thnKeluar;
                struk.jamKeluar=jamKeluar;
                struk.menitKeluar=menitKeluar;
                struk.jam=jam;
                struk.menit=menit;
                struk.biaya=biaya;
                struk.operatorParkir=operatorParkir;
                struk.shift=shift;
                struk.keterangan=keterangan;
                struk.ada=true;
                struk.inap=parkirInap;
                struk.hariInap=hariInap;
                struk.sisaJam=sisaJam;
                struk.tarifInapPerHari=(parkir[i][j].jenis=="motor")?15000:25000;
                struk.biayaFlat=biayaFlat;
                struk.biayaLebih=biayaLebih;

                struk.cetak();

                strukTerakhir=struk;

                // kendaraan keluar
                parkir[i][j]=SlotParkir();
                simpanParkir();
                simpanLaporan();

                return;
            }
        }
    }

    if(!ditemukan)
        cout<<"Kendaraan tidak ditemukan.\n";
}


void cariKendaraan(){

    cin.ignore(1000,'\n');

    string cari;

    cout<<"\nMasukkan Plat Nomor : ";
    getline(cin,cari);

    ifstream file("parkir.txt");

    if(!file){

        cout<<"Data parkir tidak tersedia.\n";
        return;
    }

    string baris;
    bool ditemukan=false;

    while(getline(file,baris)){

        if(baris.find("Plat")!=string::npos){

            string plat=baris.substr(baris.find(":")+2);

            string jenis;
            string lantai;
            string slot;
            string tanggal;
            string jam;

            getline(file,jenis);
            getline(file,lantai);
            getline(file,slot);
            getline(file,tanggal);
            getline(file,jam);

            if(plat==cari){

                cout<<"\n===== DATA KENDARAAN =====\n";
                cout<<baris<<endl;
                cout<<jenis<<endl;
                cout<<lantai<<endl;
                cout<<slot<<endl;
                cout<<tanggal<<endl;
                cout<<jam<<endl;

                ditemukan=true;
                break;
            }
        }
    }

    file.close();

    if(!ditemukan)
        cout<<"Kendaraan tidak ditemukan.\n";
}

void menuPetugas(){

    int pilih;

    do{

        cout<<"\n========== MENU PETUGAS ==========\n";
        cout<<"1. Kendaraan Masuk\n";
        cout<<"2. Kendaraan Keluar\n";
        cout<<"3. Cari Kendaraan\n";
        cout<<"4. Lihat Denah Parkir\n";
        cout<<"6. Logout\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:
            kendaraanMasuk();
            break;

        case 2:
            kendaraanKeluar();
            break;

        case 3:
            cariKendaraan();
            break;

        case 4:
            tampilDenah();
            break;

        case 5:
            cout<<"\nLogout berhasil.\n";
            break;

        default:
            cout<<"\nMenu tidak tersedia.\n";
        }

    }while(pilih!=6);
}
void simpanParkir(){

    ofstream file("parkir.txt");

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(parkir[i][j].terisi){

                file<<"Plat    : "<<parkir[i][j].plat<<endl;
                file<<"Jenis   : "<<parkir[i][j].jenis<<endl;
                file<<"Lantai  : "<<i+1<<endl;
                file<<"Slot    : "<<j+1<<endl;

                file<<"Tanggal Masuk : "
                    <<parkir[i][j].tglMasuk<<"/"
                    <<parkir[i][j].blnMasuk<<"/"
                    <<parkir[i][j].thnMasuk<<endl;

                file<<"Jam Masuk : ";

                if(parkir[i][j].jamMasuk<10)
                    file<<"0";

                file<<parkir[i][j].jamMasuk<<":";

                if(parkir[i][j].menitMasuk<10)
                    file<<"0";

                file<<parkir[i][j].menitMasuk<<endl;

                file<<"--------------------------"<<endl;
            }
        }
    }

    file.close();
}
void simpanLaporan(){

    ofstream laporan("laporan.txt");

    laporan<<"===== LAPORAN PARKIR =====\n";

    laporan<<"Total Kendaraan Masuk : "
           <<totalMasuk<<endl;

    laporan<<"Total Motor : "
           <<totalMotor<<endl;

    laporan<<"Total Mobil : "
           <<totalMobil<<endl;

    laporan<<"Total Pendapatan : Rp "
           <<totalPendapatan<<endl;

    laporan<<"\n===== KENDARAAN SEDANG PARKIR =====\n";

    bool kosong=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(parkir[i][j].terisi){

                kosong=false;

                laporan<<"Plat    : "
                       <<parkir[i][j].plat<<endl;

                laporan<<"Jenis   : "
                       <<parkir[i][j].jenis<<endl;

                laporan<<"Lantai  : "
                       <<i+1<<endl;

                laporan<<"Slot    : "
                       <<j+1<<endl;

                laporan<<"--------------------------\n";
            }
        }
    }

    if(kosong)
        laporan<<"Tidak ada kendaraan yang sedang parkir.\n";

    laporan<<"\n===== RIWAYAT (Keterangan: Parkir Biasa / Parkir Inap) =====\n";

    laporan<<"---------------------------------------------------------\n";
    laporan<<"No\tPlat\tJenis\tKeterangan\tBiaya\n";
    laporan<<"---------------------------------------------------------\n";

    for(int i=0;i<jumlahRiwayat;i++){

        laporan<<i+1<<"\t"
               <<dataRiwayat[i].plat<<"\t"
               <<dataRiwayat[i].jenis<<"\t"
               <<dataRiwayat[i].keterangan<<"\tRp "
               <<dataRiwayat[i].biaya<<endl;
    }

    laporan<<"---------------------------------------------------------\n";

    laporan.close();
}

};

class Pelanggan{
public:

    void lihatTarif(){

        cout<<"\n===== TARIF PARKIR =====\n";

        cout<<"Motor\n";
        cout<<"1 Jam Pertama  : Rp 2000\n";
        cout<<"Jam Berikutnya : Rp 1000\n\n";

        cout<<"Mobil\n";
        cout<<"1 Jam Pertama  : Rp 3000\n";
        cout<<"Jam Berikutnya : Rp 2000\n";

        cout<<"\n----- Keterangan Parkir Inap -----\n";
        cout<<"Jika kendaraan parkir 24 jam atau lebih,\n";
        cout<<"otomatis berstatus PARKIR INAP, dihitung:\n";
        cout<<"- Tiap 24 jam penuh : Motor Rp15.000/hari, Mobil Rp25.000/hari\n";
        cout<<"- Sisa jam (di bawah 24 jam) dihitung memakai\n";
        cout<<"  tarif normal per jam, lalu dijumlahkan.\n";
        cout<<"Contoh motor 27 jam = 1 hari(Rp15.000) + 3 jam(Rp4.000)\n";
        cout<<"       = Rp 19.000\n";
    }

    void lihatStruk(){

        cin.ignore(1000,'\n');

        string cari;

        cout<<"\nMasukkan Plat Nomor : ";
        getline(cin,cari);

        ifstream file("struk.txt");

        if(!file){

            cout<<"Belum ada struk tersimpan.\n";
            return;
        }

        string baris;
        string blok="";
        bool ditemukan=false;

        while(getline(file,baris)){

            if(baris==""){

                if(blok.find("Plat Nomor      : "+cari)!=string::npos){

                    cout<<"\n"<<blok;
                    ditemukan=true;
                }

                blok="";
            }
            else{
                blok+=baris+"\n";
            }
        }

        file.close();

        if(!ditemukan)
            cout<<"Struk untuk plat tersebut tidak ditemukan.\n";
    }

    // ==========================================
    // MENAMPILKAN SLOT YANG MASIH TERSEDIA (KOSONG)
    // ==========================================
    void lihatSlotTersedia(Petugas &p){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|              SLOT PARKIR TERSEDIA                    |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int kosong=0;

            for(int j=0;j<40;j++){
                if(!p.parkir[i][j].terisi) kosong++;
            }

            cout<<"\n  LANTAI "<<i+1
                <<"   [Kosong: "<<kosong<<"/40]\n";
            cout<<"  ---------------------------------------------------\n";

            if(kosong==0){
                cout<<"  (Tidak ada slot kosong di lantai ini)\n";
                continue;
            }

            int tampil=0;

            for(int j=0;j<40;j++){

                if(!p.parkir[i][j].terisi){

                    cout<<" [";

                    if(j+1<10) cout<<"0";
                    cout<<j+1<<"-K]";

                    tampil++;

                    if(tampil%8==0)
                        cout<<"\n";
                }
            }

            cout<<"\n";
        }

        cout<<"\n  Keterangan : [K] = Kosong / Tersedia\n";
        cout<<"+=====================================================+\n";
    }

    // ==========================================
    // MENAMPILKAN SLOT YANG SUDAH TERISI (TERPENUHI)
    // ==========================================
    void lihatSlotTerisi(Petugas &p){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|              SLOT PARKIR TERISI                      |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int terisi=0;

            for(int j=0;j<40;j++){
                if(p.parkir[i][j].terisi) terisi++;
            }

            cout<<"\n  LANTAI "<<i+1
                <<"   [Terisi: "<<terisi<<"/40]\n";
            cout<<"  ---------------------------------------------------\n";

            if(terisi==0){
                cout<<"  (Belum ada kendaraan di lantai ini)\n";
                continue;
            }

            for(int j=0;j<40;j++){

                if(p.parkir[i][j].terisi){

                    cout<<"  [Slot ";

                    if(j+1<10) cout<<"0";
                    cout<<j+1<<"] "
                        <<"Plat: "<<p.parkir[i][j].plat
                        <<" | Jenis: "<<p.parkir[i][j].jenis
                        <<endl;
                }
            }
        }

        cout<<"\n+=====================================================+\n";
    }

    void menuPelanggan(Petugas &p){

        int pilih;

        do{

            cout<<"\n===== MENU PELANGGAN =====\n";
            cout<<"1. Lihat Tarif\n";
            cout<<"2. Lihat Denah Parkir\n";
            cout<<"3. Lihat Slot Tersedia\n";
            cout<<"4. Lihat Slot Terisi\n";
            cout<<"5. Cari Kendaraan\n";
            cout<<"6. Lihat Struk\n";
            cout<<"7. Logout\n";
            cout<<"Pilih : ";
            cin>>pilih;

            switch(pilih){

            case 1:
                lihatTarif();
                break;

            case 2:
                p.tampilDenah();
                break;

            case 3:
                lihatSlotTersedia(p);
                break;

            case 4:
                lihatSlotTerisi(p);
                break;

            case 5:
                p.cariKendaraan();
                break;

            case 6:
                lihatStruk();
                break;

            case 7:
                cout<<"Logout berhasil.\n";
                break;

            default:
                cout<<"Menu tidak tersedia.\n";
            }

        }while(pilih!=7);
    }
};

void Admin::laporan(Petugas &p){

    cout<<"\n===== LAPORAN PARKIR =====\n";

    cout<<"Total Kendaraan Masuk : "
        <<p.totalMasuk<<endl;

    cout<<"Total Motor : "
        <<p.totalMotor<<endl;

    cout<<"Total Mobil : "
        <<p.totalMobil<<endl;

    cout<<"Total Pendapatan : Rp "
        <<p.totalPendapatan<<endl;

    cout<<"\n===== KENDARAAN SEDANG PARKIR =====\n";

    bool kosong=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(p.parkir[i][j].terisi){

                kosong=false;

                cout<<"Plat    : "
                    <<p.parkir[i][j].plat<<endl;

                cout<<"Jenis   : "
                    <<p.parkir[i][j].jenis<<endl;

                cout<<"Lantai  : "
                    <<i+1<<endl;

                cout<<"Slot    : "
                    <<j+1<<endl;

                cout<<"--------------------------\n";
            }
        }
    }

    if(kosong)
        cout<<"Tidak ada kendaraan yang sedang parkir.\n";

    cout<<"\n===== RIWAYAT (Keterangan: Parkir Biasa / Parkir Inap) =====\n";

    if(p.jumlahRiwayat==0){
        cout<<"Belum ada riwayat transaksi.\n";
    }
    else{

        cout<<"---------------------------------------------------------\n";
        cout<<"No\tPlat\tJenis\tKeterangan\tBiaya\n";
        cout<<"---------------------------------------------------------\n";

        for(int i=0;i<p.jumlahRiwayat;i++){

            cout<<i+1<<"\t"
                <<p.dataRiwayat[i].plat<<"\t"
                <<p.dataRiwayat[i].jenis<<"\t"
                <<p.dataRiwayat[i].keterangan<<"\tRp "
                <<p.dataRiwayat[i].biaya<<endl;
        }

        cout<<"---------------------------------------------------------\n";
    }
}

void menuAdmin(Admin &admin,Petugas &petugas){

    int pilih;

    do{

        cout<<"\n===== MENU ADMIN =====\n";
        cout<<"1. Lihat Laporan\n";
        cout<<"2. Tambah Petugas\n";
        cout<<"3. Hapus Petugas\n";
        cout<<"4. Logout\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:
            admin.laporan(petugas);
            break;

        case 2:
            petugas.tambahPetugas();
            break;

        case 3:
            petugas.hapusPetugas();
            break;

        case 4:
            cout<<"Logout berhasil.\n";
            break;

        default:
            cout<<"Menu tidak tersedia.\n";
        }

    }while(pilih!=4);
}

int main(){

    Admin admin;
    Petugas petugas;
    Pelanggan pelanggan;

    petugas.loadPetugas();

    int pilih;

    do{

        cout<<"\n========== SISTEM PARKIR ==========\n";
        cout<<"1. Login Admin\n";
        cout<<"2. Login Petugas\n";
        cout<<"3. Menu Pelanggan\n";
        cout<<"4. Keluar\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:

            if(admin.loginAdmin())
                menuAdmin(admin,petugas);
            else
                cout<<"Login gagal.\n";

            break;

        case 2:

            if(petugas.loginPetugas())
                petugas.menuPetugas();
            else
                cout<<"Login gagal.\n";

            break;

        case 3:

            pelanggan.menuPelanggan(petugas);

            break;

        case 4:

            cout<<"\nProgram selesai.\n";
            break;

        default:

            cout<<"\nPilihan tidak tersedia.\n";
        }

    }while(pilih!=4);

    return 0;
}
