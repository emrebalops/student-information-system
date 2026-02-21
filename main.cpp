/**
 * BTP101 - ÖĞRENCİ BİLİŞİM SİSTEMİ (FİNAL TESLİM SÜRÜMÜ)
 * ============================================================================
 * YAZILIMIN AMACI
 * Bu program, öğrencilerin sınav, ödev ve devamsızlık verilerini yönetmek,
 * yönergedeki kurallara (DZ cezası vb.) göre başarı notunu hesaplamak içindir.
 * * TEKNİK YAPI
 * - Dosya formatı yönergeye uygun olarak "No Ad Soyad: Not1 Not2" şeklindedir.
 * - İsimlerdeki boşluk sorunu ':' ayıracı kullanılarak çözülmüştür.
 * ============================================================================
 */

#include <iostream>
#include <fstream> // Dosya okuma/yazma kütüphanesi
#include <string>  // Metin işlemleri için
#include <iomanip> // Tablo düzeni (setw) için
#include <clocale> // Türkçe karakter desteği için

using namespace std;

// --- GLOBAL AYARLAR VE SABİTLER ---
// Dizilerin taşmasını engellemek için maksimum öğrenci sayısı
const int MAX_OGRENCI = 100;
const int SINAV_SAYISI = 9;            // Vize(2)+Kısa(2)+Ödev(2)+Proje(2)+Final(1) = 9 adet
const int HAFTA_SAYISI = 14;           // Akademik takvim
const int HAFTALIK_SAAT = 4;           // Haftalık ders saati
const double DEVAM_ZORUNLULUGU = 0.70; // Yönetmelik gereği %70

// Kullanıcıya hangi sınavda olduğunu göstermek için etiketler
string sinavIsimleri[SINAV_SAYISI] = {
    "1. Ara Sinav", "2. Ara Sinav",
    "1. Kisa Sinav", "2. Kisa Sinav",
    "1. Odev", "2. Odev",
    "1. Proje", "2. Proje",
    "Donem Sonu Sinavi"};

// Fonksiyonların Ön Tanımları (Prototipler)
void ana_menu();
void bolum1_sinav_yuzdeleri();
void bolum2_veri_girisleri();
void alt_liste_olustur();      // İsimleri bir kez girmek için
void alt_devamsizlik_girisi(); // Yoklama verisi için
void alt_not_girisi();         // Sınav notları için
void bolum3_hesaplama_ve_raporlama();

// --- MAIN (ANA PROGRAM) ---
int main()
{
    // Türkçe karakterlerin (ğ, ş, ı...) konsolda düzgün görünmesi için
    setlocale(LC_ALL, "Turkish");

    int secim = 0;
    // Kullanıcı 4 (Çıkış) diyene kadar programı açık tutan döngü
    while (secim != 4)
    {
        ana_menu();
        cout << "Seçiminiz: ";

        // HATA KONTROLÜ: Harf girilirse programın çökmesini engeller
        if (!(cin >> secim))
        {
            cin.clear();            // Hatayı temizle
            cin.ignore(1000, '\n'); // Hafızayı boşalt
            continue;               // Tekrar sor
        }

        switch (secim)
        {
        case 1:
            bolum1_sinav_yuzdeleri();
            break;
        case 2:
            bolum2_veri_girisleri();
            break;
        case 3:
            bolum3_hesaplama_ve_raporlama();
            break;
        case 4:
            cout << "Çıkış yapılıyor..." << endl;
            break;
        default:
            cout << "Hatalı seçim!" << endl;
        }
    }
    return 0;
}

void ana_menu()
{
    cout << "\n===========================================" << endl;
    cout << "     ÖĞRENCİ BİLİŞİM SİSTEMİ (OBS)        " << endl;
    cout << "===========================================" << endl;
    cout << "1. Sistem Ayarları (Sınav Yüzdeleri)" << endl;
    cout << "2. Veri Girişleri (Liste, Yoklama, Notlar)" << endl;
    cout << "3. Hesaplama ve Raporlama (Başarı Notu)" << endl;
    cout << "4. Çıkış" << endl;
    cout << "===========================================" << endl;
}

