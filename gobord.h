// file gobord.h
#include "stapel.h"

class vakje {
    public:
        char kleur;       //     7 0 1
        vakje* buren[8];  //     6   2
        vakje ( );        //     5 4 3
};//bordvakje

class gobord {
    private:
        vakje* ingang;
        // TODO
    public:
        int breedte, hoogte;
        gobord ( );
        void maakGobord (int hoogte, int breedte);
        vakje* gobordMaakRij (int breedte);
        void verbindRijen (vakje* ingangBoven, vakje* ingangOnder);
        void verbindVier (vakje* LinksBoven, vakje* LinksOnder, vakje* RechtsBoven, vakje* RechtsOnder);
        vakje* krijgVakje (int m, int n);
        void verwijderRij (vakje* rij);
        void printRij (vakje* rij);
        void verwijderGobord ();
        void speelZet (int x, int y,char kleur);
        void randomZet (char kleur);
        void print ();
        bool isBezet (int hoogte, int breedte);
        void zetDoelOpEenRij (int doel);
        bool speldoelBereikt (int x, int y);
        bool isBordVol ();
        bool isKlaar ();
        long long vervolgSpellen ();
        int loopDirectie (vakje* startVakje, int directie, char kleur);
        void neemZetTerug ();

        int doelOpEenRij;
        char speler1, speler2;
        char speler1Kleur, speler2Kleur;

        stapel Stapel;
        int gespeeldeZetten;

        
};//gobord
