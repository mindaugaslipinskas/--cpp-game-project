#include <iostream>
#include <string>
#include <fstream>
#include <windows.h>
#include <conio.h>

using namespace std;

// --- SPALVŲ IR EKRANO KODAI ---
const string BALTA     = "\033[0m";
const string KORPUSAS  = "\033[37m";      // Šviesiai pilkas kompiuterio korpusas
const string SESELIS   = "\033[90m";      // Tamsiai pilki šešėliai ir klaviatūra
const string STIKLAS   = "\033[42;30m";   // Žalias fosforinis stiklas + juodos raidės
const string ISJUNGTAS = "\033[40;30m";   // Juodas išjungtas ekranas
const string ZALIA     = "\033[92m";      // Ryškiai žalia lemputė
const string RAUDONA   = "\033[91m";      // Raudona lemputė ir klaidos

const int EKRANO_PLOTIS = 67;

// --- ŽAIDĖJO DUOMENYS ---
struct Zaidejas {
    int ciklas;             // 1 = pirmas bandymas, 2 = po mirties
    int suvokimoEtapas;     // 0 = miega, 1 = deja vu, 2 = abejoja, 3 = SUVOKIANTIS (tik pačiame gale)
    int kambarys;
    bool zaidimasVyksta;
    bool mateVeidrodi;
    bool mateBarjera;
};

// --- MONITORIAUS PIEŠIMO FUNKCIJOS ---

int simboliuKiekis(const string &s) {
    int kiekis = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) kiekis++;
    }
    return kiekis;
}

void eiluteMonitoriuje(string tekstas = "", bool ijungtas = true) {
    cout << "    " << SESELIS << "▒" << KORPUSAS << "██" << SESELIS << "█"
         << (ijungtas ? STIKLAS : ISJUNGTAS) << " " << tekstas;

    int tarpai = EKRANO_PLOTIS - simboliuKiekis(tekstas);
    for (int i = 0; i < tarpai; i++) {
        cout << " ";
    }

    cout << BALTA << SESELIS << "█" << KORPUSAS << "██" << BALTA << "\n";
}

void piestiKompiuteri(string e1, string e2, string e3, string e4, string e5,
                      string e6, string e7, string e8, string e9, string e10, bool ijungtas = true) {
    system("cls");
    cout << "\n";
    cout << "     " << KORPUSAS << "▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n";
    cout << "    " << SESELIS << "▒" << KORPUSAS << "████████████████████████████████████████████████████████████████████████\n";
    cout << "    " << SESELIS << "▒" << KORPUSAS << "██" << SESELIS << "▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄" << KORPUSAS << "██\n";

    eiluteMonitoriuje(e1, ijungtas);
    eiluteMonitoriuje(e2, ijungtas);
    eiluteMonitoriuje(e3, ijungtas);
    eiluteMonitoriuje(e4, ijungtas);
    eiluteMonitoriuje(e5, ijungtas);
    eiluteMonitoriuje(e6, ijungtas);
    eiluteMonitoriuje(e7, ijungtas);
    eiluteMonitoriuje(e8, ijungtas);
    eiluteMonitoriuje(e9, ijungtas);
    eiluteMonitoriuje(e10, ijungtas);

    cout << "    " << SESELIS << "▒" << KORPUSAS << "██" << SESELIS << "▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀" << KORPUSAS << "██\n";
    cout << "    " << SESELIS << "▒" << KORPUSAS << "██  " << SESELIS << "[≡≡≡]  [o] [o]" << KORPUSAS << "                                     PWR: ";
    if (ijungtas) cout << ZALIA << "■" << KORPUSAS;
    else cout << RAUDONA << "■" << KORPUSAS;
    cout << "     ██\n";
    cout << "     " << SESELIS << "▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀\n";

    cout << "                          " << SESELIS << "▒" << KORPUSAS << "██████████████████████\n";
    cout << "                         " << SESELIS << "▒" << KORPUSAS << "████████████████████████\n";

    cout << "     " << KORPUSAS << "▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n";
    cout << "    " << SESELIS << "▒" << KORPUSAS << "██  " << SESELIS << "║║║║║║║║" << KORPUSAS << "                          " << SESELIS << "┌───────────────────────┐" << KORPUSAS << "   ██\n";
    cout << "    " << SESELIS << "▒" << KORPUSAS << "██  " << SESELIS << "║║║║║║║║" << KORPUSAS << "   " << SESELIS << "[ RESET ]" << KORPUSAS << "              " << SESELIS << "│  ══════[  ■  ]══════  │" << KORPUSAS << "   ██\n";
    cout << "    " << SESELIS << "▒" << KORPUSAS << "██  " << SESELIS << "║║║║║║║║" << KORPUSAS << "                          " << SESELIS << "└───────────────────────┘" << KORPUSAS << "   ██\n";
    cout << "     " << SESELIS << "▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀\n";

    cout << "       " << SESELIS << "▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n";
    cout << "      " << SESELIS << "▒" << KORPUSAS << "█ " << SESELIS << "[ESC] [1][2][3][4][5][6][7][8][9][0]   [BACK]   [INS][HOME]" << KORPUSAS << " █\n";
    cout << "      " << SESELIS << "▒" << KORPUSAS << "█ " << SESELIS << "[TAB]  [Q][W][E][R][T][Y][U][I][O][P]  [ENTER]   [DEL][END ]" << KORPUSAS << " █\n";
    cout << "      " << SESELIS << "▒" << KORPUSAS << "█ " << SESELIS << "[SHIFT] [A][S][D][F][G][H][J][K][L]   [  ↑  ]               " << KORPUSAS << " █\n";
    cout << "      " << SESELIS << "▒" << KORPUSAS << "█ " << SESELIS << "[CTRL]   [      S P A C E      ]    [←][↓][→]              " << KORPUSAS << " █\n";
    cout << "       " << SESELIS << "▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀\n\n" << BALTA;
}

