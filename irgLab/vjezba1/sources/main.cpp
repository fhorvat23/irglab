// Local Headers

// System Headers
#include "Grafika.h"

// Standard Headers
#include <cstdio>
#include <cstdlib>

#include <iostream>

int width = 97, height = 97;
std::vector<std::pair<int, int> >klikovi;
bool odsijecanje = false;
bool inverted = false;

double euclid_distance(int x0, int y0, int x1, int y1) {
	return sqrt((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0));
}

bool check_in(int x, int y) {
	bool in = true;
	if (odsijecanje) {
		if (inverted)
			in = (x <= width / 4 || x >= 3 * width / 4) || (y <= height / 4 || y >= 3 * height / 4);
		else
			in = (x >= width / 4 && x <= 3 * width / 4) && (y >= height / 4 && y <= 3 * height / 4);
	}
	return in;
}

void osvijetliFragmentOdsijecanje(Grafika& grafika, int x, int y, glm::vec3 boja) {
	bool in = true;
	if (odsijecanje)
		in = check_in(x, y);
	if (in)
		grafika.osvijetliFragment(x, y, boja);

}

// bresenham za crtanje od 0 do +90
void bresenham_cp(Grafika &grafika, int x0, int y0, int x1, int y1) {
	int x, yc, korekcija;
	int a, yf;

	glm::vec3 boja;

	bool in = check_in(x0, y0);
	in = in * check_in(x1, y1);
	if (in)
		boja = { 0, 0, 1 };
	else
		boja = { 1, 0, 0 };

	double full_dist = euclid_distance(x0, y0, x1, y1);
	double factor;
	if (y1 - y0 <= x1 - x0) {
		a = 2 * (y1 - y0);
		yc = y0; yf = -(x1 - x0); korekcija = -2 * (x1 - x0);
		for (x = x0; x <= x1; x++) {
			factor = euclid_distance(x0, y0, x, yc) / full_dist;
			boja[1] = factor;
			//grafika.osvijetliFragment(x, yc, glm::vec3(0, 0, 1));
			osvijetliFragmentOdsijecanje(grafika, x, yc, boja);
			yf += a;
			if (yf >= 0) {
				yf += korekcija;
				yc++;
			}
		}
	}
	else {
		//zamijeni x i y
		x = x1; x1 = y1; y1 = x;
		x = x0; x0 = y0; y0 = x;
		a = 2 * (y1 - y0);
		yc = y0; yf = -(x1 - x0); korekcija = -2 * (x1 - x0);
		for (x = x0; x <= x1; x++) {
			factor = euclid_distance(x0, y0, x, yc) / full_dist;
			boja[1] = factor;
			//grafika.osvijetliFragment(yc, x, glm::vec3(0, 0, 1));
			osvijetliFragmentOdsijecanje(grafika, yc, x, boja);
			yf += a;
			if (yf >= 0) {
				yf += korekcija;
				yc++;
			}
		}
	}
}

// bresenham za kutove od 0 do -90
void bresenham_cn(Grafika &grafika, int x0, int y0, int x1, int y1) {
	int x, yc, korekcija;
	int a, yf;

	glm::vec3 boja;

	bool in = check_in(x0, y0);
	in = in * check_in(x1, y1);
	if (in)
		boja = { 0, 0, 1 };
	else
		boja = { 1, 0, 0 };

	double full_dist = euclid_distance(x0, y0, x1, y1);
	double factor;
	if (-(y1 - y0) <= x1 - x0) {
		a = 2 * (y1 - y0);
		yc = y0; yf = (x1 - x0); korekcija = 2 * (x1 - x0);
		for (x = x0; x <= x1; x++) {
			factor = euclid_distance(x0, y0, x, yc) / full_dist;
			boja[1] = factor;
			//grafika.osvijetliFragment(x, yc, glm::vec3(0, 0, 1));
			osvijetliFragmentOdsijecanje(grafika, x, yc, boja);
			yf += a;
			if (yf <= 0) {
				yf += korekcija;
				yc--;
			}
		}
	}
	else {
		//zamijeni x i y
		x = x1; x1 = y0; y0 = x;
		x = x0; x0 = y1; y1 = x;
		a = 2 * (y1 - y0);
		yc = y0; yf = (x1 - x0); korekcija = 2 * (x1 - x0);
		for (x = x0; x <= x1; x++) {
			factor = euclid_distance(x0, y0, x, yc) / full_dist;
			boja[1] = factor;
			/*grafika.osvijetliFragment(yc, x, glm::vec3(0, 0, 1));*/
			osvijetliFragmentOdsijecanje(grafika, yc, x, boja);
			yf += a;
			if (yf <= 0) {
				yf += korekcija;
				yc--;
			}
		}
	}
}

