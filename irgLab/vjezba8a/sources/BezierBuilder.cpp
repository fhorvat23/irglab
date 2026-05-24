#include "BezierBuilder.h"

#include <iostream>

BezierBuilder::BezierBuilder(int divs) : divs(divs) {}

std::vector<int> BezierBuilder::compute_factors(int n) {
	int a = 1;
	std::vector<int> factors(n+1);

	for (int i = 1; i <= n + 1; i++) {
		factors[i - 1] = a;
		a *= (n - i + 1.0) / i;
	}
	return factors;
}

Curve* BezierBuilder::makeApproximationCurve(std::vector<glm::vec3>& points, glm::vec3* color) {
	float t, b;
	int n = points.size() - 1;
	std::vector<glm::vec3> vertices;
	std::vector<int> factors = compute_factors(n);

	for (int i = 0; i <= divs; i++) {
		t = i * 1.0 / divs;
		glm::vec3 vert = glm::vec3(0.0);
		for (int j = 0; j <= n; j++) {
			b = factors[j] * pow(t, j) * pow(1 - t, n - j);
			/*if (i == divs) {
				std::cout << "b: " << b << std::endl;
				std::cout << "factors: " << factors[j] << std::endl;
				std::cout << points[j].x << " " << points[j].y << " " << points[j].z << std::endl;
			}*/
			vert += points[j] * b;
		}
		vertices.push_back(vert);
	}
	glm::vec3 col;
	if (color) col = *color;
	else col = glm::vec3(0.9, 0.4, 0.9);
	return new Curve(vertices, col);
}

Curve* BezierBuilder::makeInterpolationCurve(std::vector<glm::vec3>& points) {
	glm::mat4 F(0.0);

	auto f0 = [](float t) { return pow(1 - t, 3); };
	auto f1 = [](float t) { return 3 * t * pow(1 - t, 2); };
	auto f2 = [](float t) { return 3 * pow(t, 2) * (1 - t); };
	auto f3 = [](float t) { return pow(t, 3); };

	auto fill = [&](int col, auto f) {
		double t;
		for (int i = 0; i < 4; i++) {
			t = i * 1.0 / 3;
			F[col][i] = f(t);
		}
	};

	fill(0, f0);
	fill(1, f1);
	fill(2, f2);
	fill(3, f3);

	glm::mat4 P(0.0);
	P[0] = { points[0].x, points[1].x, points[2].x, points[3].x };
	P[1] = { points[0].y, points[1].y, points[2].y, points[3].y };
	P[2] = { points[0].z, points[1].z, points[2].z, points[3].z };

	glm::mat4 A = glm::inverse(F) * P;
	glm::mat4 AT = glm::transpose(A);
	std::vector<glm::vec3> control_points;
	for (int i = 0; i < 4; i++) {
		glm::vec3 a = glm::vec3(AT[i]);
		control_points.push_back(a);
	}
	glm::vec3 color(0.35, 0.95, 0.95);
	return makeApproximationCurve(control_points, &color);
}

Curve* BezierBuilder::getControlPolygon(std::vector<glm::vec3> points) {
	return new Curve(points, glm::vec3(0.0, 0.0, 0.0));
}