// ---------------------------------------------------------
// BÖLÜM 1: SINAV AĞIRLIKLARININ BELİRLENMESİ
// ---------------------------------------------------------
void bolum1_sinav_yuzdeleri()
{
    double yuzdeler[SINAV_SAYISI];
    double toplam = 0;

    cout << "\n--- SINAV YÜZDELERİ GİRİŞİ ---" << endl;

    // Toplam 100 olana kadar kullanıcıyı döngüden çıkarmıyoruz
    while (true)
    {
        toplam = 0;
        for (int i = 0; i < SINAV_SAYISI; i++)
        {
            cout << sinavIsimleri[i] << " Yüzdesi: ";
            cin >> yuzdeler[i];

            // KURAL: 1. Ara sınav %10 ile %50 arasında olmalı
            if (i == 0 && (yuzdeler[i] < 10 || yuzdeler[i] > 50))
            {
                cout << "[UYARI] 1. Ara sınav %10-%50 arası olmalı!" << endl;
                i--;
                continue; // Sayacı geri alıp tekrar soruyoruz
            }
            // KURAL: Final sınavı 0 olamaz
            if (i == 8 && yuzdeler[i] <= 0)
            {
                cout << "[UYARI] Final sınavı zorunludur!" << endl;
                i--;
                continue;
            }
            toplam += yuzdeler[i];
        }
        if (toplam == 100)
            break; // Toplam tutuyorsa çık
        cout << "\n[HATA] Toplam " << toplam << " oldu. 100 olmalı!" << endl;
    }

    // ofstream: Dosyayı YAZMA modunda açar (Eskisini siler, yenisini yazar)
    ofstream dosya("yuzdeler.dat");
    if (dosya.is_open())
    {
        for (int i = 0; i < SINAV_SAYISI; i++)
            dosya << yuzdeler[i] << endl;
        dosya.close(); // İşimiz bitince kapatıyoruz ki kaydedilsin
        cout << ">> Ayarlar kaydedildi." << endl;
    }
}

// ---------------------------------------------------------
// BÖLÜM 2: VERİ GİRİŞ İŞLEMLERİ
// ---------------------------------------------------------
void bolum2_veri_girisleri()
{
    int altSecim = 0;
    while (altSecim != 4)
    {
        cout << "\n--- VERİ GİRİŞ MENÜSÜ ---" << endl;
        cout << "1. Öğrenci Listesi Oluştur" << endl;
        cout << "2. Devamsızlık Girişi" << endl;
        cout << "3. Not Girişleri" << endl;
        cout << "4. Ana Menüye Dön" << endl;
        cout << "Seçim: ";
        cin >> altSecim;

        if (altSecim == 1)
            alt_liste_olustur();
        else if (altSecim == 2)
            alt_devamsizlik_girisi();
        else if (altSecim == 3)
            alt_not_girisi();
    }
}

// İsimleri sürekli tekrar yazmamak için bir "Master Liste" oluşturuyoruz
void alt_liste_olustur()
{
    ofstream dosya("ogrenci_listesi.dat");
    int sayi;
    cout << "\nKaç öğrenci kaydedilecek?: ";
    cin >> sayi;

    // Güvenlik: Dizi sınırını aşmayı engelle
    if (sayi > MAX_OGRENCI)
        sayi = MAX_OGRENCI;

    cout << "Lütfen No ve Ad Soyad giriniz (Örn: 101 Ahmet Yilmaz)" << endl;
    for (int i = 0; i < sayi; i++)
    {
        int no;
        string ad, soyad;
        cout << (i + 1) << ". Öğrenci No: ";
        cin >> no;
        cout << (i + 1) << ". Ad ve Soyad: ";
        cin >> ad >> soyad;
        dosya << no << " " << ad << " " << soyad << endl;
    }
    dosya.close();
    cout << ">> Öğrenci listesi kaydedildi." << endl;
}

