// informatie over de x en y positie van de zet
class zet {
    public:
        int x;
        int y;
}; // zet

class item {
    public:
        item ( );
        item* beneden;
        zet* info;
}; // item

class stapel {
    public:
        stapel ();
        ~stapel ();
        bool isLeeg ();
        void plaats (int x, int y);
        void haalBovensteWeg ();
        zet* krijgBovensteZet ();

    private:
        item* bovenste;
}; // stapel

