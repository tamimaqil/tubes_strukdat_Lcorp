#include <iostream>
#include "Lcorp.h"

using namespace std;
void clearScreen() {
    system("cls");
}
void PauseClear() {
    cout << "\n enter";
    cin.ignore(1000, '\n');
    cin.get();
    clearScreen();
}

void creatFasilitas(fasilitas &F) {
    F.firstDept = nullptr;
}

adrDept allocateDept(string nama) {
    adrDept d = new elmDept;
    d->namaDept = nama;
    d->firstAbno =nullptr;
    d->next = nullptr;
    return d;
}
int Jresiko(string risk) {
    if(risk == "zayin") return 1;
    if(risk == "teth") return 2;
    if(risk == "he") return 3;
    if(risk == "waw") return 4;
    if(risk == "aleph") return 5;
    return 0;
}

adrAbno allocateAbno(string nama, string risk, int maxQ) {
    adrAbno A = new elmAbno;
    A->info.nama = nama;
    A->info.riskLevel = risk;
    A->info.qliphothCounter = maxQ;
    A->info.Maxqliphoth = maxQ;
    A->info.eBox = 0;
    A->next = nullptr;
    return A;
}

void addDept(fasilitas &f, adrDept D) {
    if(f.firstDept == nullptr) {
        f.firstDept = D;
    }else{
        adrDept p = f.firstDept;
        while(p->next) {
            p = p->next;
        }
        p->next = D;
    }
}

void addAbnoDept(adrDept D, adrAbno A) {
    if(D->firstAbno == nullptr) {
        D->firstAbno = A;
    }else{
        adrAbno p = D->firstAbno;
        while(p->next) {
            p = p->next;
        }
        p->next = A;
    }
}

adrAbno searchAbno(adrDept D, int index) {
    adrAbno p = D->firstAbno;
    int i = 1;
    while(p) {
        if(i == index) {
            return p;
        }
        p = p->next;
        i++;
    }
    return nullptr;
}

void showFasilitas(fasilitas f) {
    cout << "\n (mode manajemen) \n";
    adrDept D  = f.firstDept;
    while(D) {
        cout << "departemen" << D->namaDept << "\n";
        adrAbno A = D->firstAbno;
        int no = 1;
        while(A) {
            cout << " " << no << ". " << A->info.nama << " | risk: " << A->info.riskLevel << " | lvl: " << Jresiko(A->info.riskLevel) << " | qliphoth: " << A->info.qliphothCounter << "/ " << A->info.Maxqliphoth << "| e-box: " << A->info.eBox << "\n ";
            A = A->next;
            no++;
        }
        D = D->next;
    }
}

bool CanBreach(adrAbno A) {
    return A != nullptr && A->info.Maxqliphoth > 0;
}

void createQueue(BreachQ &Q) {
    Q.head = nullptr;
}

bool isEmptyQueue(BreachQ Q) {
    return Q.head == nullptr;
}

void BreachEnqueue(BreachQ &Q, adrAbno target) {
    if(!CanBreach(target)) {
        return;
    }
    adrqueue n = new elmqueue;
    n->targetAbno = target;
    n->next =nullptr;

    int riskB = Jresiko(target->info.riskLevel);

    if(Q.head == nullptr || riskB > Jresiko(Q.head->targetAbno->info.riskLevel)) {
        n->next = Q.head;
        Q.head = n;
    }else{
        adrqueue p = Q.head;
        while(p->next && Jresiko(p->next->targetAbno->info.riskLevel) >= riskB) {
            p=p->next;
        }
        n->next = p->next;
        p->next = n;
    }
}

bool inBreachQueue(BreachQ Q, adrAbno target) {
    adrqueue p = Q.head;
    while(p != nullptr) {
        if(p->targetAbno == target) {
            return true;
        }
        p = p->next;
    }
    return false;
}

void BreachDequeue(BreachQ &Q) {
    if(Q.head == nullptr) {
        return;
    }
    adrqueue deq = Q.head;
    Q.head = Q.head->next;
    if(Q.head == nullptr) {
        Q.tail = nullptr;
    }
    delete deq;
}

void showBreachqueue(BreachQ Q) {
    cout << "antrian abno\n";
    adrqueue p = Q.head;
    int no = 1;
    while(p) {
         cout << " " << no << ". " << p->targetAbno->info.nama << " | risk: " << p->targetAbno->info.riskLevel << " | lvl: " << Jresiko(p->targetAbno->info.riskLevel);
         cout << endl;
         p = p->next;
         no++;
    }
}
