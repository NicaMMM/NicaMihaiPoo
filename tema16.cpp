#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>

using namespace std;

class ExceptieCustom : public exception
{
private:
	string mesaj;
public:
	ExceptieCustom(const char* mesaj) : mesaj(mesaj) {}

	const char* what() const noexcept override
	{
		return this->mesaj.c_str();
	}
};

enum Pozitie { Portar = 1, Fundas = 4, Mijlocas = 10, Atacant = 9, Patron = 100 };

class Fotbalist
{
private:
	string nume;
	int nrTricou;
	Pozitie pozitie;
	float salariu;

public:
	Fotbalist()
	{
		this->nume = "X";
		this->nrTricou = 0;
		this->pozitie = Portar;
		this->salariu = 0;
	}

	Fotbalist(string nume, int nrTricou, Pozitie pozitie, float salariu)
	{
		this->nume = nume;
		this->nrTricou = nrTricou;
		this->pozitie = pozitie;
		this->salariu = salariu;
	}

	string getnume()
	{
		return this->nume;
	}
	int getnrTricou()
	{
		return this->nrTricou;
	}
	Pozitie getpozitie()
	{
		return this->pozitie;
	}
	float getsalariu()
	{
		return this->salariu;
	}
};

class Echipa
{
	Fotbalist* fotbalisti;
	int nrFotbalisti;
	string denumire;
public:
	Echipa()
	{
		this->nrFotbalisti = 0;
		this->fotbalisti = nullptr;
		this->denumire = "???";
	}

	Echipa(string denumire, int nrFotbalisti, string* nume, int* nrTricou, Pozitie* pozitie, float* salariu)
	{
		this->denumire = denumire;
		this->nrFotbalisti = nrFotbalisti;
		if (this->nrFotbalisti > 0 && nume != nullptr && nrTricou != nullptr && pozitie != nullptr && salariu != nullptr)
		{
			this->fotbalisti = new Fotbalist[nrFotbalisti];
			for (int i = 0; i < this->nrFotbalisti; i++)
			{
				this->fotbalisti[i] = Fotbalist(nume[i], nrTricou[i], pozitie[i], salariu[i]);
			}
		}
		else
		{
			this->fotbalisti = nullptr;
		}
	}

	Echipa(const Echipa& e)
	{
		this->denumire = e.denumire;
		this->nrFotbalisti = e.nrFotbalisti;
		if (e.fotbalisti != nullptr && e.nrFotbalisti > 0)
		{
			this->fotbalisti = new Fotbalist[e.nrFotbalisti];
			for (int i = 0; i < e.nrFotbalisti; i++)
				this->fotbalisti[i] = e.fotbalisti[i];
		}
		else
		{
			this->fotbalisti = nullptr;
		}
	}

	Echipa& operator=(const Echipa& e)
	{
		if (this != &e)
		{
			if (this->fotbalisti != nullptr)
			{
				delete[] this->fotbalisti;
				this->fotbalisti = nullptr;
			}
			this->denumire = e.denumire;
			this->nrFotbalisti = e.nrFotbalisti;
			if (e.fotbalisti != nullptr && e.nrFotbalisti > 0)
			{
				this->fotbalisti = new Fotbalist[e.nrFotbalisti];
				for (int i = 0; i < e.nrFotbalisti; i++)
					this->fotbalisti[i] = e.fotbalisti[i];
			}
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const Echipa& e);

	~Echipa()
	{
		if (this->fotbalisti != nullptr)
		{
			delete[] this->fotbalisti;
			this->fotbalisti = nullptr;
		}
	}
};

ostream& operator<<(ostream& out, const Echipa& e)
{
	out << endl << "Echipa: " << e.denumire << "--->" << e.nrFotbalisti << " fotbalisti: ";
	if (e.fotbalisti != nullptr)
	{
		for (int i = 0; i < e.nrFotbalisti; i++)
		{
			out << endl << "  ->";
			out << "Nume: " << e.fotbalisti[i].getnume();
			out << endl << "    NrTricou: " << e.fotbalisti[i].getnrTricou();
			out << endl << "    Salariu: " << e.fotbalisti[i].getsalariu() << " mii euro;";
			out << endl << "    ";
			if (e.fotbalisti[i].getpozitie() == Portar)
				out << "Post: Portar";
			if (e.fotbalisti[i].getpozitie() == Fundas)
				out << "Post: Fundas";
			if (e.fotbalisti[i].getpozitie() == Mijlocas)
				out << "Post: Mijlocas";
			if (e.fotbalisti[i].getpozitie() == Atacant)
				out << "Post: Atacant";
			if (e.fotbalisti[i].getpozitie() == Patron)
				out << "Post: Patron";
			out << endl;
		}
	}
	return out;
}

int main()
{
	string* numeE1 = new string[6]{ "Igor Nikic", "Sergio Ramos", "Xian Emmers", "Cristiano Ronaldo", "Nica Mihai", "Gigi Becali" };
	int* nrTricouE1 = new int[6]{ 12, 7, 27, 9, 30, 0 };
	Pozitie* pozitiiE1 = new Pozitie[6]{ Portar, Atacant, Mijlocas, Atacant, Fundas, Patron };
	float* salariiE1 = new float[6]{ 15.000f, 30.000f, 35.000f, 40.0000f, 17.000f, 10.0f };
	Echipa E1("FC Arges", 6, numeE1, nrTricouE1, pozitiiE1, salariiE1);
	cout << E1;

	delete[] numeE1;
	delete[] nrTricouE1;
	delete[] pozitiiE1;
	delete[] salariiE1;

	return 0;
}