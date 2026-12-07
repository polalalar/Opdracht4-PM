// file gobord.h
#include "stapel.h"

class vakje {
    public:
        char kleur;       //     7 0 1
        vakje* buren[8];  //     6   2
        vakje ( );        //     5 4 3
}; // vakje

class gobord {
    private:
        // De ingang van het bord
        vakje* ingang;

        // Het doel van het spel (aantal op een rij)
        int doelOpEenRij;
        
        // Hulpfunctie om een vakje te krijgen op het bord
        vakje* krijgVakje (int m, int n);

        // Hulpfunctie voor het selecteren van een speler
        char selecteerKleur ();

    public:
        // Constructor
        gobord ( );

        // De hoogte en breedte van het bord
        int breedte, hoogte;

        // Maak het bord
        void maak (int hoogte, int breedte);
        vakje* maakRij (int breedte);
        // Verbind de rijen om het bord te maken
        void verbindRijen (vakje* ingangBoven, vakje* ingangOnder);
        void verbindVier (vakje* LinksBoven, vakje* LinksOnder, 
                          vakje* RechtsBoven, vakje* RechtsOnder);
        
        // Print het bord
        void print ();
        void printRij (vakje* rij);

        // Verwijder het bord
        void verwijder ();
        void verwijderRij (vakje* rij);

        // Zetten op het bord
        void speelZet (int x, int y);
        void randomZet ();
        void neemZetTerug ();

        // Check of een vakje bezet is
        bool isBezet (int hoogte, int breedte);

        // Speldoel
        void zetDoelOpEenRij (int doel);

        // Check of het spel klaar is
        int loopDirectie (vakje* startVakje, int directie);
        bool speldoelBereikt (int x, int y);
        bool isBordVol ();
        bool isKlaar ();

        // Bepaal aantal mogelijke vervolgspellen
        long long vervolgSpellen ();

        // Spelers
        char speler1, speler2;
        char speler1Kleur, speler2Kleur;

        // Aantal gespeelde zetten
        int gespeeldeZetten;

        // De stapel van zetten
        stapel Stapel;
}; //gobord