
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
        struk<<"         STRUK PARKIR CPP\n";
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

