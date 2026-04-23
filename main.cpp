#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

class IBilet {
public:
    virtual int calculeazaDurata() const = 0;
    virtual double calculeazaCost() const = 0;
    virtual string getTip() const = 0;
    virtual string getNumar() const = 0;
    virtual ~IBilet() {}
};

class Bilet : public IBilet {
protected:
    string numar;
    string oraStart;
    string oraSfarsit;

public:
    Bilet(const string& numar, const string& oraStart, const string& oraSfarsit)
        : numar(numar), oraStart(oraStart), oraSfarsit(oraSfarsit) {}

    int calculeazaDurata() const override {
        int hStart, mStart, hSfarsit, mSfarsit;
        char sep;
        istringstream ssStart(oraStart);
        ssStart >> hStart >> sep >> mStart;
        istringstream ssSfarsit(oraSfarsit);
        ssSfarsit >> hSfarsit >> sep >> mSfarsit;
        return (hSfarsit * 60 + mSfarsit) - (hStart * 60 + mStart);
    }

    string getNumar() const override {
        return numar;
    }

    double calculeazaCost() const override = 0;
    string getTip() const override = 0;

    virtual ~Bilet() {}
};

class BiletStandard : public Bilet {
public:
    BiletStandard(const string& numar, const string& oraStart, const string& oraSfarsit)
        : Bilet(numar, oraStart, oraSfarsit) {}

    double calculeazaCost() const override {
        double ore = calculeazaDurata() / 60.0;
        return ore * 2.0;
    }

    string getTip() const override {
        return "BiletStandard";
    }
};

class Abonament : public Bilet {
public:
    Abonament(const string& numar, const string& oraStart, const string& oraSfarsit)
        : Bilet(numar, oraStart, oraSfarsit) {}

    double calculeazaCost() const override {
        return 50.0;
    }

    string getTip() const override {
        return "Abonament";
    }
};

class BiletReducere : public Bilet {
public:
    BiletReducere(const string& numar, const string& oraStart, const string& oraSfarsit)
        : Bilet(numar, oraStart, oraSfarsit) {}

    double calculeazaCost() const override {
        double ore = calculeazaDurata() / 60.0;
        return ore * 1.0;
    }

    string getTip() const override {
        return "BiletReducere";
    }
};

class BiletTuristic : public Bilet {
public:
    BiletTuristic(const string& numar, const string& oraStart, const string& oraSfarsit)
        : Bilet(numar, oraStart, oraSfarsit) {}

    double calculeazaCost() const override {
        return 10.0;
    }

    string getTip() const override {
        return "BiletTuristic";
    }
};

int main() {
    vector<IBilet*> bilete;

    ifstream fisier("bilete.txt");
    if (!fisier.is_open()) {
        cerr << "Eroare: fisierul bilete.txt nu a putut fi deschis!" << endl;
        return 1;
    }

    string linie;
    while (getline(fisier, linie)) {
        if (linie.empty()) continue;

        istringstream ss(linie);
        string tip, numar, oraStart, oraSfarsit;
        ss >> tip >> numar >> oraStart >> oraSfarsit;

        if (tip == "BiletStandard") {
            bilete.push_back(new BiletStandard(numar, oraStart, oraSfarsit));
        } else if (tip == "Abonament") {
            bilete.push_back(new Abonament(numar, oraStart, oraSfarsit));
        } else if (tip == "BiletReducere") {
            bilete.push_back(new BiletReducere(numar, oraStart, oraSfarsit));
        } else if (tip == "BiletTuristic") {
            bilete.push_back(new BiletTuristic(numar, oraStart, oraSfarsit));
        } else {
            cerr << "Tip necunoscut: " << tip << endl;
        }
    }
    fisier.close();


    for (const auto& bilet : bilete) {
        int durata = bilet->calculeazaDurata();
        double cost = bilet->calculeazaCost();
        cout << "Tip:     " << bilet->getTip() << endl;
        cout << "Numar:   " << bilet->getNumar() << endl;
        cout << "Durata:  " << durata << " minute (" << durata / 60 << "h " << durata % 60 << "min)" << endl;
        cout << "Cost:    " << cost << " lei" << endl;
        cout << " " << endl;
    }

    for (auto& bilet : bilete) {
        delete bilet;
    }
    bilete.clear();

    return 0;
}