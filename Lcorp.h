#ifndef LCORP_H_INCLUDED
#define LCORP_H_INCLUDED

using namespace std;

struct abnormality {
    string nama;
    string riskLevel;
    int qliphothCounter;
    int Maxqliphoth;
    int eBox;
};

struct agent {
    int rank;
    string nama;
};

struct elmAbno {
    abnormality info;
    elmAbno *next;
};

typedef elmAbno *adrAbno;
struct elmDept {
    string namaDept;
    adrAbno firstAbno;
    elmDept *next;
};

typedef elmDept *adrDept;

struct fasilitas {
    adrDept firstDept;
};

struct elmqueue {
    adrAbno targetAbno;
    elmqueue *next;
};
typedef elmqueue *adrqueue;

struct BreachQ {
    adrqueue head;
    adrqueue tail;
};

void clearScreen();
void PauseClear();
void creatFasilitas(fasilitas &f);
int Jresiko(string risk);
adrDept allocateDept(string nama);
adrAbno allocateAbno(string nama, string risk, int maxQ);
void addDept(fasilitas &f, adrDept D);
void addAbnoDept(adrDept D, adrAbno A);
adrAbno searchAbno(adrDept D, int index);
void showFasilitas(fasilitas f);

bool CanBreach(adrAbno A);
void createQueue(BreachQ &Q);
bool isEmptyQueue(BreachQ Q);
bool Breach(BreachQ Q, adrAbno target);
bool inBreachQueue(BreachQ Q, adrAbno target);
void BreachEnqueue(BreachQ &Q, adrAbno target);
void BreachDequeue(BreachQ &Q);
void showBreachqueue(BreachQ Q);


#endif // LCORP_H_INCLUDED
