// file hoofd.cpp

// Opdracht 4 - Programmeermethoden - Gomoku
// Auteurs: Jens van der Linden & Thijmen Rosenbrand
// Studentnummers: s5205212 & s5225752
// Compiled met: g++ 13.3.0
// Versie: 1.0
// Laatst aangepast: 07-12-2026

#include <iostream>
#include <fstream>
#include <climits>
#include "gobord.h"
using namespace std;

// Print een infoblokje
void infoblokje() {
    cout << "-----------------------------------------------------------"
        << endl
        << "Auteurs          | Jens van der Linden | Thijmen Rosenbrand"
        << endl 
        << "-----------------------------------------------------------"
        << endl
        << "Studentnummers   |      s5205212       |     s5225752      "
        << endl
        << "-----------------------------------------------------------"
        << endl
        << "Aankomstjaar     |        2026         |       2026        "
        << endl
        << "-----------------------------------------------------------"
        << endl
        << "Laatst aangepast : 07-12-2026." << endl
        << "Opdracht 4 - Programeermethoden - Gomoku." 
        << endl
        << "-----------------------------------------------------------"
        << endl
        << "BESCHRIJVING" //TODO
        << endl << endl << endl;
} // infoblokje

// Check if a character is a number (0-9)
bool isNummer(char inputChar) {
    return (inputChar >= '0' && inputChar <= '9');
} // isNummer

// Check if a character is a letter (a-z or A-Z)
bool isLetter(char kar) {
    return (kar >= 'a' && kar <= 'z') || (kar >= 'A' && kar <= 'Z');
} // isLetter

// Lees nummer van de gebruiker, met een maximum
int leesGetal(int max_num = 10000) {
    int num = 0;
    int max_num_reached = false;
    // Wordt gebruikt om te kijken of het getal te groot wordt.
    int next_num = 0; 
    char kar = cin.get(); // Begin input

    // Haal \n weg
    while (kar == '\n') {
        kar = cin.get();
    } // while
    while (kar != '\n') { // Lees tot en met \n
        // Doet niks meer met kar's als het nummer groot genoeg is
        if (isNummer(kar) && !max_num_reached) {
            next_num = num * 10 + kar - '0';
            if (next_num <= max_num) {
                num = next_num;
            } // if
            else {
                max_num_reached = true;
            } // else
        } // if
        kar = cin.get(); // next iteration
    } // while
    return num;
} // leesGetal

// Krijgt een (kleine) letter die gebruikt kan worden voor de cases.
char krijgMenuKeuze() {
    char choice = cin.get(); // Gebruiker input.
    // Zorgt dat het een valide letter is.
    while (!isLetter(choice)) {
        choice = cin.get();	
    } // while

    // Zorgt ervoor dat de letter een kleine letter is
    if (choice >= 'A' && choice <= 'Z') {
        choice += 'a' - 'A'; // A is voor a in ASCII
    } // if
    return choice;
} // krijgMenuKeuze

// Vragen die gesteld worden aan de gebruiker om het spel op te bouwen
void initialiseerSpel (gobord &Gobord) {
    // Grootte bord
    cout << "Hoe hoog is het bord?" << endl << ">";
    int nieuweHoogte = leesGetal();
    cout << "Hoe breed is het bord?" << endl << ">";
    int nieuweBreedte = leesGetal();
    Gobord.maak(nieuweHoogte,nieuweBreedte);
    
    // n op een rij
    cout << "Tot hoeveel op een rij wordt gespeeld?" << endl << "> ";
    int doelOpEenRij = leesGetal();
    Gobord.zetDoelOpEenRij(doelOpEenRij);
    
    // Spelers (computer/mens)
    cout << "Is speler 1 een (M)ens of (C)omputer" << endl << "> ";
    Gobord.speler1 = krijgMenuKeuze();

    cout << "Is speler 2 een (M)ens of (C)omputer" << endl << "> ";
    Gobord.speler2 = krijgMenuKeuze();
} // initialiseerSpel