// Devamsızlık verilerini alıp 'yoklama.dat'a kaydediyoruz
void alt_devamsizlik_girisi()
{
    ifstream listeOku("ogrenci_listesi.dat");
    if (!listeOku.is_open())
    {
        cout << "[HATA] Liste yok!" << endl;
        return;
    }

    int nolar[MAX_OGRENCI];
    string adlar[MAX_OGRENCI], soyadlar[MAX_OGRENCI];
    int sayac = 0;

    // Listeyi belleğe çekiyoruz
    while (sayac < MAX_OGRENCI && listeOku >> nolar[sayac] >> adlar[sayac] >> soyadlar[sayac])
    {
        sayac++;
    }
    listeOku.close();

    cout << "\n--- DEVAMSIZLIK YÖNTEMİ ---" << endl;
    cout << "1. KATILDIĞI saat" << endl;
    cout << "2. KATILMADIĞI saat" << endl;
    int yontem;
    cout << "Yöntem (1 veya 2): ";
    cin >> yontem;

    // Yöntemi dosyanın en başına yazıyoruz ki hesaplarken bilelim
    ofstream yoklamaYaz("yoklama.dat");
    yoklamaYaz << yontem << endl;

    cout << "\nSaat bilgilerini giriniz:" << endl;
    for (int i = 0; i < sayac; i++)
    {
        double saat;
        cout << nolar[i] << " - " << adlar[i] << " " << soyadlar[i] << ": ";
        cin >> saat;
        yoklamaYaz << nolar[i] << " " << adlar[i] << " " << soyadlar[i] << " " << saat << endl;
    }
    yoklamaYaz.close();
    cout << ">> Yoklama kaydedildi." << endl;
}

// NOT GİRİŞLERİ (HOCANIN İSTEDİĞİ FORMAT: No İsim: Not)
void alt_not_girisi()
{
    double aktifYuzdeler[SINAV_SAYISI];
    ifstream yuzdeOku("yuzdeler.dat");
    if (!yuzdeOku.is_open())
    {
        cout << "[HATA] Ayar yok." << endl;
        return;
    }
    for (int i = 0; i < SINAV_SAYISI; i++)
        yuzdeOku >> aktifYuzdeler[i];
    yuzdeOku.close();

    int nolar[MAX_OGRENCI];
    string tamAdlar[MAX_OGRENCI];
    int ogrSayisi = 0;

    // Öğrencileri belleğe al
    ifstream listeOku("ogrenci_listesi.dat");
    if (!listeOku.is_open())
    {
        cout << "[HATA] Liste yok." << endl;
        return;
    }

    int tNo;
    string tAd, tSoyad;
    while (ogrSayisi < MAX_OGRENCI && listeOku >> tNo >> tAd >> tSoyad)
    {
        nolar[ogrSayisi] = tNo;
        tamAdlar[ogrSayisi] = tAd + " " + tSoyad;
        ogrSayisi++;
    }
    listeOku.close();

    cout << "\n--- NOT GİRİŞİ YAPILACAK SINAV ---" << endl;
    cout << "1. Ara Sınavlar\n2. Kısa Sınavlar\n3. Ödevler\n4. Projeler\n5. Dönem Sonu" << endl;
    int secim;
    cout << "Seçiminiz: ";
    cin >> secim;
    if (secim < 1 || secim > 5)
        return;

    string dosyaAdlari[] = {"as.dat", "ks.dat", "odv.dat", "prj.dat", "ds.dat"};
    // ios::app: APPEND modu. Dosyanın sonuna ekle, eskileri silme.
    ofstream notYaz(dosyaAdlari[secim - 1], ios::app);

    int baslangicIndeks = (secim - 1) * 2;
    cout << "\nNOT: Sınava girmediyse -1 giriniz." << endl;
    cout << "UYARI: İki not varsa boşluk bırakarak giriniz (50 60)." << endl;

    for (int i = 0; i < ogrSayisi; i++)
    {
        double n1 = -1, n2 = -1;

        cout << tamAdlar[i] << " (" << nolar[i] << "): ";

        if (secim == 5)
        { // Final sınavı (Tek not)
            cin >> n1;
            // YÖNERGE FORMATI: No İsim: Not
            notYaz << nolar[i] << " " << tamAdlar[i] << ": " << n1 << endl;
        }
        else
        { // Diğer sınavlar (Maksimum 2 not)
            if (aktifYuzdeler[baslangicIndeks] > 0)
                cin >> n1;
            if (aktifYuzdeler[baslangicIndeks + 1] > 0)
                cin >> n2;

            // YÖNERGE FORMATI: No İsim: Not1 Not2
            notYaz << nolar[i] << " " << tamAdlar[i] << ": " << n1 << " " << n2 << endl;
        }
    }
    notYaz.close();
    cout << ">> Notlar kaydedildi." << endl;
}