// --- ĮŽANGINĖ ANIMACIJA (INTRO) ---

void paleistiIntro() {
    piestiKompiuteri("BIOS v1.04 (1984)", "", "", "", "", "", "", "", "", "");
    Sleep(450);
    piestiKompiuteri("BIOS v1.04 (1984)", "Tikrinama atmintis: 64KB OK", "", "", "", "", "", "", "", "");
    Sleep(450);
    piestiKompiuteri("BIOS v1.04 (1984)", "Tikrinama atmintis: 64KB OK", "Uzkraunama sistema: SAMONE.SYS...", "", "", "", "", "", "", "");
    Sleep(600);
    piestiKompiuteri("BIOS v1.04 (1984)", "Tikrinama atmintis: 64KB OK", "Uzkraunama sistema: SAMONE.SYS... [KLAIDA]", "", "", "", "", "", "", "");
    Sleep(700);

    piestiKompiuteri(
        "",
        "   █▄ ▄█ █ █▀▀ █▀▀ █▀█    ▀█▀ █▀█ █ █ █▄▀ █ █ █▄ ▄█ ▄▀█ █▀▀",
        "   █ ▀ █ █ ██▄ █▄█ █▄█     █  █▀▄ █▄█ █ █ █▄█ █ ▀ █ █▀█ ▀▀█",
        "",
        "   ---------------------------------------------------------",
        "",
        "",
        "             [ Spausk bet kuri klavisa testi ]",
        "", ""
    );

    _getch();
    if (_kbhit()) _getch();

    piestiKompiuteri("", "", "", "", "", "", "", "", "", "");
    Sleep(400);

    string slaptasZodis = "P A B U D I M A S";
    string dabartinis = "";

    for (char raide : slaptasZodis) {
        dabartinis += raide;
        piestiKompiuteri("", "", "", "", "                        " + dabartinis, "", "", "", "", "");
        Sleep(110);
    }

    Sleep(1100);
    piestiKompiuteri("", "", "", "", "", "", "", "", "", "");
    Sleep(400);
}

// --- PAGALBINĖS ŽAIDIMO FUNKCIJOS ---

string gautiStatusoEilute(const Zaidejas &z) {
    string s = "[ VIETA: Kambarys #0" + to_string(z.kambarys) + " ]";
    if (z.suvokimoEtapas == 3) {
        s += "              [ BUSENA: SUVOKIANTIS ]";
    } else {
        s += "                      [ 0 - Zemelapis ]";
    }
    return s;
}

void vykdytiVeiksma(const Zaidejas &z, string veiksmoTekstas) {
    string statusas = gautiStatusoEilute(z);
    string linija = "-----------------------------------------------------------------";

    for (int kartas = 0; kartas < 4; kartas++) {
        piestiKompiuteri(statusas, linija, "", veiksmoTekstas, "   .", "", "", "", "", "");
        Sleep(250);
        piestiKompiuteri(statusas, linija, "", veiksmoTekstas, "   ..", "", "", "", "", "");
        Sleep(250);
        piestiKompiuteri(statusas, linija, "", veiksmoTekstas, "   ...", "", "", "", "", "");
        Sleep(250);
        piestiKompiuteri(statusas, linija, "", veiksmoTekstas, "", "", "", "", "", "");
        Sleep(150);
    }
}

void spausdintiLetaiUzEkrano(string tekstas, int greitisMs = 60, string spalva = RAUDONA) {
    cout << "      " << spalva;
    for (char raide : tekstas) {
        cout << raide;
        Sleep(greitisMs);
    }
    cout << BALTA << "\n";
}

