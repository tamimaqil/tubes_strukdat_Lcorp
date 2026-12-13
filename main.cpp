#include <iostream>
#include "Lcorp.h"

using namespace std;

int main() {
    const int max_Agen = 20;
    fasilitas f;
    creatFasilitas(f);

    adrDept controlTeam = allocateDept("control team(malkuth)");
    addDept(f, controlTeam);

    addAbnoDept(controlTeam, allocateAbno("one sin hundred good deed ", "zayin", 0));
    addAbnoDept(controlTeam, allocateAbno("queen of hatred ", "waw", 2));
    addAbnoDept(controlTeam, allocateAbno("nothing there ", "aleph", 1));

    int jumlahAgen = 3;
    agent DaftarAgen[max_Agen] {
        {5, "bong-bong"},
        {3, "yum-yum"},
        {1, "ed"}
    };

    BreachQ breach;
    createQueue(breach);

    bool running = true;
    while(running) {
        if(isEmptyQueue(breach)) {
            showFasilitas(f);
            int menu;
            cout << "1.work\n";
            cout << "2.tambah abno\n";
            cout << "3. tambah agen\n";
            cin >> menu;

            if(menu == 0) {
                running = false;
                break;
            }
            else if(menu == 1) {
                int pilihAbno, HasilK;
                cout <<"\npilih abnormality untuk kerja: ";
                cin >> pilihAbno;
                if(pilihAbno == 0) {
                    break;
            }
            adrAbno target = searchAbno(controlTeam, pilihAbno);
            if(target == nullptr) {
                cout << "abnormality tidak ditemukan";
                continue;
            }
            int targetRisk = Jresiko(target->info.riskLevel);
            cout << "\npilih agen untuk kerja: "<< target->info.nama << "(risk lvl: " << targetRisk << "):\n";
            for(int i = 0; i < jumlahAgen; i++) {
                cout << " " << (i + 1) << " {"<< DaftarAgen[i].nama << "| rank:" << DaftarAgen[i].rank << "}\n";

            }
            int pilihAgent;
            cout << "pilih Agent: ";
            cin >> pilihAgent;
            if(pilihAgent < 1 || pilihAgent > jumlahAgen) {
                cout << "agen tidak ditemukan";
                continue;
            }
            agent Agentwork = DaftarAgen[pilihAgent - 1];
            int Peluang;
            if(Agentwork.rank > targetRisk) {
                Peluang = 90;
            }else if(Agentwork.rank == targetRisk) {
                Peluang = 70;
            }else{
                Peluang = 20;
            }
            int roll =(rand() % 100) + 1;
            cout << ">> " << Agentwork.nama << " " << " rank: " << Agentwork.rank << " bekerja dengan ->  " << " " << target->info.nama << " " << " lvl: " << target->info.riskLevel;
            cout << " hasil roll: " << roll << "\n";

            if(roll <= Peluang) {
                target->info.eBox += 10;
                cout << "hasil kerja: sukses(+ 10 enkaplin box)\n";
            }else{
                if(CanBreach(target)) {
                   target->info.qliphothCounter--;
                   cout << "hasil kerja: gagal(qliphoth counter turun jadi: " << target->info.qliphothCounter << ")\n";
                   if(target->info.qliphothCounter == 0){
                    cout << "Peringatan!! " << target->info.nama << "risk: " << target->info.riskLevel << "telah kabur\n";
                    cout << "pindah ke mode supression \n";
                    BreachEnqueue(breach, target);
                    PauseClear();
                    }
                }
            }
        }
        else if(menu == 2) {
            string nama, riskLevel;
            int pilihRisk, maxQliphoth;

            cout << "masukan nama abno: ";
            cin.ignore(1000, '\n');
            getline(cin, nama);

            cout << "pilih risk level:\n";
            cout << "1. zayin\n";
            cout << "2. teth\n";
            cout << "3. he\n";
            cout << "4. waw\n";
            cout << "5. aleph\n";
            cin >> pilihRisk;
            if(pilihRisk == 0) {
                continue;
            }

            switch(pilihRisk) {
                case 1: riskLevel = "zayin"; break;
                case 2: riskLevel = "teth"; break;
                case 3: riskLevel = "he"; break;
                case 4: riskLevel = "waw"; break;
                case 5: riskLevel = "aleph"; break;
                default:
                    cout << "pilihan tidak valid\n";
                    continue;
            }
            if(pilihRisk == 1) {
                maxQliphoth = 0;
            }else{
                cout << "masukan xax qliphoth: ";
                cin >> maxQliphoth;
                if(maxQliphoth == 0) {
                    continue;
                }
                if(maxQliphoth < 1) {
                    maxQliphoth = 1;
                }
            }
            addAbnoDept(controlTeam, allocateAbno(nama, riskLevel, maxQliphoth));
            cout << "abnormality " << nama << "telah ditambahkan\n";
            PauseClear();
        }
        else if(menu == 3) {
            cout << "tambah agen\n";
            if(jumlahAgen >= max_Agen) {
                cout << "agen penuh: " << max_Agen;
                continue;
            }
            string namaAgen;
            int rankAgen;

            cout << "masukan nama agen: ";
            cin.ignore(1000, '\n');
            cin >> namaAgen;
            if(namaAgen == "0"){
            continue;
        }
        cout << "masukan rank agen: ";
        cin >> rankAgen;
        if(rankAgen == 0) {
            continue;
        }
        if(rankAgen < 1 || rankAgen > 5) {
            cout << "rank 1 - 5";
            continue;
        }
        DaftarAgen[jumlahAgen].nama = namaAgen;
        DaftarAgen[jumlahAgen].rank = rankAgen;
        jumlahAgen++;
        cout << "agen " << namaAgen << "rank: " << rankAgen << "telah ditambah";
        PauseClear();
        }
    }else{
        adrAbno targetBreach = breach.head->targetAbno;
        int targetrisk = Jresiko(targetBreach->info.riskLevel);
        string trumpet;
        switch(targetrisk) {
            case 5:
                trumpet = "third_trumpet";
                break;
            case 4:
                trumpet = "third_trumpet";
                break;
            case 3:
            case 2:
                trumpet = "first_trumpet";
                break;
            default:
                trumpet = "warning";
                break;
        }
        cout << "mode supression: " << trumpet << "\n";
        showBreachqueue(breach);

        cout << "\n agent yang tersedia:\n";
        for(int i = 0; i < jumlahAgen; i++) {
            cout << " " << (i + 1) << ". " << DaftarAgen[i].nama << " "<< "rank: " << DaftarAgen[i].rank << "\n";
            }

            int pilihAgen;
            cout << "pilih agen: ";
            cin >> pilihAgen;
            if(pilihAgen < 1 || pilihAgen > jumlahAgen) {
                cout << "pilihan tidak valid";
                continue;
        }
        agent agenTerpilih = DaftarAgen[pilihAgen - 1];
        cout << ">> " << agenTerpilih.nama << " | Rank: " << agenTerpilih.rank << " <<" << " supress -> " << " >> " << targetBreach->info.nama << " | risk: " << targetBreach->info.riskLevel;
        if(agenTerpilih.rank >= targetrisk) {
            cout << "supress berhasil" << targetBreach->info.nama << "telah diamankan\n";
            targetBreach->info.qliphothCounter = targetBreach->info.Maxqliphoth;
            BreachDequeue(breach);

            if(isEmptyQueue(breach)) {
                cout << "semua abnormality berhasil diamankan";

                PauseClear();
            }
        }else{
            cout << "supress gagal";
            adrAbno p = controlTeam->firstAbno;
            while(p != nullptr) {
                if(CanBreach(p) && !inBreachQueue(breach, p)) {
                    p->info.qliphothCounter = 0;
                    BreachEnqueue(breach, p);
                    cout << "meltdown!!" << p->info.nama << "telah kabur\n";
                    break;
                }
                p = p->next;
            }
        }
    }
}

return 0;
}
