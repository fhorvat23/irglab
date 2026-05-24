// Local Headers

// System Headers
#include "Grafika.h"

// Standard Headers
#include <cstdio>
#include <cstdlib>

#include <iostream>

struct iTocka2D {
	iTocka2D() = default;
	iTocka2D(std::pair<int, int>);
	int x;
	int y;
};

struct iBrid2D {
	int a = 0;
	int b = 0;
	int c = 0;
};

struct iPolyElem {
	iPolyElem() = default;
	iPolyElem(iTocka2D tocka);
	iTocka2D Vrh;
	iBrid2D Brid;
	bool lijevi = false;
};

std::vector<std::pair<int, int> >klikovi;
std::vector<std::pair<int, int> >tocke;
std::vector<iPolyElem> poligon;
std::vector<std::vector<iPolyElem>> poligoni;
int width = 97, height = 97;
bool fill = false;

double calcDistance(std::vector<iPolyElem>* poligon, int x, int y) {
	double norm_factor;
	double min_dist = std::numeric_limits<double>::infinity(), dist;
	for (iPolyElem& el : *poligon) {
		norm_factor = std::sqrt(el.Brid.a * el.Brid.a + el.Brid.b * el.Brid.b);
		dist = std::abs((x * el.Brid.a + (height-y-1) * el.Brid.b + el.Brid.c) / norm_factor);
		if (dist < min_dist) min_dist = dist;
	}
	return min_dist;
}

// bresenham za crtanje od 0 do +90
void bresenham_cp(Grafika& grafika, int x0, int y0, int x1, int y1, std::vector<iPolyElem>* poligon = nullptr) {
	int x, yc, korekcija;
	int a, yf;

	glm::vec3 boja{ 0, 0, 1 };
	double max_dist = std::max(width / 2.0, height / 2.0);

	if (y1 - y0 <= x1 - x0) {
		a = 2 * (y1 - y0);
		yc = y0; yf = -(x1 - x0); korekcija = -2 * (x1 - x0);
		for (x = x0; x <= x1; x++) {
			if (poligon) {
				double dist = calcDistance(poligon, x, yc);
				boja[0] = (max_dist/1.8 - calcDistance(poligon, x, yc)) / max_dist;
			}
			grafika.osvijetliFragment(x, yc, boja);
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
			if (poligon)
				boja[0] = (max_dist / 1.8 - calcDistance(poligon, yc, x)) / max_dist;
			grafika.osvijetliFragment(yc, x, boja);
			yf += a;
			if (yf >= 0) {
				yf += korekcija;
				yc++;
			}
		}
	}
}

// bresenham za kutove od 0 do -90
void bresenham_cn(Grafika& grafika, int x0, int y0, int x1, int y1, std::vector<iPolyElem>* poligon = nullptr) {
	int x, yc, korekcija;
	int a, yf;

	glm::vec3 boja{ 0, 0, 1 };
	double max_dist = std::max(width / 2.0, height / 2.0);

	if (-(y1 - y0) <= x1 - x0) {
		a = 2 * (y1 - y0);
		yc = y0; yf = (x1 - x0); korekcija = 2 * (x1 - x0);
		for (x = x0; x <= x1; x++) {
			if (poligon)
				boja[0] = (max_dist / 1.8 - calcDistance(poligon, x, yc)) / max_dist;
			grafika.osvijetliFragment(x, yc, boja);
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
			if (poligon)
				boja[0] = (max_dist / 1.8 - calcDistance(poligon, x, yc)) / max_dist;
			grafika.osvijetliFragment(yc, x, boja);
			yf += a;
			if (yf <= 0) {
				yf += korekcija;
				yc--;
			}
		}
	}
}

void iscrtajLiniju(Grafika& grafika, int x0, int y0, int x1, int y1, std::vector<iPolyElem>* poligon = nullptr) {
	//grafika.osvijetliFragment(x0, y0, glm::vec3(0, 0.8, 0));

	//odabir varijante bresenhama i algoritam
	if (x0 <= x1) {
		if (y0 <= y1)
			bresenham_cp(grafika, x0, y0, x1, y1, poligon);
		else
			bresenham_cn(grafika, x0, y0, x1, y1, poligon);
	}
	else {
		if (y0 >= y1)
			bresenham_cp(grafika, x1, y1, x0, y0, poligon);
		else
			bresenham_cn(grafika, x1, y1, x0, y0, poligon);
	}
}

