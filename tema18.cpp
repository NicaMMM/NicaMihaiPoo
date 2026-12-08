#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <exception>
#include <string>

using namespace std;

class ExceptieProdus : public exception {
	string mesaj;
public:
	ExceptieProdus(const char* msg) : mesaj(msg) {}
	const char* what() const noexcept override {
		return mesaj.c_str();
	}
};

class Produs {
	const int codBare;
	char* nume;
	int nrLuni;
	float* vanzariLunare;
	double pretUnitar;
	static int contorProduse;

public:
	Produs() : codBare(0), nume(nullptr), nrLuni(0), vanzariLunare(nullptr), pretUnitar(0.0) {}

	Produs(const char* nume, double pretUnitar, int nrLuni, const float* vanzariLunare) : codBare(++contorProduse) {
		if (pretUnitar < 0) throw ExceptieProdus("Pretul nu poate fi negativ!");
		if (nrLuni < 0) throw ExceptieProdus("Numarul de luni este invalid!");

		if (nume != nullptr) {
			this->nume = new char[strlen(nume) + 1];
			strcpy(this->nume, nume);
		} else {
			this->nume = nullptr;
		}

		this->pretUnitar = pretUnitar;
		this->nrLuni = nrLuni;

		if (vanzariLunare != nullptr && nrLuni > 0) {
			this->vanzariLunare = new float[nrLuni];
			for (int i = 0; i < nrLuni; i++)
				this->vanzariLunare[i] = vanzariLunare[i];
		} else {
			this->vanzariLunare = nullptr;
		}
	}

	Produs(const Produs& p) : codBare(++contorProduse) {
		if (p.nume != nullptr) {
			this->nume = new char[strlen(p.nume) + 1];
			strcpy(this->nume, p.nume);
		} else {
			this->nume = nullptr;
		}

		this->pretUnitar = p.pretUnitar;
		this->nrLuni = p.nrLuni;

		if (p.vanzariLunare != nullptr && p.nrLuni > 0) {
			this->vanzariLunare = new float[p.nrLuni];
			for (int i = 0; i < p.nrLuni; i++)
				this->vanzariLunare[i] = p.vanzariLunare[i];
		} else {
			this->vanzariLunare = nullptr;
		}
	}

	~Produs() {
		delete[] this->nume;
		delete[] this->vanzariLunare;
	}

	Produs& operator=(const Produs& p) {
		if (this != &p) {
			delete[] this->nume;
			delete[] this->vanzariLunare;

			if (p.nume != nullptr) {
				this->nume = new char[strlen(p.nume) + 1];
				strcpy(this->nume, p.nume);
			} else {
				this->nume = nullptr;
			}

			this->pretUnitar = p.pretUnitar;
			this->nrLuni = p.nrLuni;

			if (p.vanzariLunare != nullptr && p.nrLuni > 0) {
				this->vanzariLunare = new float[p.nrLuni];
				for (int i = 0; i < p.nrLuni; i++)
					this->vanzariLunare[i] = p.vanzariLunare[i];
			} else {
				this->vanzariLunare = nullptr;
			}
		}
		return *this;
	}

	bool operator!() const {
		return this->nrLuni == 0 || this->vanzariLunare == nullptr;
	}

	Produs& operator+=(double adaos) {
		if (adaos < 0) throw ExceptieProdus("Adaosul trebuie sa fie pozitiv!");
		this->pretUnitar += adaos;
		return *this;
	}

	Produs& operator++() {
		this->pretUnitar++;
		return *this;
	}

	Produs operator++(int) {
		Produs copie = *this;
		this->pretUnitar++;
		return copie;
	}

	float& operator[](int index) {
		if (index < 0 || index >= this->nrLuni)
			throw ExceptieProdus("Luna inexistenta!");
		return this->vanzariLunare[index];
	}

	Produs& operator()(float vanzareNoua) {
		if (vanzareNoua < 0) throw ExceptieProdus("Vanzarea nu poate fi negativa!");
		float* temp = new float[this->nrLuni + 1];
		for (int i = 0; i < this->nrLuni; i++)
			temp[i] = this->vanzariLunare[i];
		temp[this->nrLuni] = vanzareNoua;

		delete[] this->vanzariLunare;
		this->vanzariLunare = temp;
		this->nrLuni++;
		return *this;
	}

	explicit operator double() const {
		if (this->nrLuni == 0) return 0;
		double suma = 0;
		for (int i = 0; i < this->nrLuni; i++)
			suma += this->vanzariLunare[i];
		return suma / this->nrLuni;
	}

	friend ostream& operator<<(ostream& out, const Produs& p) {
		out << "\nCod: " << p.codBare << " | Nume: " << (p.nume ? p.nume : "N/A")
			<< " | Pret: " << p.pretUnitar << " RON | Vanzari (" << p.nrLuni << " luni): ";
		for (int i = 0; i < p.nrLuni; i++)
			out << p.vanzariLunare[i] << " ";
		return out;
	}
};

int Produs::contorProduse = 100;

int main() {
	float istoric[] = { 1200.5f, 1500.0f, 980.0f };
	Produs p1("Laptop Gaming", 4500.0, 3, istoric);

	p1(2100.0f);
	p1[0] = 1350.0f;
	p1 += 250.0;

	cout << p1;
	cout << "\nMedia vanzarilor: " << (double)p1 << " RON" << endl;

	return 0;
}