// Functie zodat de gebruiker op een bepaalde plek een zet kan spelen.
// Als de gebruiker op een bezet vakje iets neer wil zetten, 
// dan wordt er een nieuwe positie gevraagt.
void speelZet (gobord &Gobord) {
    int hoogte, breedte;
    while (true) {
        cout << "Welke rij?" << endl << "> ";
        hoogte = leesGetal(Gobord.hoogte - 1);
        cout << "Welke kolom?" << endl << "> ";
        breedte = leesGetal(Gobord.breedte - 1);
        if (Gobord.isBezet(hoogte, breedte)) {
            cout << "Vakje is al bezet!" << endl;
        } // if
        else {
            Gobord.speelZet(hoogte, breedte);
            break; // valide input, stop de loop
        } // else
    } // while
} // speelZet

// Functie die help om te kijken of het spel is afgelopen en waarom.
// 0 = spel niet afgelopen
// 1 = speler 1 wint
// 2 = speler 2 wint
// 3 = gelijkspel
int isSpelAfgelopen (gobord &Gobord) {
    zet* ptr = Gobord.Stapel.krijgBovensteZet();
    // Geen zetten, dus het spel is niet afgelopen.
    if (ptr == nullptr) {
        return 0;
    } // if
    // Een speler heeft gewonnen
    if (Gobord.speldoelBereikt(ptr->x, ptr->y)) {
        if (Gobord.gespeeldeZetten % 2 == 0) {
            return 2; // speler 2 heeft gewonnen
        } // if
        else {
            return 1; // speler 1 heeft gewonnen
        } // else
    } // if
    if (Gobord.isBordVol()) {
        return 3;
    } // if
    return 0;
} // isSpelAfgelopen

// Hulp functie zodat je een groter getal dan 9 kan putten in een output file.
void printNummer(int nummer, ofstream &output) {
    if (nummer >= 10) {
        printNummer((nummer/10), output);
    } // if
    output.put('0' + (nummer%10));
} // printNummer

// Hulp functie die 1 spel simuleert.
int simuleerEenSpel (gobord &Gobord, int &eindTotaalZetten) {
    int startAantalZetten = Gobord.gespeeldeZetten;
    int uitslag = isSpelAfgelopen(Gobord);
    // speel tot het spel klaar is
    while (uitslag == 0) {
        if (Gobord.gespeeldeZetten % 2 == 0) {
            Gobord.randomZet();
        } // if
        else {
            Gobord.randomZet();
        } // else
        uitslag = isSpelAfgelopen(Gobord);
    } // while
    eindTotaalZetten = Gobord.gespeeldeZetten - 1;

    // Neem de gespeelde zetten terug.
    while (Gobord.gespeeldeZetten > startAantalZetten) {
        Gobord.neemZetTerug();
    } // while

    return uitslag;
}

// Output de data naar het stats.txt bestand.
void outputSimulatieData (int P1WinUitslagen[], int P2WinUitslagen[],
    int GelijkspelUitslagen[], int maxZetten) {

    // Schrijft de data naar de output file.
    ofstream output ("stats.txt", ios::out);
    for (int i = 0; i < maxZetten; i++) {
        printNummer(i + 1, output);
        output.put(' ');
        printNummer(P1WinUitslagen[i] + P2WinUitslagen[i], output);
        output.put(' ');
        printNummer(GelijkspelUitslagen[i], output);
        output.put('\n');
    } // for

    cout << "Simulatie voltooid, resultaten opgeslagen in stats.txt" << endl;
    output.close();
}