void racunajKoefPoligonKonv(std::vector<iPolyElem> &polel, int n) {
	int i, i0;

	i0 = n - 1;
	for (i = 0; i < n; i++) {
		polel[i0].Brid.a = polel[i0].Vrh.y - polel[i].Vrh.y;
		polel[i0].Brid.b = -polel[i0].Vrh.x + polel[i].Vrh.x;
		polel[i0].Brid.c = polel[i0].Vrh.x * polel[i].Vrh.y - polel[i0].Vrh.y * polel[i].Vrh.x;
		polel[i0].lijevi = (polel[i0].Vrh.y < polel[i].Vrh.y);
		i0 = i;
	}
}

void racunajKoefBridaPoligonaKonv(std::vector<iPolyElem>& polel, int n, bool last) {
	int i, i0;
	
	if (!last) {
		i0 = n - 2;
		i = n - 1;
	} else {
		i0 = n - 1;
		i = 0;
	}
	polel[i0].Brid.a = polel[i0].Vrh.y - polel[i].Vrh.y;
	polel[i0].Brid.b = -polel[i0].Vrh.x + polel[i].Vrh.x;
	polel[i0].Brid.c = polel[i0].Vrh.x * polel[i].Vrh.y - polel[i0].Vrh.y * polel[i].Vrh.x;

	polel[i0].lijevi = (polel[i0].Vrh.y < polel[i].Vrh.y);
}

void popuniPoligonKonv(Grafika& grafika, std::vector<iPolyElem>& polel, int n, bool orij) {
	int i, i0, y;
	int xmin, xmax, ymin, ymax;
	double L, D, x;

	xmin = xmax = polel[0].Vrh.x;
	ymin = ymax = polel[0].Vrh.y;
	for (i = 1; i < n; i++) {
		if (polel[i].Vrh.x < xmin) xmin = polel[i].Vrh.x;
		if (polel[i].Vrh.x > xmax) xmax = polel[i].Vrh.x;
		if (polel[i].Vrh.y < ymin) ymin = polel[i].Vrh.y;
		if (polel[i].Vrh.y > ymax) ymax = polel[i].Vrh.y;
	}
	for (y = ymin; y <= ymax; y++) {
		L = xmin; D = xmax;
		i0 = n - 1;
		for (i = 0; i < n; i++) {
			if (polel[i0].Brid.a == 0) {
				if (polel[i0].Vrh.y == y) {
					if (polel[i0].Vrh.x < polel[i].Vrh.x) {
						L = polel[i0].Vrh.x;
						D = polel[i].Vrh.x;
					}
					else {
						L = polel[i].Vrh.x;
						D = polel[i0].Vrh.x;
					}
					break;
				}
			}
			else {
				x = (-polel[i0].Brid.b * (double)y - polel[i0].Brid.c) / (double)polel[i0].Brid.a;
				if (orij ^ polel[i0].lijevi) {
					if (x > L) L = x;
				}
				else {
					if (x < D) D = x;
				}
			}
			i0 = i;
		}
		iscrtajLiniju(grafika, (int)std::round(L), height - y - 1, (int)std::round(D), height - y - 1, &polel);
	}
}

void crtajPoligonKonv(Grafika& grafika, std::vector<iPolyElem>& polel, int n) {
	int i, i0;

	i0 = n - 1;
	for (i = 0; i < n; i++) {
		iscrtajLiniju(grafika, polel[i0].Vrh.x, height - polel[i0].Vrh.y - 1, polel[i].Vrh.x, height - polel[i].Vrh.y - 1);
		i0 = i;
	}
}