// ---------------------------------------------------------
// BÖLÜM 3: HESAPLAMA (Burada isimleri atlama mantığı var)
// ---------------------------------------------------------
void bolum3_hesaplama_ve_raporlama()
{
    double yuzdeler[SINAV_SAYISI];
    ifstream yuzdeOku("yuzdeler.dat");
    if (!yuzdeOku.is_open())
    {
        cout << "HATA: Ayar yok." << endl;
        return;
    }
    for (int i = 0; i < SINAV_SAYISI; i++)
        yuzdeOku >> yuzdeler[i];
    yuzdeOku.close();

    int ogrNo[MAX_OGRENCI];
    string ogrAd[MAX_OGRENCI], ogrSoyad[MAX_OGRENCI];
    double girilenSaat[MAX_OGRENCI];
    int toplamOgrenci = 0;
    int yoklamaYontemi = 1;

    ifstream yoklamaOku("yoklama.dat");
    if (yoklamaOku.is_open())
    {
        yoklamaOku >> yoklamaYontemi;
        while (toplamOgrenci < MAX_OGRENCI && yoklamaOku >> ogrNo[toplamOgrenci] >> ogrAd[toplamOgrenci] >> ogrSoyad[toplamOgrenci] >> girilenSaat[toplamOgrenci])
        {
            toplamOgrenci++;
        }
        yoklamaOku.close();
    }
    else
    {
        cout << "HATA: Yoklama yok." << endl;
        return;
    }

    double notlar[MAX_OGRENCI][SINAV_SAYISI];
    for (int i = 0; i < toplamOgrenci; i++)
        for (int j = 0; j < SINAV_SAYISI; j++)
            notlar[i][j] = -1;

    string dosyaAdlari[] = {"as.dat", "ks.dat", "odv.dat", "prj.dat", "ds.dat"};

    // --- DOSYA OKUMA VE İSİM ATLAMA MANTIĞI ---
    for (int d = 0; d < 5; d++)
    {
        ifstream dosya(dosyaAdlari[d]);
        if (!dosya.is_open())
            continue;

        int tempNo;
        while (dosya >> tempNo)
        { // Önce Numarayı oku (örn: 202511001)

            // HOCANIN FORMATI: "202511001 FATİH ALAN: 60"
            // SORUN: İsimde kaç boşluk olduğunu bilmiyoruz.
            // ÇÖZÜM: ':' karakterini görene kadar her şeyi atlayalım
            char c;
            while (dosya.get(c) && c != ':')
                ; // ':' görene kadar okumaya devam et ve atla

            // ':' işaretinden sonra gelen sayılar notlardır.
            double n1, n2 = -1;
            dosya >> n1;
            if (d != 4)
                dosya >> n2; // Final değilse 2. notu da oku

            // Dosyadaki numarayı hafızada bul ve notu eşleştir
            for (int i = 0; i < toplamOgrenci; i++)
            {
                if (ogrNo[i] == tempNo)
                {
                    if (d == 4)
                    { // Final
                        if (n1 != -1)
                            notlar[i][8] = n1;
                    }
                    else
                    {
                        if (n1 != -1)
                            notlar[i][d * 2] = n1;
                        if (n2 != -1)
                            notlar[i][d * 2 + 1] = n2;
                    }
                    break;
                }
            }
        }
        dosya.close();
    }

    ofstream basariYaz("basarinot.dat");
    ofstream harfYaz("harfnot.dat");

    cout << "\n\n"
         << setw(60) << "DÖNEM SONU BAŞARI LİSTESİ" << endl;
    cout << "------------------------------------------------------------------------" << endl;
    cout << left << setw(10) << "NO" << setw(20) << "AD SOYAD" << setw(10) << "D.DURUMU" << setw(10) << "ORT" << "HARF" << endl;
    cout << "------------------------------------------------------------------------" << endl;

    for (int i = 0; i < toplamOgrenci; i++)
    {
        // --- DEVAMSIZLIK HESABI ---
        string durum = "DV";
        double toplamDersSaati = HAFTA_SAYISI * HAFTALIK_SAAT;                  // 56 Saat
        double gerekliKatilim = toplamDersSaati * DEVAM_ZORUNLULUGU;            // 39.2 Saat
        double devamsizlikSiniri = toplamDersSaati * (1.0 - DEVAM_ZORUNLULUGU); // 16.8 Saat

        if (yoklamaYontemi == 1)
        {
            if (girilenSaat[i] < gerekliKatilim)
                durum = "DZ"; // Kaldı
        }
        else
        {
            if (girilenSaat[i] > devamsizlikSiniri)
                durum = "DZ"; // Kaldı
        }

        // KURAL: Devamsız ise final notunu sil ve -9 yap!
        if (durum == "DZ")
            notlar[i][8] = -9;

        // --- ORTALAMA HESABI ---
        double ortalama = 0;
        for (int j = 0; j < SINAV_SAYISI; j++)
        {
            double puan = notlar[i][j];
            if (puan == -1)
                puan = 0;
            if (yuzdeler[j] > 0)
                ortalama += (puan * yuzdeler[j]) / 100.0;
        }

        // --- HARF NOTU ---
        string harf;
        if (durum == "DZ")
            harf = "FF(DZ)";
        else if (ortalama >= 90)
            harf = "AA";
        else if (ortalama >= 85)
            harf = "BA";
        else if (ortalama >= 80)
            harf = "BB";
        else if (ortalama >= 75)
            harf = "CB";
        else if (ortalama >= 65)
            harf = "CC";
        else if (ortalama >= 58)
            harf = "DC";
        else if (ortalama >= 50)
            harf = "DD";
        else
            harf = "FF";

        cout << left << setw(10) << ogrNo[i]
             << setw(20) << (ogrAd[i] + " " + ogrSoyad[i])
             << setw(10) << durum
             << setw(10) << fixed << setprecision(2) << ortalama
             << harf << endl;

        basariYaz << ogrNo[i] << " " << ogrAd[i] << " " << ogrSoyad[i] << " ";
        for (int j = 0; j < SINAV_SAYISI; j++)
            basariYaz << notlar[i][j] << " ";
        basariYaz << endl;

        harfYaz << ogrNo[i] << " " << ogrAd[i] << " " << ogrSoyad[i] << " ";
        for (int j = 0; j < SINAV_SAYISI; j++)
            harfYaz << notlar[i][j] << " ";
        harfYaz << durum << " " << harf << endl;
    }

    basariYaz.close();
    harfYaz.close();
    cout << "\n>> Tüm hesaplamalar başarıyla kaydedildi." << endl;
}
