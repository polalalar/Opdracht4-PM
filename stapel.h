#include "gobord.h"

class stapel {
    public:
        stapel ();
        bool isLeeg ();
        void plaats (vakje* vakje);
        void haal (vakje* &vakje);

    private:
        item* bovenste;
}; // stapel

class item {
    public:
        item ( vakje* vakje );
        item ( );
        item* volgende;
        vakje* info;
}; // item