void provjeriPoligonKonv(std::vector<iPolyElem>& polel, int n, bool& konv, bool& orij) {
	int i, i0, r;
	int iznad, ispod, na;

	ispod = iznad = na = 0;
	i0 = n - 2;
	iPolyElem last_el = polel.back();
	if (last_el.Brid.a == 0 && last_el.Brid.b == 0 && last_el.Brid.c == 0)
		racunajKoefBridaPoligonaKonv(polel, n, true);
	for (i = 0; i < n; i++, i0++) {
		if (i0 >= n) i0 = 0;
		//if (i0 == n - 1) continue;
		r = polel[i0].Brid.a * polel[i].Vrh.x + polel[i0].Brid.b * polel[i].Vrh.y + polel[i0].Brid.c;
		if (r == 0) na++;
		else if (r > 0) iznad++;
		else ispod++;
	}
	konv = false; orij = true;
	if (ispod == 0) konv = true;
	else if (iznad == 0) {
		konv = true;
		orij = false;
	}
}

bool provjeriTockuPoligon(std::vector<iPolyElem>& polel, int n, int x, int y) {
	int i, r;
	int iznad, ispod, na;

	ispod = iznad = na = 0;
	for (i = 0; i < n; i++) {
		r = polel[i].Brid.a * x + polel[i].Brid.b * y + polel[i].Brid.c;
		if (r == 0) na++;
		else if (r > 0) iznad++;
		else ispod++;
	}
	bool unutra = false;
	std::cout << iznad << " " << ispod << std::endl;
	if (ispod == 0 || iznad == 0) unutra = true;
	return unutra;
}

void ispisiKut(bool last, bool orij) {
	int n1 = poligon.size() - 3, n2 = n1 + 1;
	if (last) {
		n1 = poligon.size() - 2;
		n2 = n1 + 1;
	}
	double angle = std::atan2(((double)poligon[n2].Brid.a * poligon[n1].Brid.b - (double)poligon[n1].Brid.a * poligon[n2].Brid.b),
		((double)poligon[n1].Brid.a * poligon[n2].Brid.a + (double)poligon[n1].Brid.b * poligon[n2].Brid.b));
	angle = angle * 360 / (2 * std::acos(-1));
	if (angle < 0 && orij) angle += 180;
	else angle = std::abs(180-angle);
	std::cout << "angle " << n1+1 << ": " << angle << " " << orij << std::endl;

	if (last) {
		n1 = poligon.size() - 1;
		n2 = 0;
		double angle = atan2(((double)poligon[n2].Brid.a * poligon[n1].Brid.b - (double)poligon[n1].Brid.a * poligon[n2].Brid.b),
			((double)poligon[n1].Brid.a * poligon[n2].Brid.a + (double)poligon[n1].Brid.b * poligon[n2].Brid.b));
		angle = angle * 360 / (2 * std::acos(-1));
		if (angle < 0 && orij) angle += 180;
		else angle = std::abs(180 - angle);
		std::cout << "angle " << n1+1 << ": " << angle << " " << orij << std::endl;
	}
}

iTocka2D::iTocka2D(std::pair<int, int> klik) {
	x = klik.first;
	y = klik.second;
}

iPolyElem::iPolyElem(iTocka2D tocka) {
	Vrh = tocka;
}

//void klikMisa(int x, int y, int vrsta) {
//
//	if (vrsta == 0) {
//		std::cout << "lijevi:";
//		std::cout << x << " " << y << std::endl;
//		if (klikovi.size() > 0 && klikovi[0].first == x && klikovi[0].second == y) {
//			//std::vector<iPolyElem> poligon;
//			//for (auto klik : klikovi)
//				//poligon.push_back(iPolyElem(iTocka2D(klik)));
//			//racunajKoefPoligonKonv(poligon, poligon.size());
//			//poligoni.push_back(poligon);
//			racunajKoefBridaPoligonaKonv(poligon, poligon.size(), true);
//			ispisiKut(true);
//			poligoni.push_back(poligon);
//			poligon.clear();
//			klikovi.clear();
//		}
//		else {
//			klikovi.push_back(std::make_pair(x, y));
//			poligon.push_back(iPolyElem(iTocka2D(klikovi.back())));
//			if (poligon.size() >= 2) {
//				racunajKoefBridaPoligonaKonv(poligon, poligon.size(), false);
//			}
//			if (poligon.size() >= 3) ispisiKut(false);
//		}
//	}
//	if (vrsta == 1) {
//		std::cout << "desni:";
//		std::cout << x << " " << y<< std::endl;
//	}
//	if (vrsta == 2)
//		fill = !fill;
//
//}

