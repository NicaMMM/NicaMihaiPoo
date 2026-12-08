#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <exception>

using namespace std;

class ExceptieCurs : public exception {
	string mesaj;
public:
	ExceptieCurs(const char* mesaj) : mesaj(mesaj) {}
	const char* what() const noexcept override {
		return mesaj.c_str();
	}
};

enum Nivel { Incepator = 1, Intermediar = 2, Avansat = 3 };

class Curs {
	const int codCurs;
	float durataOre;
	int nrStudenti;
	bool esteOnline;
	string* studentiInscrisi;
	string materie;
	Nivel nivel;
	static int contorCursuri;

public:
	Curs() : codCurs(++contorCursuri) {
		this->durataOre = 0;
		this->nrStudenti = 0;
		this->materie = "Necunoscuta";
		this->nivel = Incepator;
		this->esteOnline = false;
		this->studentiInscrisi = nullptr;
	}

	Curs(float durataOre, string materie, bool esteOnline, Nivel nivel, int nrStudenti, const string* studentiInscrisi) : codCurs(++contorCursuri) {
		if (durataOre < 0) throw ExceptieCurs("Durata nu poate fi negativa!");
		if (nrStudenti < 0) throw ExceptieCurs("Numarul de studenti nu poate fi negativ!");

		this->durataOre = durataOre;
		this->materie = materie;
		this->esteOnline = esteOnline;
		this->nivel = nivel;
		this->nrStudenti = nrStudenti;

		if (studentiInscrisi != nullptr && nrStudenti > 0) {
			this->studentiInscrisi = new string[this->nrStudenti];
			for (int i = 0; i < this->nrStudenti; i++) {
				this->studentiInscrisi[i] = studentiInscrisi[i];
			}
		} else {
			this->studentiInscrisi = nullptr;
		}
	}

	Curs(const Curs& copie) : codCurs(++contorCursuri) {
		this->durataOre = copie.durataOre;
		this->materie = copie.materie;
		this->esteOnline = copie.esteOnline;
		this->nivel = copie.nivel;
		this->nrStudenti = copie.nrStudenti;

		if (copie.studentiInscrisi != nullptr && copie.nrStudenti > 0) {
			this->studentiInscrisi = new string[copie.nrStudenti];
			for (int i = 0; i < copie.nrStudenti; i++)
				this->studentiInscrisi[i] = copie.studentiInscrisi[i];
		} else {
			this->studentiInscrisi = nullptr;
		}
	}

	~Curs() {
		delete[] this->studentiInscrisi;
	}

	Curs& operator=(const Curs& c) {
		if (this != &c) {
			delete[] this->studentiInscrisi;

			this->durataOre = c.durataOre;
			this->materie = c.materie;
			this->esteOnline = c.esteOnline;
			this->nivel = c.nivel;
			this->nrStudenti = c.nrStudenti;

			if (c.studentiInscrisi != nullptr && c.nrStudenti > 0) {
				this->studentiInscrisi = new string[c.nrStudenti];
				for (int i = 0; i < c.nrStudenti; i++)
					this->studentiInscrisi[i] = c.studentiInscrisi[i];
			} else {
				this->studentiInscrisi = nullptr;
			}
		}
		return *this;
	}

	Curs& operator++() {
		this->durataOre++;
		return *this;
	}

	Curs operator++(int) {
		Curs copie = *this;
		this->durataOre++;
		return copie;
	}

	string operator[](int index) const {
		if (index >= 0 && index < this->nrStudenti)
			return this->studentiInscrisi[index];
		throw ExceptieCurs("Index student invalid!");
	}

	bool operator<=(const Curs& c) const {
		return this->durataOre <= c.durataOre;
	}

	bool operator!=(int ore) const {
		if (ore <= 0)
			throw ExceptieCurs("Durata de comparatie invalida!");
		return this->durataOre != ore;
	}