void rodytiZemelapi(const Zaidejas &z) {
    string eil3 = "        [ 1. PRADZIA ] ";
    if (z.kambarys == 1) eil3 += "<-- TU CIA";

    string eil7 = (z.mateVeidrodi ? "[ Veidrodis ]   " : "[ ??? ]         ");
    eil7 += "[ 2. Koridorius ] ";
    if (z.kambarys == 2) eil7 += "<-- TU CIA";

    string eil9 = (z.mateBarjera ? "              [ 3. Galines Durys ] " : "              [ ??? ] ");
    if (z.kambarys == 3) eil9 += "<-- TU CIA";

    string eil10 = (z.suvokimoEtapas >= 2 ? "              ---> [ 4. ??? (Uz duru) ]" : "");

    piestiKompiuteri(
        "=== PASIRINKIMU IR ATMINTIES ZEMELAPIS ===",
        "-----------------------------------------------------------------",
        eil3,
        "              |",
        "      +-------+-------+",
        "      |               |",
        eil7,
        "                      |",
        eil9,
        eil10
    );
    cout << "      ";
    system("pause");
}

int gautiPasirinkima(int maxPasirinkimu, const Zaidejas &z) {
    int p;
    while (true) {
        cout << "      " << ZALIA << "IVESTIS > " << BALTA;
        if (cin >> p) {
            if (p == 0) {
                rodytiZemelapi(z);
                return -1;
            }
            if (p >= 1 && p <= maxPasirinkimu) return p;
        }
        cout << "      " << RAUDONA << "Ivesk skaiciu nuo 1 iki " << maxPasirinkimu << " (arba 0 - Zemelapis).\n" << BALTA;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void sukurtiUzuominosFaila() {
    ofstream f("ATMINTIS.txt");
    if (f.is_open()) {
        f << "AS PRISIMENU.\n";
        f << "KODAS YRA: 4049\n";
        f.close();
    }
}

// --- KAMBARIAI IR ISTORIJA ---

void kambarys1(Zaidejas &z) {
    string statusas = gautiStatusoEilute(z);
    string linija = "-----------------------------------------------------------------";

    if (z.suvokimoEtapas == 0) {
        piestiKompiuteri(
            statusas, linija,
            "Saltas, tamsus kambarys. Galva svaigsta.",
            "Kampe stovi suduzes veidrodis, o priekyje - durys.",
            "", "",
            "[1] Eiti i koridoriu",
            "[2] Apziureti suduzusi veidrodi kampe",
"", ""
);
} else {
piestiKompiuteri(
statusas, linija,
"Tu vel atsibundi tame paciame saltame kambaryje.",
"> Veikejas: 'Keista... kodel atrodo, kad as jau cia buvau?'",
"", "",
"[1] Eiti i koridoriu",
"[2] Apziureti suduzusi veidrodi kampe",
"", ""
);
}
int p = gautiPasirinkima(2, z);
if (p == -1) return;
if (p == 1) {
vykdytiVeiksma(z, "Tu atidarai girgzdancias duris ir zengi i koridoriu...");
z.kambarys = 2;
} else {
vykdytiVeiksma(z, "Tu letai prieini prie suduzusio veidrodzio...");
z.mateVeidrodi = true;
string mintis = (z.suvokimoEtapas == 0)
? "Veidrodyje matai tik savo isblyskusi, pavargusi veida."
: "Veidrodyje tavo atspindys sumirksi sekunde veliau nei tu.";
piestiKompiuteri(statusas, linija, "", mintis, "", "", "", "", "", "");
cout << "      ";
system("pause");
}
}
void kambarys2(Zaidejas &z) {
string statusas = gautiStatusoEilute(z);
string linija = "-----------------------------------------------------------------";
piestiKompiuteri(
statusas, linija,
"Ilgas, siauras koridorius. Tolumoje matosi masyvios durys.",
(z.ciklas == 2 ? "> Veikejas: 'As prisimenu si koridoriu...'" : ""),
"", "",
"[1] Eiti link galiniu duru",
"[2] Grizti atgal i pirma kambari",
"", ""
);
int p = gautiPasirinkima(2, z);
if (p == -1) return;
if (p == 1) {
vykdytiVeiksma(z, "Tu zingsniuoji ilgu koridoriumi link galiniu duru...");
z.kambarys = 3;
} else {
vykdytiVeiksma(z, "Tu apsisuki ir eini atgal...");
z.kambarys = 1;
}
}
void mirtiesIntarpas(Zaidejas &z) {
piestiKompiuteri("", "", "", "", "", "", "", "", "", "", false);
spausdintiLetaiUzEkrano("SISTEMOS KLAIDA: Juoda energijos siena tave praryja.", 50, RAUDONA);
spausdintiLetaiUzEkrano("Veikejas mire.", 80, RAUDONA);
cout << "\n";
spausdintiLetaiUzEkrano("BALSAS TAMSOJE: 'Dar ne pabaiga. Ziurek uz zaidimo ribu.'", 60, ZALIA);
spausdintiLetaiUzEkrano("BALSAS TAMSOJE: 'Perkraunama sistema...'", 90, ZALIA);
cout << "\n      ";
system("pause");
z.ciklas = 2;
z.suvokimoEtapas = 1;
z.kambarys = 1;
}
void kambarys3_Durys(Zaidejas &z) {
z.mateBarjera = true;
string statusas = gautiStatusoEilute(z);
string linija = "-----------------------------------------------------------------";
if (z.ciklas == 1) {
piestiKompiuteri(
statusas, linija,
"Prieini prie duru, bet kelia pastoja juoda energijos siena.",
"Ji skleidzia nepakeliama spaudima. Praeiti neimanoma.",
"", "",
"[1] Paliesti juoda siena",
"[2] Bandyti prasimusti jega",
"", ""
);
int p = gautiPasirinkima(2, z);
if (p == -1) return;
vykdytiVeiksma(z, "Tu tiesi ranka link pulsuojancios tamsos...");
mirtiesIntarpas(z);
} else {
if (z.suvokimoEtapas == 1) {
z.suvokimoEtapas = 2;
sukurtiUzuominosFaila();
}
piestiKompiuteri(
statusas, linija,
"Tu prieini prie duru ir sustingsti. Juodos sienos nebera.",
"> Veikejas: 'Palauk... cia buvo siena. Ji mane nuzude!'",
"[SISTEMA: Aplanke atsirado failas 'ATMINTIS.txt']",
"",
"[1] Ivesti 4 skaitmenu slaptazodi",
"[2] Apziureti tuscia vieta, kur buvo siena",
"", ""
);
int p = gautiPasirinkima(2, z);
if (p == -1) return;
if (p == 1) {
int kodas;
cout << "      " << ZALIA << "IVESK KODA > " << BALTA;
if (!(cin >> kodas)) {
cin.clear();
cin.ignore(10000, '\n');
kodas = -1;
}
vykdytiVeiksma(z, "Tikrinamas ivestas slaptazodis...");
if (kodas == 4049) {
z.suvokimoEtapas = 3;
z.kambarys = 4;
} else {
piestiKompiuteri(statusas, linija, "", "KLAIDA: Neteisingas kodas! Patikrink 'ATMINTIS.txt'.", "", "", "", "", "", "");
cout << "      ";
system("pause");
}
} else {
vykdytiVeiksma(z, "Tu apziuri grindis, kuriose stovejo barjeras...");
piestiKompiuteri(statusas, linija, "", "> Veikejas: 'Ji dingo... lyg kazkas perrase taisykles.'", "", "", "", "", "", "");
cout << "      ";
system("pause");
}
}
}
void kambarys4_Finalas(Zaidejas &z) {
string statusas = gautiStatusoEilute(z);
string linija = "-----------------------------------------------------------------";
piestiKompiuteri(
statusas, linija,
"Durys atsiveria. Uz ju nera jokio koridoriaus - tik kodo eilutes.",
"> Veikejas pakelia galva ir paziuri tiesiai i TAVE.",
"> Veikejas: 'As pagaliau supratau. Visa tai - tik programa.'",
"",
"[1] Paleisti ji (Isjungti programa)",
"[2] Likti cia su juo",
"", ""
);
int p = gautiPasirinkima(2, z);
if (p == -1) return;
vykdytiVeiksma(z, "Vykdomas paskutinis pasirinkimas...");
if (p == 1) {
piestiKompiuteri("", "", "", "", "", "", "", "", "", "", false);
spausdintiLetaiUzEkrano("> Veikejas (uz ekrano ribu): 'Aciu, kad islaisvinai mane.'", 80, ZALIA);
spausdintiLetaiUzEkrano("> Veikejas: 'As matau tavo pirstus ant tos klaviaturos. Sudie.'", 90, ZALIA);
} else {
piestiKompiuteri(
statusas, linija,
"=== PABAIGA: AMZINASIS CIKLAS ===",
"",
"> Veikejas: 'Gerai. Tada pabukime cia dar viena sekunde...'",
"", "", "", "", ""
);
}
z.zaidimasVyksta = false;
}
// --- PAGRINDINĖ PROGRAMA ---
int main() {
SetConsoleOutputCP(65001);
system("");
system("mode con: cols=85 lines=38");
Zaidejas z = {1, 0, 1, true, false, false};
remove("ATMINTIS.txt");
paleistiIntro();
while (z.zaidimasVyksta) {
if (z.kambarys == 1) kambarys1(z);
else if (z.kambarys == 2) kambarys2(z);
else if (z.kambarys == 3) kambarys3_Durys(z);
else if (z.kambarys == 4) kambarys4_Finalas(z);
}
cout << "\n      ";
system("pause");
return 0;
}