void klikMisa(int x, int y, int vrsta) {
	bool konv, orij;
	if (vrsta == 0) {
		std::cout << "lijevi:";
		std::cout << x << " " << y << std::endl;
		if (klikovi.size() > 0 && klikovi[0].first == x && klikovi[0].second == y) {
			//std::vector<iPolyElem> poligon;
			//for (auto klik : klikovi)
				//poligon.push_back(iPolyElem(iTocka2D(klik)));
			//racunajKoefPoligonKonv(poligon, poligon.size());
			//poligoni.push_back(poligon);
			racunajKoefBridaPoligonaKonv(poligon, poligon.size(), true);
			provjeriPoligonKonv(poligon, poligon.size(), konv, orij);
			ispisiKut(true, orij);
			poligoni.push_back(poligon);
			poligon.clear();
			klikovi.clear();
		}
		else {
			klikovi.push_back(std::make_pair(x, y));
			poligon.push_back(iPolyElem(iTocka2D(klikovi.back())));
			if (poligon.size() >= 2) {
				racunajKoefBridaPoligonaKonv(poligon, poligon.size(), false);
				provjeriPoligonKonv(poligon, poligon.size(), konv, orij);
				if (!konv) {
					klikovi.pop_back();
					poligon.pop_back();
					std::cout << "Dodana tocka bi ucinila poligon konkavnim!" << std::endl;
				}
				else {
					if (poligon.size() >= 3) ispisiKut(false, orij);
				}
			}
		}
	}
	if (vrsta == 1) {
		std::cout << "desni:";
		std::cout << x << " " << y << std::endl;
		if (klikovi.size()) {
			racunajKoefBridaPoligonaKonv(poligon, poligon.size(), true);
			provjeriPoligonKonv(poligon, poligon.size(), konv, orij);
			ispisiKut(true, orij);
			poligoni.push_back(poligon);
			poligon.clear();
			klikovi.clear();
		}
		else if (poligoni.size() == 1) tocke.push_back(std::make_pair(x, y));
	}
	if (vrsta == 2)
		fill = !fill;

}

int main(int argc, char * argv[]) {

	std::cout << argv[0] << std::endl;
	Grafika grafika(width, height, glm::vec3(0, 0, 0), argv[0]);

	//prosljeduje se pokazivac na funkciju. Ta funkcija ce se pozvati kada korisnik pritisne misem
	grafika.registrirajFunkcijuZaKlikMisa(klikMisa);

	while (grafika.trebaZatvoriti()) {

		//osvjezavanje pozicije razlicitih objekata i fizikalna simulacija bi se izvrsavala u ovom dijelu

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
		for (int i = 0; i < klikovi.size(); i += 1) {
			grafika.osvijetliFragment(klikovi.back().first, height - klikovi.back().second - 1, glm::vec3(0.6, 0.2, 0.6));
			if (klikovi.size() >= 2 && i < klikovi.size() - 1) {
				iscrtajLiniju(grafika, klikovi[i].first, height - klikovi[i].second - 1, klikovi[i + 1].first, height - klikovi[i + 1].second - 1);
			}
		}
		bool orij, konv;
		for (auto poligon : poligoni) {
			provjeriPoligonKonv(poligon, poligon.size(), konv, orij);
			if (fill) popuniPoligonKonv(grafika, poligon, poligon.size(), orij);
			else crtajPoligonKonv(grafika, poligon, poligon.size());
		}
		if (poligoni.size() == 1) {
			glm::vec3 boja;
			for (auto tocka : tocke) {
				if (provjeriTockuPoligon(poligoni[0], poligoni[0].size(), tocka.first, tocka.second)) boja = { 0, 1, 0 };
				else boja = { 1, 0, 0 };
				grafika.osvijetliFragment(tocka.first, height - tocka.second - 1, boja);
			}
		}

		grafika.iscrtajRaster();

		//kako program ne bi trosio previse resursa, na kraj petlje se moze dodati poziv funkcije za cekanje
		//kao npr Sleep ili od c++11 na dalje this_thread::sleep_for(chrono::milliseconds(16));
	}   
	

    return EXIT_SUCCESS;
}