	Curs& operator*=(const Curs& c) {
		this->durataOre *= c.durataOre;
		return *this;
	}

	Curs operator+(int oreExtra) const {
		if (oreExtra <= 0)
			throw ExceptieCurs("Orele adaugate trebuie sa fie pozitive!");
		Curs copie = *this;
		copie.durataOre += oreExtra;
		return copie;
	}

	explicit operator Nivel() const {
		return this->nivel;
	}

	Curs& operator()(int pozitie) {
		if (pozitie < 0 || pozitie >= this->nrStudenti)
			throw ExceptieCurs("Pozitie student invalida!");

		if (this->nrStudenti == 1) {
			delete[] this->studentiInscrisi;
			this->studentiInscrisi = nullptr;
			this->nrStudenti = 0;
			return *this;
		}

		string* vectorNou = new string[this->nrStudenti - 1];
		int j = 0;
		for (int i = 0; i < this->nrStudenti; i++) {
			if (i != pozitie) {
				vectorNou[j++] = this->studentiInscrisi[i];
			}
		}

		delete[] this->studentiInscrisi;
		this->studentiInscrisi = vectorNou;
		this->nrStudenti--;

		return *this;
	}

	friend ostream& operator<<(ostream& out, const Curs& c);
	friend istream& operator>>(istream& in, Curs& c);
};

int Curs::contorCursuri = 0;

ostream& operator<<(ostream& out, const Curs& c) {
	out << "\nCod Curs: " << c.codCurs;
	out << "\nMaterie: " << c.materie;
	out << "\nDurata: " << c.durataOre << " ore";
	out << "\nNivel: ";
	if (c.nivel == Incepator) out << "Incepator";
	else if (c.nivel == Intermediar) out << "Intermediar";
	else if (c.nivel == Avansat) out << "Avansat";
	out << "\nOnline: " << (c.esteOnline ? "DA" : "NU");
	out << "\nNr Studenti: " << c.nrStudenti;
	out << "\nStudenti: ";
	if (c.studentiInscrisi != nullptr) {
		for (int i = 0; i < c.nrStudenti; i++)
			out << c.studentiInscrisi[i] << " ";
	}
	return out;
}

istream& operator>>(istream& in, Curs& c) {
	cout << "\nDurata ore: ";
	in >> c.durataOre;
	cout << "Materie: ";
	in >> c.materie;
	cout << "Este online? (0-nu, 1-da): ";
	in >> c.esteOnline;
	int n;
	cout << "Nivel (1-Incepator, 2-Intermediar, 3-Avansat): ";
	in >> n;
	if (n == 1) c.nivel = Incepator;
	else if (n == 2) c.nivel = Intermediar;
	else if (n == 3) c.nivel = Avansat;

	cout << "Nr studenti: ";
	in >> c.nrStudenti;

	delete[] c.studentiInscrisi;
	if (c.nrStudenti > 0) {
		c.studentiInscrisi = new string[c.nrStudenti];
		cout << "Nume studenti: ";
		for (int i = 0; i < c.nrStudenti; i++)
			in >> c.studentiInscrisi[i];
	} else {
		c.studentiInscrisi = nullptr;
	}
	return in;
}

int main() {
	string studentiC1[] = { "Andrei", "Maria", "Elena" };
	Curs c1(30, "POO", true, Intermediar, 3, studentiC1);
	cout << c1 << endl;

	Curs c2 = ++c1;
	Curs c3 = c1++;

	try {
		cout << "\nStudentul 1: " << c1[1] << endl;
	} catch (const ExceptieCurs& e) {
		cout << "\n" << e.what() << endl;
	}

	Curs c4 = c1 + 10;
	Nivel nivelCurs = (Nivel)c4;
	cout << "\nNivel numeric: " << nivelCurs << endl;

	cout << "\nStergere student de pe pozitia 0:";
	cout << c1(0) << endl;

	return 0;
}