void iscrtajLiniju(Grafika &grafika, int x0, int y0, int x1, int y1) {
	//grafika.osvijetliFragment(x0, y0, glm::vec3(0, 0.8, 0));

	//odabir varijante bresenhama i algoritam
	if (x0 <= x1) {
		if (y0 <= y1)
			bresenham_cp(grafika, x0, y0, x1, y1);
		else
			bresenham_cn(grafika, x0, y0, x1, y1);
	} else {
		if (y0 >= y1)
			bresenham_cp(grafika, x1, y1, x0, y0);
		else
			bresenham_cn(grafika, x1, y1, x0, y0);
	}
}

void klikMisa(int x, int y, int vrsta) {

	if (vrsta == 0)
		std::cout << "lijevi:";
	if (vrsta == 1)
		std::cout << "desni:";
	if (vrsta == 2)
		std::cout << "srednji" << std::endl;

	if (vrsta != 2) {
		std::cout << x << " " << y << std::endl;
		if (vrsta == 1 && odsijecanje) {
			inverted = !inverted;
			std::cout << inverted;
		}
		else
			klikovi.push_back(std::make_pair(x, y));
	}
	else {
		odsijecanje = !odsijecanje;
		std::cout << odsijecanje;
	}
}

int main(int argc, char * argv[]) {

	std::cout << argv[0] << std::endl;
	Grafika grafika(width, height, glm::vec3(0, 0, 0), argv[0]);

	//prosljeduje se pokazivac na funkciju. Ta funkcija ce se pozvati kada korisnik pritisne misem
	grafika.registrirajFunkcijuZaKlikMisa(klikMisa);

	while (grafika.trebaZatvoriti()) {

		//osvjezavanje pozicija razlicitih objekata i fizikalna simulacija bi se izvrsavala u ovom dijelu

		grafika.pobrisiProzor();

		//iscrtavanje uzorka sahovnice
		for (int i = 0; i < height; i += 1)
			for (int j = 0; j < width; j += 1) {
				if ((i + j) % 2 == 0)
					grafika.osvijetliFragment(i, j, glm::vec3(0.1, 0.1, 0.1));
				if (i % 10 == 0 && j % 10 == 0)
					grafika.osvijetliFragment(i, j, glm::vec3(0.15, 0.15, 0.2));
			}


		//iscrtavanje pritisnutih fragmenata
		//ishodiste koordinatnog sustava za operacijski sustav je u gornjem lijevom kutu, a za OpenGL je u donjem lijevom, pa je potrebno okrenuti predznak
		for (int i = 0; i < klikovi.size(); i+=2) {
			if (klikovi.size()%2==1)
				//grafika.osvijetliFragment(klikovi[i].first, height - klikovi[i].second - 1, glm::vec3(0.6, 0.2, 0));
				grafika.osvijetliFragment(klikovi.back().first, height - klikovi.back().second - 1, glm::vec3(0.6, 0.2, 0));
			if (klikovi.size() >= 2 && i < klikovi.size()-1)
				iscrtajLiniju(grafika, klikovi[i].first, height - klikovi[i].second - 1, klikovi[i+1].first, height - klikovi[i + 1].second - 1);
		}
		if (odsijecanje) {
			iscrtajLiniju(grafika, width / 4, height / 4, 3 * width / 4, height / 4);
			iscrtajLiniju(grafika, 3*width / 4, height / 4, 3 * width / 4, 3*height / 4);
			iscrtajLiniju(grafika, 3*width / 4, 3*height / 4, width / 4, 3* height / 4);
			iscrtajLiniju(grafika, width / 4, 3 * height / 4, width / 4, height / 4);

			/*bool in;
			for (int i = 0; i < height; i += 1) {
				for (int j = 0; j < width; j += 1) {
					if (!inverted)
						in = (j < width / 4 || j > 3 * width / 4) || (i < height / 4 || i > 3 * height / 4);
					else
						in = (j > width / 4 || j < 3 * width / 4) || (i > height / 4 || i < 3 * height / 4);
					if (in) {
						if (i % 10 == 0 && j % 10 == 0)
							grafika.osvijetliFragment(i, j, glm::vec3(0.15, 0.15, 0.2));
						else if ((i + j) % 2 == 0)
							grafika.osvijetliFragment(i, j, glm::vec3(0.1, 0.1, 0.1));
						else
							grafika.osvijetliFragment(i, j, glm::vec3(0, 0, 0));
					}
				}
			}*/
		}

		grafika.iscrtajRaster();

		//kako program ne bi trosio previse resursa, na kraj petlje se moze dodati poziv funkcije za cekanje
		//kao npr Sleep ili od c++11 na dalje this_thread::sleep_for(chrono::milliseconds(16));
	}   
	

    return EXIT_SUCCESS;
}