// Functie die spellen kan simuleren
void simuleerSpellen (gobord &Gobord) {
    int maxZetten = Gobord.hoogte*Gobord.breedte;
    // Leest in hoeveel potjes moeten gesimuleerd worden.
    cout << "Hoeveel spellen wilt u simuleren? (Max: 100000)" << endl << "> ";
    int spellen = leesGetal(100000);
    cout << "Simulatie van " << spellen << " spellen gestart..." << endl;
    // Arrays om de uitslag van iedere simulatie op te slaan.
    int P1WinUitslagen[maxZetten];
    int P2WinUitslagen[maxZetten];
    int GelijkspelUitslagen[maxZetten];
    // Zet de inhoud van alle arrays op 0.
    for (int i = 0; i < maxZetten; i++) {
        P1WinUitslagen[i] = 0;
        P2WinUitslagen[i] = 0;
        GelijkspelUitslagen[i] = 0;
    } // for
    for (int i = 0; i < spellen; i++) {
        srand(i);
        int eindTotaalZetten = 0;
        int uitslag = simuleerEenSpel(Gobord, eindTotaalZetten);
        // - 1 omdat het spel niet klaar is na 0 zetten.
        switch (uitslag) {
        case 1:
            P1WinUitslagen[eindTotaalZetten]++;
            break;
        case 2:
            P2WinUitslagen[eindTotaalZetten]++;
            break;
        case 3:
            GelijkspelUitslagen[eindTotaalZetten]++;
            break;
        } // switch
    } // for
   outputSimulatieData(P1WinUitslagen,P2WinUitslagen,GelijkspelUitslagen,maxZetten);
} // simuleerZetten

// Functie om de mens een zet te laten doen.
// Return is voor de stop functie.
bool vraagMensMenu (gobord &Gobord) {
    long long vervolgspellen = 0;
    cout << "-------------------< Menu >-------------------" << endl;
    cout << "[Z]et, [T]erug, S[i]muleer, [V]ervolgspellen, [S]top" << endl;
    char choice = krijgMenuKeuze();
    switch (choice) {
    case 'z':
        speelZet(Gobord);
        break;
    case 's':
        return true;
        break;
    case 't':
        Gobord.neemZetTerug();
        Gobord.neemZetTerug();
        Gobord.print();
        return vraagMensMenu(Gobord);
    case 'i':
        simuleerSpellen(Gobord);
        return vraagMensMenu(Gobord);
    case 'v':
        vervolgspellen = Gobord.vervolgSpellen();
        if (vervolgspellen == LLONG_MAX) {
            cout << "Aantal mogelijke vervolg spellen"
            << "is te groot om te berekenen." << endl;
        } // if
        else {
            cout << "Aantal mogelijke vervolg spellen: " << vervolgspellen << endl;
        } // else
        return vraagMensMenu(Gobord);
    default:
        cout << "Ongeldige keuze: " << choice << endl;
    } // switch
    return false;
} // vraagMensMenu

// Functie die de gameloop doet en checkt of het spel klaar is.
// Zorgt er ook voor dat de gebruiker zetten kunnen doen.
void gameLoop (gobord &Gobord) {
    bool stop = false; // Flag om het programma te stoppen.
    char choice; // Input voor menukeuze.
    while (true) {
        Gobord.print( );
        if (isSpelAfgelopen(Gobord) != 0) {
            cout << "HET SPEL IS AFGELOPEN" << endl;
            break;
        } // if
        // If statements zodat als de gebruiker een mens is,
        // ze zelf de input kunnen doen.
        if (Gobord.gespeeldeZetten % 2 == 0) {
            if (Gobord.speler1 == 'm') {
                stop = vraagMensMenu(Gobord);
            } // if
            else {
                Gobord.randomZet();
            } // else
        } // if
        else {
            if (Gobord.speler2 == 'm') {
                stop = vraagMensMenu(Gobord);
            } // if
            else {
                Gobord.randomZet();
            } // else
        } // else
        
        if (stop) { // Gebruiker wil stoppen.
            cout << "Weet je zeker dat je wilt stoppen? (J/N)" << endl;
            choice = krijgMenuKeuze();
            if (choice == 'j') {
                return; // Stop de game loop.
            } // if
            else {
                stop = false; // Reset de stop flag.
            } // else
        } // if
    } // while
} // gameLoop

// Functie die alles aanroept en start.
int main ( ) {
    gobord Gobord;
    infoblokje();
    initialiseerSpel(Gobord);

    gameLoop(Gobord);

    cout << "Spel afgelopen." << endl;
    Gobord.verwijder();
    return 0;
} // main
